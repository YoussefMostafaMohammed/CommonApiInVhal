/*
 * Copyright (C) 2021 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * dist ributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "VehicleService"

#include <DefaultVehicleHal.h>
#include <FakeVehicleHardware.h>

#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <utils/Log.h>
#include <cstdlib>
#include <CommonAPI/CommonAPI.hpp>
#include <v1/commonapi/yoctoaospcommunication/CommonTypes.hpp>
#include <v1/commonapi/yoctoaospcommunication/SendFromYoctoToAospProxy.hpp>
#include "SendFromAospToYoctoStubImpl.hpp"
#include "CommunicationBridge.h"
using ::android::hardware::automotive::vehicle::DefaultVehicleHal;
using ::android::hardware::automotive::vehicle::fake::FakeVehicleHardware;

using namespace v1_0::commonapi::yoctoaospcommunication;

using ::android::hardware::automotive::vehicle::DefaultVehicleHal;
using ::android::hardware::automotive::vehicle::fake::FakeVehicleHardware;

std::thread mCommonApiThread;
std::mutex mCommonApiMutex;
std::shared_ptr<CommonAPI::Runtime> mRuntime;
std::shared_ptr<SendFromAospToYoctoStubImpl> mAospStub;
std::shared_ptr<v1_0::commonapi::yoctoaospcommunication::SendFromYoctoToAospProxy<>> mYoctoProxy;

void initCommonAPIBridge() {
    std::this_thread::sleep_for(std::chrono::seconds(25));
    std::ostringstream threadIdStream;
    threadIdStream << std::this_thread::get_id();
    std::string threadId = threadIdStream.str();
    ALOGI("VHAL-CommonAPI: Starting CommonAPI Bridge initialization thread ID: %s",
          threadId.c_str());

    ALOGI("VHAL-CommonAPI: Before acquiring runtime");
    
    mRuntime = CommonAPI::Runtime::get();
    ALOGI("VHAL-CommonAPI: After acquiring runtime");
    if (!mRuntime) {
        ALOGE("VHAL-CommonAPI: Failed to get CommonAPI runtime! Ensure vsomeipd is running and "
              "config loaded.");
        while (true) {
            ALOGI("VHAL-CommonAPI: Thread alive, runtime acquisition failed, sleeping...");
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
        return;
    }
    ALOGI("VHAL-CommonAPI: Runtime acquired.");

    // Create the stub instance
    mAospStub = std::make_shared<SendFromAospToYoctoStubImpl>();
    if (!mAospStub) {
        ALOGE("VHAL-CommonAPI: Failed to create SendFromAospToYoctoStubImpl instance.");
        return;
    }
    ALOGI("VHAL-CommonAPI: Stub instance created.");

    // Register the stub as a service
    // Adjust "local" (domain), "commonapi.SendFromAospToYocto" (service name), and "default"
    // (instance) based on your FIDL/vsomeip config
    bool registered = mRuntime->registerService(
            "local", "commonapi.yoctoaospcommunication.SendFromAospToYocto", mAospStub, "default");
    if (!registered) {
        ALOGE("VHAL-CommonAPI: Failed to register stub! Check vsomeip config, service name, or if "
              "service is already registered.");
        return;
    }
    ALOGI("VHAL-CommonAPI: Stub successfully registered.");

    // Optional: Build a proxy to the Yocto side if needed (for bidirectional comms)
    mYoctoProxy =
            mRuntime->buildProxy<v1_0::commonapi::yoctoaospcommunication::SendFromYoctoToAospProxy>(
                    "local", "commonapi.yoctoaospcommunication.SendFromYoctoToAosp", "default");
    if (!mYoctoProxy) {
        ALOGE("VHAL-CommonAPI: Failed to build proxy to Yocto service.");
        return;
    }

    while (!mYoctoProxy->isAvailable()) {
        std::cout << "Waiting for Yocto service..." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "Yocto service available" << std::endl;

    CommunicationBridge::getInstance().setStub(mAospStub);
    CommunicationBridge::getInstance().setProxy(mYoctoProxy);
    // Subscribe to location event// Subscribe to location event
    mYoctoProxy->getSendLocationEvent().subscribe(
            [](const CommonTypes::Location& location) {
                std::cout << "Received location from Yocto: Latitude=" << location.getLatitude()
                          << ", Longitude=" << location.getLongitude() << std::endl;
                CommunicationBridge::getInstance().updateReceivedLocation(location);
            },
            [](CommonAPI::CallStatus status) {
                std::cout << "Subscription status: " << static_cast<int>(status) << std::endl;
            });
    ALOGI("VHAL-CommonAPI: Proxy to Yocto service built successfully.");
}

int main(int /* argc */, char* /* argv */[]) {
    ALOGI("Starting thread pool...");
    if (!ABinderProcess_setThreadPoolMaxThreadCount(4)) {
        ALOGE("%s", "failed to set thread pool max thread count");
        return 1;
    }
    ABinderProcess_startThreadPool();

    std::unique_ptr<FakeVehicleHardware> hardware = std::make_unique<FakeVehicleHardware>();
    std::shared_ptr<DefaultVehicleHal> vhal =
            ::ndk::SharedRefBase::make<DefaultVehicleHal>(std::move(hardware));

    ALOGI("Registering as service...");
    binder_exception_t err = AServiceManager_addService(
            vhal->asBinder().get(), "android.hardware.automotive.vehicle.IVehicle/default");
    if (err != EX_NONE) {
        ALOGE("failed to register android.hardware.automotive.vehicle service, exception: %d", err);
        return 1;
    }

    ALOGI("Vehicle Service Ready");

    // 🔹 Start CommonAPI bridge in a background thread
    mCommonApiThread = std::thread([]() {
        std::lock_guard<std::mutex> lock(mCommonApiMutex);
        initCommonAPIBridge();

        // Keep CommonAPI runtime alive
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(10));
        }
    });

    // Optional: detach if you don't care about joining
    mCommonApiThread.detach();

    // 🔹 Binder thread pool (blocking)
    ABinderProcess_joinThreadPool();

    ALOGI("Vehicle Service Exiting");

    return 0;
}

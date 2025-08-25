#include "CommunicationBridge.h"
#include <utils/Log.h>

CommunicationBridge& CommunicationBridge::getInstance() {
    static CommunicationBridge instance;
    return instance;
}

void CommunicationBridge::setStub(std::shared_ptr<SendFromAospToYoctoStubImpl> stub) {
    mStub = stub;
}

void CommunicationBridge::setProxy(std::shared_ptr<v1_0::commonapi::yoctoaospcommunication::SendFromYoctoToAospProxy<>> proxy) {
    mProxy = proxy;
}

void CommunicationBridge::sendDestination(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Destination& destination) {
    if (mStub) {
        mStub->sendDestination(destination);
    } else {
        ALOGE("Stub not initialized for sendDestination");
    }
}

void CommunicationBridge::sendAmbientLightColor(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Color& color) {
    if (mStub) {
        mStub->sendAmbientLightColor(color);
    } else {
        ALOGE("Stub not initialized for sendAmbientLightColor");
    }
}

void CommunicationBridge::updateReceivedLocation(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Location& location) {
    std::lock_guard<std::mutex> lock(mMutex);
    mLastLocation = location;
    ALOGI("Updated received location: Lat=%f, Lon=%f", location.getLatitude(), location.getLongitude());
}

v1_0::commonapi::yoctoaospcommunication::CommonTypes::Location CommunicationBridge::getReceivedLocation() {
    std::lock_guard<std::mutex> lock(mMutex);
    return mLastLocation;
}
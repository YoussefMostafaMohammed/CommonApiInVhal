#ifndef COMMUNICATION_BRIDGE_H
#define COMMUNICATION_BRIDGE_H

#include <mutex>
#include <v1/commonapi/yoctoaospcommunication/CommonTypes.hpp>
#include "SendFromAospToYoctoStubImpl.hpp"
#include <v1/commonapi/yoctoaospcommunication/SendFromYoctoToAospProxy.hpp>

class CommunicationBridge {
public:
    static CommunicationBridge& getInstance();

    void setStub(std::shared_ptr<SendFromAospToYoctoStubImpl> stub);
    void setProxy(std::shared_ptr<v1_0::commonapi::yoctoaospcommunication::SendFromYoctoToAospProxy<>> proxy);

    void sendDestination(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Destination& destination);
    void sendAmbientLightColor(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Color& color);

    // For received data
    void updateReceivedLocation(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Location& location);
    v1_0::commonapi::yoctoaospcommunication::CommonTypes::Location getReceivedLocation();

    bool hasStub() const { return mStub != nullptr; }  // Added for safe checks

private:
    CommunicationBridge() = default;  // Private ctor for singleton
    ~CommunicationBridge() = default;
    CommunicationBridge(const CommunicationBridge&) = delete;
    CommunicationBridge& operator=(const CommunicationBridge&) = delete;

    std::shared_ptr<SendFromAospToYoctoStubImpl> mStub;
    std::shared_ptr<v1_0::commonapi::yoctoaospcommunication::SendFromYoctoToAospProxy<>> mProxy;

    // Received data storage
    std::mutex mMutex;
    v1_0::commonapi::yoctoaospcommunication::CommonTypes::Location mLastLocation;
};

#endif
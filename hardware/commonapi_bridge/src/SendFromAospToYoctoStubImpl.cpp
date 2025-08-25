#include "SendFromAospToYoctoStubImpl.hpp"
#include <utils/Log.h>

SendFromAospToYoctoStubImpl::SendFromAospToYoctoStubImpl() {
}

SendFromAospToYoctoStubImpl::~SendFromAospToYoctoStubImpl() {
}

void SendFromAospToYoctoStubImpl::sendDestination(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Destination& destination) {
    fireSendDestinationEvent(destination);
    ALOGI("VHAL-CommonAPI-Stub: Fired SendDestinationEvent.");
}

// دالة لإرسال اللون
void SendFromAospToYoctoStubImpl::sendAmbientLightColor(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Color& color) {
    fireGetAmbientLightColorEvent(color);
    ALOGI("VHAL-CommonAPI-Stub: Fired GetAmbientLightColorEvent.");
}

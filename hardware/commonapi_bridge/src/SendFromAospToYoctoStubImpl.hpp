#ifndef SENDFROMAOSPTOYOCTOSTUBIMPL_HPP_
#define SENDFROMAOSPTOYOCTOSTUBIMPL_HPP_

#include <v1/commonapi/yoctoaospcommunication/SendFromAospToYoctoStubDefault.hpp>
#include <v1/commonapi/yoctoaospcommunication/CommonTypes.hpp>


class SendFromAospToYoctoStubImpl : public v1_0::commonapi::yoctoaospcommunication::SendFromAospToYoctoStubDefault {
public:
    SendFromAospToYoctoStubImpl();
    virtual ~SendFromAospToYoctoStubImpl();
    void sendDestination(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Destination& destination);
    void sendAmbientLightColor(const v1_0::commonapi::yoctoaospcommunication::CommonTypes::Color& color);
private:
};

#endif
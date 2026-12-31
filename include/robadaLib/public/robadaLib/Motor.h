#pragma once
#include <simpleble/SimpleBLE.h>
#include <future>

// represents a motor on Robada
namespace robada
{
    // forward declare private members
    class RequestQueue;

    enum class MotorID
    {
        BASE,
        SHOULDER
    };

    class Motor
    {
    private:
        // the service for all motors
        static const SimpleBLE::BluetoothUUID pwmService;
        // the characteristic for this motor.
        SimpleBLE::BluetoothUUID pwmCharacteristic;

        RequestQueue& requestQueue;
        SimpleBLE::Peripheral& robada;
    public:
        Motor(RequestQueue& queue, SimpleBLE::Peripheral& robada, SimpleBLE::BluetoothUUID pwmCharacteristic);
        
        std::future<float> getPwmSpeed();
        std::future<void>  setPwmSpeed(float value);

        static std::string getMotorName(MotorID id);

    private:
    // this obviously belongs elsewhere but I can't be bothered at the moment.

        static kvn::bytearray floatAsBytes(float f);

    };
}
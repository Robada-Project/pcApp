#include <robadaLib/Motor.h>
#include <robadaLib/RequestQueue.h>

using namespace robada;

const SimpleBLE::BluetoothUUID Motor::pwmService("00001815-0000-1000-8000-00805f9b34fb");

Motor::Motor(RequestQueue& queue,  SimpleBLE::Peripheral& robada, SimpleBLE::BluetoothUUID pwmCharacteristic)
: requestQueue(queue), robada(robada), pwmCharacteristic(pwmCharacteristic){}


std::future<float> Motor::getPwmSpeed()
{
    return requestQueue.submitRequest<float>(
    [&]()->float 
    {
        kvn::bytearray bytes = robada.read(pwmService, pwmCharacteristic);
        return *reinterpret_cast<float*>(bytes.data());
    });
      
}

std::future<void> Motor::setPwmSpeed(float value)
{
    if(value>1 || value < -1)
    {
        throw std::invalid_argument("Speed beyond the range [-1, 1].\n");
    }
    
    return requestQueue.submitRequest<void>(
    [&]() 
    {
        robada.write_request(pwmService, pwmCharacteristic, floatAsBytes(value));
    });
}

std::string Motor::getMotorName(MotorID id)
{
    switch(id)
    {
        case MotorID::BASE:
            return "Base Motor";
        case MotorID::SHOULDER:
            return "Shoulder Motor";
    }

    return "Unknown Motor";
}



kvn::bytearray Motor::floatAsBytes(float f)
{
    char copyTo [sizeof(float)];
    std::memcpy(&copyTo, &f, sizeof(float));
    return kvn::bytearray(copyTo, sizeof(float));
}
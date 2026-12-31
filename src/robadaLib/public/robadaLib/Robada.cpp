#include <robadaLib/Robada.h>
#include <robadaLib/RequestQueue.h>

using namespace robada;

Robada::Robada(RequestQueue& queue, SimpleBLE::Peripheral robada):requestQueue(queue)
{
    device = robada;
    device.connect();   

    // initialize motors.
    std::string pwmCharacteristics[] = {"bbbbbbbb-bbbb-bbbb-bbbb-bbbbbbbb0001",
                                    "bbbbbbbb-bbbb-bbbb-bbbb-bbbbbbbb0101"};

    // intialize motors
    for(int i = 0; i<ROBADA_MOTOR_COUNT; i++)
    {
        motors[i] = std::make_unique<Motor>(requestQueue, device, pwmCharacteristics[i]);
    }
}

Robada::~Robada()
{
    device.disconnect();
}

Motor& Robada::getMotor(MotorID motor)
{
    return *motors[static_cast<int>(motor)];
}
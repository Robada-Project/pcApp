#pragma once
#include <simpleble/SimpleBLE.h>
#include <robadaLib/RequestQueue.h>
#include <robadaLib/Motor.h>
#define ROBADA_MOTOR_COUNT 2

namespace robada
{
    class Robada
    {
    private:
        // the assumption is that Robada represents a connected robada. That might not be true, though.
        RequestQueue& requestQueue;
        
        SimpleBLE::Peripheral device;
        std::unique_ptr<Motor> motors[ROBADA_MOTOR_COUNT];

    public: 
        Robada(RequestQueue& queue, SimpleBLE::Peripheral robada);
        ~Robada();

        Motor& getMotor(Motors motor);
    };
}
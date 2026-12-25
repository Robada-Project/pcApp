#pragma once
#include <mutex>
#include <memory>
#include <wx/joystick.h>


namespace core
{

    class GamepadException : public std::logic_error
    {
    public:
        using std::logic_error::logic_error;
    };

    
    class GamepadMode
    {
    private:
        float maxSpeed;
        std::mutex lock;
       
        bool running;
        std::unique_ptr<wxJoystick> controller;

        bool gamepadSupported;
        
    public:
        GamepadMode(float maxSpeed, bool gamepadSupported);
        // attempts to start a seperate thread to poll the controller and control the robot.
        // Throws an exception for an invalid controller.
        void start();
        void stop();

        bool isRunning();

        // get name of controller, if controller mode is activated.
        std::string getGamepadName();
    private:
        void onRun();
        float getOutputLevel(int input, int min, int max);
        void setRunning(bool isRunning);
    };
}
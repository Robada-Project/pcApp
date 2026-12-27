#include <FCLI/Engine.h>
#include <FCLI/Builtins.h>
#include <robadaLib/RobadaLib.h>

#include <robadaCLI/Engine.h>
#include <robadaCLI/MotorType.h>

using namespace robada;

namespace robadaCLI
{
    

    Engine::Engine(std::istream& input, std::ostream& output, bool gamepadSupported) 
        : fcli::Engine(input, output, "Robada CLI", "Software for controlling the 3-axis robot Robada.\n\"exit\" or \"quit\" to exit."),
        gamepadMode(.8, gamepadSupported)
    {
        addType(Types::MOTOR, new MotorType()); 
        registerSharedCommands();  
        RobadaLib::getInstance(); 
    }

    void Engine::onExit()
    {
        std::cout<<"JOB DONE!\n";
        gamepadMode.stop();
        std::cout<<"JOB DONE!\n";
        RobadaLib::getInstance().disconnectRobada();
        std::cout<<"JOB DONE!\n";
    }
    void Engine::registerSharedCommands()
    {
        addCommand(nullptr, "about")
            ->setDescription("basic information about Robada pcApp.")
            ->setImplementation(COMMAND
            {
                out << "Robada pcApp.\nControls the 3-axis robot Robada via bluetooth.\
                \nThis software was made by Mason Hill.\nRobada was made by Matthew Lewis and Mason Hill.\n";
                return true;
            });

        auto robada = addCommandGroup(nullptr, "robada")
            ->setDescription("Commands related to Robada as a whole.");

        addCommand(robada, "connect")
            ->setDescription("Attempt to connect to Robada.")
            ->addOptionalArgument("Timeout", "The number of seconds to listen for Robada. Default: 2",
                                    fcli::builtins::Types::DOUBLE)
            ->setImplementation(COMMAND
            {
                double* timeoutSecondsPtr = static_cast<double*>(args["Timeout"]);
                double timeoutSeconds = 2;
                if(timeoutSecondsPtr !=nullptr) timeoutSeconds = *timeoutSecondsPtr;
                
                std::future<bool> result = RobadaLib::getInstance().connectRobada(timeoutSeconds*1000);

                try
                {
                    if(result.get())
                    {
                        out<<"Successfully connected to robada!\n";
                    }
                    else
                    {
                        out<<"Couldn't find Robada. Make sure Robada is on and advertising. You could also try increasing the timeout.\n";
                    }
                }
                catch(const std::exception& e)
                {
                    out<<"There was a problem connecting to Robada:\n"<<e.what();
                }
                

                return true; 
            });
        
        addCommand(robada, "disconnect")
            ->setDescription("Disconnect from Robada.")
            ->setImplementation([&](fcli::UserArgs args, std::ostream& out)->bool
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                gamepadMode.stop();
                RobadaLib::getInstance().disconnectRobada();
                out<<"Robada disconnected.\n";
                return true;

             
            });

        auto pwm = addCommandGroup(nullptr, "pwm")
            ->setDescription("Commands related to pwm motor control, the lowest-level control available.");
        

        addCommand(pwm, "status")
            ->setDescription("Get speed of all motors at once.")
            ->setImplementation(COMMAND
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                robada::Robada& robada = RobadaLib::getInstance().getRobada();
                out << "Base: "<< robada.getMotor(robada::Motors::BASE).getPwmSpeed().get()<<
                    "\nShoulder: " << robada.getMotor(robada::Motors::SHOULDER).getPwmSpeed().get()<<"\n";
                return true;

             
            });

        addCommand(pwm, "stop")
            ->setDescription("Stop all motors.")
            ->setImplementation([&](fcli::UserArgs args, std::ostream& out)->bool
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                gamepadMode.stop();
                robada::Robada& robada = RobadaLib::getInstance().getRobada();  
                robada.getMotor(robada::Motors::BASE).setPwmSpeed(0.0f).get();
                robada.getMotor(robada::Motors::SHOULDER).setPwmSpeed(0.0f).get();
                return true;

             
            });


        addCommand(pwm, "get")
            ->setDescription("Get speed of the specified motor.")
            ->addArgument("Motor", "The motor to get the speed of.", Types::MOTOR)
            ->setImplementation(COMMAND
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                robada::Robada& robada = RobadaLib::getInstance().getRobada();
                out << "Speed: "<< robada.getMotor(*static_cast<robada::Motors*>(args["Motor"]))
                    .getPwmSpeed().get()<<"\n";
                return true;

             
            });

        addCommand(pwm, "set")
            ->setDescription("Set speed of the specified motor.")
            ->addArgument("Motor", "The motor to get the speed of.", Types::MOTOR)
            ->addArgument("Velocity", "Velocity, from -1 to 1, to set the motor to.", fcli::builtins::Types::DOUBLE)
            ->setImplementation([&](fcli::UserArgs args, std::ostream& out)->bool
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                if(gamepadMode.isRunning())
                {
                    out<<"Can't set. Gamepad control is on.\n";
                    return true;
                }

                float velocity = *static_cast<double*>(args["Velocity"]);
                robada::Motors motor = *static_cast<robada::Motors*>(args["Motor"]);

                robada::Robada& robada = RobadaLib::getInstance().getRobada();

                try
                {
                    robada.getMotor(motor).setPwmSpeed(velocity).get();
                    out<<"Velocity Set.\n";
                }
                catch(const std::exception& e)
                {
                    out<<"Couldn't set velocity:\n"<<e.what();
                }
                
              
                return true;

             
            });
        
        auto gamepad = addCommandGroup(pwm, "gamepad")
            ->setDescription("Enable or disable gamepad (game controller) pwm control.");

        addCommand(gamepad, "on")
            ->setDescription("Enable gamepad control.")
            ->setImplementation([&](fcli::UserArgs args, std::ostream& out)->bool
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                try
                {
                    gamepadMode.start();
                    out<<"Gamepad control started with "<<gamepadMode.getGamepadName()<<".\n";
                }
                catch(core::GamepadException& e)
                {
                    out<<"Couldn't start gamepad control:\n"<<e.what();
                }
              
                return true;
             
            });

        addCommand(gamepad, "off")
            ->setDescription("Disable gamepad control.")
            ->setImplementation([&](fcli::UserArgs args, std::ostream& out)->bool
            {
                // this is the same command as pwm stop basically.
                // the exact same code actually. minus the printout.
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }
                
                gamepadMode.stop();
                out<<"Gamepad control disabled.\n";
                robada::Robada& robada = RobadaLib::getInstance().getRobada();        
                robada.getMotor(robada::Motors::BASE).setPwmSpeed(0.0f).get();
                robada.getMotor(robada::Motors::SHOULDER).setPwmSpeed(0.0f).get();
              
                return true;
             
            });
        





    }

}
#include "robadaCLI/Engine.h"
#include "cli/Engine.h"
#include "cli/Builtins.h"
#include "RobadaLib.h"
#include "robadaCLI/MotorType.h"

namespace robadaCLI
{
        

    Engine::Engine(std::istream& input, std::ostream& output) 
        : fcli::Engine(input, output, "Robada CLI", "Software for controlling the 3-axis robot Robada.\n\"exit\" or \"quit\" to exit.")
    {
        addType(Types::MOTOR, new MotorType()); 
        registerSharedCommands();  
        RobadaLib::getInstance(); 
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

        

        auto test = addCommandGroup(nullptr, "test")
            ->setDescription("Demonstrate cli functionality.\nSeriously, just a test. I was in fact testing you.");
        
        
        addCommand(test, "sum")
            ->setDescription("sums all of its arguments.\nI mean, checks out, right?")
            ->addArgument("Term 1", "The first term to add.", fcli::builtins::Types::DOUBLE)
            ->addVariadicArgument("Term ...", "Additional terms to add.", fcli::builtins::Types::DOUBLE)
            ->setImplementation(COMMAND
            {
                double sum = *static_cast<double*>(args["Term 1"]);
                std::vector<void*>* arguments = static_cast<std::vector<void*>*>(args["Term ..."]);

                for(void* arg : *arguments)
                {
                    sum += *static_cast<double*>(arg);
                }

                out<<"The sum is: "<<sum<<".\n";
                return true; 
            });
            
        addCommand(test, "repeat")
            ->setDescription("Repeats it's first argument as many times as its second."
                             "\nIf the repeat count isn't provided, repeats twice.")
            ->addArgument("Word", "The word to repeat.", fcli::builtins::Types::TOKEN)
            ->addOptionalArgument("Repeat Count", "The number of times to repeat word. Two is the default.",
                                    fcli::builtins::Types::INT)
            ->setImplementation(COMMAND
            {
                std::string* word = static_cast<std::string*>(args["Word"]);
                
                int* repeats = static_cast<int*>(args["Repeat Count"]);
                int repeatCount = 2;
                if(repeats != nullptr){ repeatCount = *repeats; }

                for(int i = 0; i<repeatCount; i++)
                {
                    out<<*word<<" ";
                }

                out<<"\n";
                return true; 
            });

         addCommand(test, "thread")
            ->setDescription("Count until a certain time has elapsed.")
            ->setImplementation(COMMAND
            {
                std::future<void> result = RobadaLib::getInstance().sleep();
                while(result.wait_for(std::chrono::milliseconds(100)) == std::future_status::timeout)
                {
                    out<<".";
                    out.flush();
                }
                out<<"\nDone!\n";

                return true; 
            });

        // ROBADA (FOR REAL!!!!)

        auto robada = addCommandGroup(nullptr, "robada")
            ->setDescription("Commands related to Robada as a whole.");

        addCommand(robada, "connect")
            ->setDescription("Attempt to connect to Robada.")
            ->addOptionalArgument("Timeout", "The number of seconds to listen for Robada. Default: 3",
                                    fcli::builtins::Types::DOUBLE)
            ->setImplementation(COMMAND
            {
                double* timeoutSecondsPtr = static_cast<double*>(args["Timeout"]);
                double timeoutSeconds = 3;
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
            ->setImplementation(COMMAND
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                RobadaLib::getInstance().disconnectRobada().get();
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
            ->setImplementation(COMMAND
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                robada::Robada& robada = RobadaLib::getInstance().getRobada();
                robada.getMotor(robada::Motors::BASE).setPwmSpeed(0);
                robada.getMotor(robada::Motors::SHOULDER).setPwmSpeed(0);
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
            ->setImplementation(COMMAND
            {
               
                if(!RobadaLib::getInstance().isRobadaConnected())
                {
                    out<<"Robada not connected.\n";
                    return true;
                }

                float velocity = *static_cast<double*>(args["Velocity"]);
                robada::Motors motor = *static_cast<robada::Motors*>(args["Motor"]);

                robada::Robada& robada = RobadaLib::getInstance().getRobada();

                try
                {
                    robada.getMotor(motor).setPwmSpeed(velocity).get();
                }
                catch(const std::exception& e)
                {
                    out<<"Couldn't set velocity:\n"<<e.what();
                }
                
                out<<"Velocity Set.\n";
                return true;

             
            });




    }

}
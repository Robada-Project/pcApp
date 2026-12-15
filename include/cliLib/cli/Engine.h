#pragma once
#include <iostream>
#include <cli/command/CommandGroup.h>
#include <cli/command/Command.h>
#include <cli/argument/ArgumentType.h>


namespace fcli
{
    /*  
    Engine is the primary class you interact with to use FCLI. To make an FCLI Program, you construct an fcli::engine,
    Add and define any argumentTypes and commands, then call Engine::initialize. After that, you can call Engine::interpret
    to interpret lines of input.

    One good way to implement an FCLI program would be to extend the engine class and define all commands in its constructor. 
    Your main function could then look something like this:
    ```cpp
    int main()
    {
        myEngine engine(std::cin, std::cout);
        engine.initialize();
        while(engine.interpret());
        return 0;
    }
    ```
    */
    class Engine
    {
        // These were my original notes when starting to design this.

        // input stream, output stream, second output stream for robada comms.
        // CommandGroup 'root'
        // constructor, no-arg for console. A 'run' function that will parse things automatically
        // probably a built-in exit 'command'
        // help function

    private:
        std::istream& input;
        std::ostream& output;

        CommandGroup root;
        bool initialized;   // once initalized, an engine is able to interpret commands, but new commands may not be added.
                            // Main initialization task is setting up the help command.
    
        TypeRegistry typeRegistry;

    public:
        Engine(std::istream& input, std::ostream& output, std::string cliName, std::string briefDescription);

        
        fcli::ArgumentType* addType(ArgTypeId id, ArgumentType* type);

        // add a command to the interpreter. parent can be null if it is a root level command.
        // returns the command that was created.
        fcli::Command* addCommand(fcli::CommandGroup* parent, std::string name);

        fcli::CommandGroup* addCommandGroup(fcli::CommandGroup* parent, std::string name);

        // initialize should be called after commands are added, but before interperting any commands.
        void initialize();

        // interpret a new line of input. Returns whether the program should continue running. Initialize needs to be called first.
        bool interpret();

    private:
        // check whether this command exists in the engine.
        bool parseCommand(); // returns whether the program should continue running.
        void implementHelp();
    };

 
}
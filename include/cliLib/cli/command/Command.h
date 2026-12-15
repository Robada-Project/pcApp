#pragma once
#include <cli/command/CommandBase.h>
#include <cli/argument/Argument.h>
#include <string>
#include <vector>
#include <functional>
#include <memory>





namespace fcli
{
    typedef std::map<const std::string, void*> UserArgs;
    typedef std::function<bool(UserArgs, std::ostream&)> CommandFunc;

    /*
    Commands are the heart of FCLI. You make commands to add functionality to your CLI app.
    Users then can type the name of the command, followed by its arguments, to execute the command.
    You create a command by calling fcli::Engine::addCommand, and then can call command's various methods 
    (setDescription, addArgument, addImplementation) to define the command before Engine::initialize is called.
    */
    class Command : public CommandBase
    {
       

    protected:

        TypeRegistry& typeRegistry;
        CommandFunc onRun; // command implementation. returns success. On failure, prints description.

        size_t minArgs;
        std::vector<std::unique_ptr<fcli::Argument>> arguments;
        std::unique_ptr<fcli::Argument> variadicArgument; // null if no vararg

    public:
        Command(TypeRegistry& typeRegistry, std::string name);
    
        // setup commands   

        // Add a string description to appear when using the help command.
        Command* setDescription(std::string description);

        /*
        Define the implementation of the command. CommandFunc is a function that takes in a map of <std::string, void*>, The map maps
        your defined argument names to pointers to the types of those arguments. Arguments are validated before your implementation is called,
        so you can simply static_cast the pointer and retrive the argument.
        The command also takes a std::ostream, for console (or other) output.
        */
        Command* setImplementation(const CommandFunc& command);

        // add an argument with a name and description.
        Command* addArgument(std::string name, std::string description, ArgTypeId type);

        // optional arguments will be added at the end of the argument list.
        Command* addOptionalArgument(std::string name, std::string description, ArgTypeId type); 

        // Add a variadic argument to the command, allowing a command to have potentially unlimited arguments.
        // These arguments go last in userargs and are returned as a vector<void*> with the given name.
        // A command can only have a single variadic argument.
        Command* addVariadicArgument(std::string name, std::string description, ArgTypeId type); 

        // function to do command
        bool run(std::vector<std::string>args, std::ostream& out) override;

        virtual void printHelp(std::ostream& out) override;

    protected:
        void verifyArgumentValid(std::string name, ArgTypeId type);

        // Argument Handling:
        // may return a nullptr if arguments are invalid.
        std::unique_ptr<UserArgs> parseArguments(std::vector<std::string> rawArguments, std::ostream& out) const;
        
        bool checkArgumentsSize(std::vector<std::string> rawArguments, std::ostream& out) const;

        bool parseVariadicArguments(UserArgs* toReturn, std::vector<std::string> rawArguments, std::ostream& out) const;

        void deleteArgumentValues(UserArgs&) const;

        static bool defaultCommand(UserArgs args, std::ostream& out);
    };  
}

#define COMMAND [](fcli::UserArgs args, std::ostream& out)->bool
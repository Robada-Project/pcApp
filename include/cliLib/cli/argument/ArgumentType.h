#pragma once
#include <functional>
#include <map>
#include <memory>
#include <cli/HasHelpInfo.h>

namespace fcli
{
    class ArgumentType;

    typedef int ArgTypeId;

    typedef std::map<ArgTypeId, std::unique_ptr<ArgumentType>> TypeRegistry;
 
    /*
    Defines a type of argument that FCLI can use. To define your own argument type, 
    you can extend this class and define the abstract member functions, then call Engine::addType and supply a value (as part of an enum, maybe)
    for the type ID. the value should be greater than or equal to fcli::builtins::Types::LAST.
    */
    class ArgumentType : public HasHelpInfo
    {
    private:
    public:
        ArgumentType(std::string name);
        ArgumentType(std::string name, std::string description);
        virtual ~ArgumentType(){}

        ArgumentType* setDescription(std::string description);

        virtual bool CheckStringIsOfType(std::string token) = 0;
      
        // I wonder if there weren't any shenanigans we could pull with templates here...
        // Templates aren't generics though, so might get too sticky to bother with.
        // std::any?
        virtual void* ConvertStringToType(std::string token) = 0;
        virtual void DeleteValue(void* argValue) = 0;

        virtual void printHelp(std::ostream& out) override;
    };

   

}
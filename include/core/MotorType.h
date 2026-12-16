#pragma once
#include <FCLI/Builtins.h>

namespace robadaCLI
{
    enum Types
    {
        MOTOR = fcli::builtins::Types::LAST
    };

    class MotorType : public fcli::ArgumentType
    {
    public:
        MotorType();

        virtual bool CheckStringIsOfType(std::string token);

        virtual void* ConvertStringToType(std::string token);

        virtual void DeleteValue(void* value);
    };
}
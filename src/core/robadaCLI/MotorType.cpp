#include <robadaCLI/MotorType.h>
#include <robadaLib/Motor.h>
using namespace robadaCLI;

MotorType::MotorType(): ArgumentType("motor", "A motor on robada. Valid values are base or shoulder."){}

bool MotorType::CheckStringIsOfType(std::string token)
{
    return (token == "base" || token == "shoulder");
}


void* MotorType::ConvertStringToType(std::string token)
{

    robada::Motors motor = robada::Motors::BASE;
    if(token == "base") motor = robada::Motors::BASE;
    if(token == "shoulder") motor = robada::Motors::SHOULDER;
    return new robada::Motors(motor);

}

void MotorType::DeleteValue(void* value)
{
    delete static_cast<robada::Motors*>(value);
}
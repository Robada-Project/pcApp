#pragma once
#include <FCLI/Engine.h>

namespace robadaCLI
{
    // This is an extension of fcli's engine to support robada specific commands.
    class Engine : public fcli::Engine
    {
    public:
        Engine(std::istream& input, std::ostream& output);
    private:
        // register commands that are shared between GUI and CLI.
        void registerSharedCommands();

    };
}
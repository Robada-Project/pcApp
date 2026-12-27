#pragma once
#include <FCLI/Engine.h>
#include <GamepadMode.h>

namespace robadaCLI
{
    // This is an extension of fcli's engine to support robada specific commands.
    class Engine : public fcli::Engine
    {
    private:
        core::GamepadMode gamepadMode;
    public:
        Engine(std::istream& input, std::ostream& output, bool gamepadSupported);
        void onExit();
    private:
        // register commands that are shared between GUI and CLI.
        void registerSharedCommands();

    };
}
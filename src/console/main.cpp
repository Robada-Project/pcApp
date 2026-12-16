#include <iostream>
#include <cstdlib>
#include <Engine.h>

void registerConsoleCommands(fcli::Engine& engine)
{
    engine.addCommand(nullptr, "clear")
        ->setDescription("Clears the console.")
        ->setImplementation( COMMAND
        {
#ifdef WINDOWS
        std::system("cls");
#else
        // Assume POSIX
        std::system ("clear");
#endif
        return true;
        });
  
}



int main(void)
{
    std::cout<<"Huh!\n";
    try
    {
        robadaCLI::Engine parser(std::cin, std::cout);
        registerConsoleCommands(parser);
        parser.initialize();

        while(parser.interpret());
    }
    catch(const std::exception& e)
    {
        std::cerr <<"pcApp crashed with the following exception: "<< e.what() << '\n';
    }
    
    return 0;
}
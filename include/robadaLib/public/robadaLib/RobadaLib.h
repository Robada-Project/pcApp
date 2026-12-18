#pragma once
#include <memory>
#include <robadaLib/Robada.h>
#include <robadaLib/RequestQueue.h>

namespace robada
{
    // Singleton class that represents the library as a whole.
    class RobadaLib
    {
    private:
        static std::unique_ptr<RobadaLib> instance;

        std::mutex lock;
        RequestQueue requestQueue;
        std::unique_ptr<Robada> robada;

    private:
        RobadaLib();
    public:
        static RobadaLib& getInstance();

        // test function.
        std::future<void> sleep();

        bool isRobadaConnected();
        
        // throws an exception if robada is null (connection not established)
        Robada& getRobada();

        // returns whether connection was successful.
        std::future<bool> connectRobada(int timeoutMilliseconds = 5000);

        std::future<void> disconnectRobada();

    };
}
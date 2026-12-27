#include <robadaLib/RobadaLib.h>
#include <robadaLib/RequestQueue.h>
#include <chrono>
#include <thread>
#include <iostream>
#include <memory>
#include <simpleble/SimpleBLE.h>


using namespace robada;

std::unique_ptr<RobadaLib> RobadaLib::instance(nullptr);

RobadaLib::RobadaLib(): requestQueue(new RequestQueue()), lock(), robada(nullptr)
{ 
}

RobadaLib& RobadaLib::getInstance()
{
    if(instance)
    {
        return *instance;
    }

    // can't use make unique here because the constructor is private.
    instance = std::unique_ptr<RobadaLib>(new RobadaLib());
    return *instance;
}

bool RobadaLib::isRobadaConnected()
{
    return robada.get()!=nullptr;
}

// throws an exception if robada is null (connection not established)
Robada& RobadaLib::getRobada()
{
    std::unique_lock<std::mutex> ul(lock);
    if(robada.get() == nullptr)
    {
        throw std::logic_error("Robada is not connected.\n");
    }

    return *robada;
}

// returns whether connection was successful.
std::future<bool> RobadaLib::connectRobada(int timeoutMilliseconds)
{
    const static std::string DEVICE_NAME ="Robada";
    
    requestQueue->start();

    return requestQueue->submitRequest<bool>(
    [&]()->bool 
    {
        if(robada.get() != nullptr)
        {
            // I suppose technically robada could disconnect and still exist, so do check for that.
            // TODO: Implement events, have robadalib listen for onRobadaDisconnect or something.
            throw std::logic_error("Already connected to Robada!\n");
        }

        if (!SimpleBLE::Adapter::bluetooth_enabled())
        {
            throw std::logic_error("Bluetooth is not enabled or permission has not been granted.\n");
        }
        
        auto adapters = SimpleBLE::Adapter::get_adapters();
        if (adapters.empty()) 
        {
            throw std::logic_error("No Bluetooth adapters found.\n");
        }

        auto adapter = adapters[0];

        // Scan for peripherals
        bool foundRobada = false;
        SimpleBLE::Peripheral device;

        adapter.set_callback_on_scan_found([&](SimpleBLE::Peripheral peripheral) 
        {
            //std::cout << "Found device: " << peripheral.identifier() << " [" << peripheral.address() << "]" << std::endl;
            if(peripheral.identifier() == DEVICE_NAME)
            {
                device = peripheral;
                foundRobada = true;
            }
        
        });

        adapter.scan_for(timeoutMilliseconds);
        if(foundRobada)
        {
            robada = std::make_unique<Robada>(*requestQueue, device);
        }

        return foundRobada;

    });

}

void RobadaLib::disconnectRobada()
{
    // check if robada is already disconnected.
    if(robada.get() == nullptr) return;

    // We submit a request (because disconnecting is a ble thing), but we block for it and then stop the reust queue.
    std::future<void> future = requestQueue->submitRequest<void>(
    [&]()->void {
        robada.reset();
    });

    future.get();
    requestQueue->stop();
}
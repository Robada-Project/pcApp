#include <robadaLib/RequestQueue.h>

using namespace robada;

RequestQueue::RequestQueue() : isRunning(false), thread(), lock(), requests()
{

}

void RequestQueue::start()
{
    if(thread.joinable())
    {
        // already started. Was thinking about throwing an exception here, but this is easier for the time being...
        return;
    }

    // there's nobody to compete with here, so no need to use the mutex.
    isRunning = true;
    thread = std::thread(&RequestQueue::run, this);
}

void RequestQueue::stop()
{
    lock.lock();
    isRunning = false;
    lock.unlock();
    if(thread.joinable())
    {
        thread.join();
    }
}

void RequestQueue::run()
{
    lock.lock();
    while(isRunning)
    {
        
        if(requests.size()!=0) 
        {
            Servicable& request = *(requests.front());
            lock.unlock();
            // service the request while unlocked so as to not block new entries being added to the queue.
            request.serviceRequest();

            lock.lock();
            requests.pop();
            continue;
        }

        // take a moment for another thread to toss something on the queue.
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        lock.lock();

    }

    lock.unlock();
  
}

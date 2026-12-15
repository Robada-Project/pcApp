#pragma once
#include <functional>
#include <any>
#include <vector>

// Currently none of this is implemented. I think it'll prove useful eventually though.

// The idea here is that there are two classes, an Event, which is what the user can subsribe to, and
// and EventSource, which is what the owner creates and uses to trigger the event.

// Event is public facing, EventSource is private facing, if that makes sense. potential subsrcribers of events can't trigger them.
// idk if it's the best plan though, because then each class that uses an even will have to make a getter? I guess you'd have to do that anyways though.
// alternative is just adding a subscribe function for everything instead of an event getter, I guess. But this way you can also unsubscribe.

class Event
{
private:
    EventSource& eventSource;

public:
    Event(EventSource& source);
    void subscribe(std::function<void(std::any)> toSubscribe);
    void unsubscribe(std::function<void(std::any)> subscriber);

};


class EventSource
{
private:
    std::vector<std::function<void(std::any)>> observers;
    Event event;

public:
    EventSource();

    void subscribe(std::function<void(std::any)> toSubscribe);
    void unsubscribe(std::function<void(std::any)> subscriber);
    void triggerEvent(std::any data);
    void clear();
    Event& getEvent();
};

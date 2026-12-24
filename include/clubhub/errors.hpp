#pragma once
#include <stdexcept>

namespace clubhub {

// One small exception class per business rule.
// Throw one with: throw EventFull{};
// The "using" line also allows your own message: EventFull{"12 of 12"}.

class EventFull : public std::runtime_error {  // BR-01
public:
    EventFull() : std::runtime_error{"the event is full"} {}
    using std::runtime_error::runtime_error;
};

class DuplicateRegistration : public std::runtime_error {  // BR-02
public:
    DuplicateRegistration() : std::runtime_error{"already registered for this event"} {}
    using std::runtime_error::runtime_error;
};

class CancellationClosed : public std::runtime_error {  // BR-03
public:
    CancellationClosed() : std::runtime_error{"cancellation closes 24 h before the start"} {}
    using std::runtime_error::runtime_error;
};

class EventInPast : public std::runtime_error {  // BR-04
public:
    EventInPast() : std::runtime_error{"the event has started"} {}
    using std::runtime_error::runtime_error;
};

}  // namespace clubhub
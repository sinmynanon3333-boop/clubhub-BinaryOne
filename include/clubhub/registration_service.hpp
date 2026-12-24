#pragma once
#include <chrono>
#include <string>
#include <vector>

#include "clubhub/errors.hpp"
#include "clubhub/registration.hpp"

namespace clubhub {

// A moment in time, to the second. Time is always a parameter:
// the service never reads the clock of the computer.
using TimePoint = std::chrono::system_clock::time_point;

class RegistrationService {
public:
    // Tells the service about an event (used by the tests and the CLI).
    void addEvent(int eventId, int capacity, TimePoint start);

    // throws EventFull, DuplicateRegistration, EventInPast
    Registration registerStudent(const std::string& studentId, int eventId, TimePoint now);

    // throws CancellationClosed when less than 24 h before the start
    void cancel(const std::string& studentId, int eventId, TimePoint now);

    void checkIn(const std::string& studentId, int eventId);

private:
    struct EventInfo {
        int id;
        int capacity;
        TimePoint start;
    };

    const EventInfo& findEvent(int eventId) const;

    std::vector<EventInfo> events_;
    std::vector<Registration> registrations_;
    int nextId_{1};
};

}
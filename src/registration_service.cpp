#include "clubhub/registration_service.hpp"

#include <stdexcept>
#include <string>

namespace clubhub {

void RegistrationService::addEvent(int eventId, int capacity, TimePoint start) {
    events_.push_back(EventInfo{eventId, capacity, start});
}

const RegistrationService::EventInfo& RegistrationService::findEvent(int eventId) const {
    for (const EventInfo& e : events_) {
        if (e.id == eventId) {
            return e;
        }
    }
    throw std::invalid_argument{"no such event"};
}

Registration RegistrationService::registerStudent(
    const std::string& studentId, int eventId, TimePoint now) {
    const EventInfo& event = findEvent(eventId);

    // Rule BR-04, given as a model: no registration for a past event.
    if (now >= event.start) {
        throw EventInPast{};
    }

    int seatsTaken = 0;
    for (const Registration& r : registrations_) {
        if (r.eventId() != std::to_string(eventId) || r.status() == RegistrationStatus::Cancelled) {
            continue;  // another event, or a cancelled seat: skip it
        }
        // TODO 1 (rule BR-02): if r belongs to the same student,
        // throw DuplicateRegistration.
        if (r.studentId() == studentId) {
            throw DuplicateRegistration{};
        }
        ++seatsTaken;
    }

    // TODO 2 (rule BR-01): if no seat is left (compare seatsTaken
    // with event.capacity), throw EventFull.
    if (seatsTaken >= event.capacity) {
        throw EventFull{};
    }

    Registration registration{nextId_, std::to_string(eventId), studentId, now};
    ++nextId_;
    registrations_.push_back(registration);
    return registration;
}

// cancel and checkIn are given complete. You will test them in Lab-09.
void RegistrationService::cancel(const std::string& studentId, int eventId, TimePoint now) {
    const EventInfo& event = findEvent(eventId);
    for (Registration& r : registrations_) {
        if (r.eventId() == std::to_string(eventId) && r.studentId() == studentId &&
            r.status() != RegistrationStatus::Cancelled) {
            // Rule BR-03: cancellation closes 24 hours before the start.
            if (event.start - now < std::chrono::hours{24}) {
                throw CancellationClosed{};
            }
            r.cancel(now, event.start);
            return;
        }
    }
    throw std::invalid_argument{"no registration to cancel"};
}

void RegistrationService::checkIn(const std::string& studentId, int eventId) {
    for (Registration& r : registrations_) {
        if (r.eventId() == std::to_string(eventId) && r.studentId() == studentId &&
            r.status() != RegistrationStatus::Cancelled) {
            r.checkIn();
            return;
        }
    }
    throw std::invalid_argument{"no registration to check in"};
}

}  // namespace clubhub
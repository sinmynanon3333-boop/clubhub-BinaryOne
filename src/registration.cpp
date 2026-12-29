#include "clubhub/registration.hpp"

#include <chrono>
#include <stdexcept>
#include <utility>

namespace clubhub {

// Constructor
Registration::Registration(
    int id,
    std::string eventId,
    std::string studentId,
    std::chrono::system_clock::time_point registeredAt,
    RegistrationStatus status
)
    : id_(id),
      eventId_(std::move(eventId)),
      studentId_(std::move(studentId)),
      status_(status),
      registeredAt_(registeredAt)
{
    if (id_ <= 0) {
        throw std::invalid_argument(
            "Registration ID must be positive"
        );
    }

    if (eventId_.empty()) {
        throw std::invalid_argument(
            "Event ID cannot be empty"
        );
    }

    if (studentId_.empty()) {
        throw std::invalid_argument(
            "Student ID cannot be empty"
        );
    }
}

// BR-03: Cancellation deadline
void Registration::cancel(
    std::chrono::system_clock::time_point now,
    std::chrono::system_clock::time_point eventStart
)
{
    if (status_ != RegistrationStatus::Registered &&
        status_ != RegistrationStatus::Waitlisted) {
        throw RegistrationError(
            "Only registered or waitlisted students can cancel"
        );
    }

    // Cancellation closes 24 hours before event start
    if (eventStart - now < std::chrono::hours{24}) {
        throw RegistrationError(
            "BR-03: Cancellation must be at least 24 hours before the event"
        );
    }

    status_ = RegistrationStatus::Cancelled;
}

// Check in a registered student
void Registration::checkIn()
{
    if (status_ != RegistrationStatus::Registered) {
        throw RegistrationError(
            "Only registered students can check in"
        );
    }

    status_ = RegistrationStatus::CheckedIn;
}

} // namespace clubhub
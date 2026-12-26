#include "clubhub/club.hpp"

#include <stdexcept>
#include <utility>

namespace clubhub {

// Constructor implementation
Club::Club(int id, std::string name, std::string description)
    : id_(id),
      name_(std::move(name)),
      description_(std::move(description)) {

    if (id_ <= 0) {
        throw std::invalid_argument("Club ID must be positive");
    }

    if (name_.empty()) {
        throw std::invalid_argument("Club name cannot be empty");
    }
}

// Approve a club
void Club::approve() {
    status_ = ClubStatus::Approved;
}

// Publish an event (BR-05)
void Club::publish(Event e) {
    if (status_ != ClubStatus::Approved) {
        throw std::logic_error(
            "BR-05: Club must be approved before publishing events"
        );
    }

    events_.push_back(std::move(e));
}

} // namespace clubhub

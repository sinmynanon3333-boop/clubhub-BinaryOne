#pragma once

#include <string>
#include <vector>

#include "clubhub/event.hpp"

namespace clubhub {

// Enumeration from UML
enum class ClubStatus {
    Pending,
    Approved,
    Rejected
};

class Club {
public:
    // Constructor
    Club(int id, std::string name, std::string description);

    // UML operations
    void publish(Event e);
    void approve();

    // Public const getters
    int id() const noexcept {
        return id_;
    }

    const std::string& name() const noexcept {
        return name_;
    }

    ClubStatus status() const noexcept {
        return status_;
    }

    const std::string& description() const noexcept {
        return description_;
    }

    const std::vector<Event>& events() const noexcept {
        return events_;
    }

private:
    // UML attributes
    int id_;
    std::string name_;
    ClubStatus status_{ClubStatus::Pending};
    std::string description_;

    // UML composition: Club owns Events
    std::vector<Event> events_;
};

} // namespace clubhub
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#pragma once
#include <stdexcept>
#include <string>
#include <vector>
#include "clubhub/event.hpp"

namespace clubhub {
    enum class ClubStatus { Pending, Approved, Rejected };

    class ClubError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
    };

    class Club {
    public:
        Club(int id, std::string name, std::string description = "");

        void approve();
        void reject();
        void publish(Event e); // BR-05: only Approved clubs can publish events

        int id() const noexcept { return id_; }
        const std::string& name() const noexcept { return name_; }
        const std::string& description() const noexcept { return description_; }
        ClubStatus status() const noexcept { return status_; }
        const std::vector<Event>& events() const noexcept { return events_; }

    private:
        int id_;
        std::string name_;
        std::string description_;
        ClubStatus status_ = ClubStatus::Pending;
        std::vector<Event> events_; // Composition: Club 1 *-- 0..* Event
    };
} // namespace clubhub
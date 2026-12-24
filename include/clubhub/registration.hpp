// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#pragma once
#include <chrono>
#include <stdexcept>
#include <string>

namespace clubhub {
    enum class RegistrationStatus { Registered, Cancelled, CheckedIn, Waitlisted };

    class RegistrationError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
    };

    class Registration {
    public:
        Registration(int id, std::string eventId, std::string studentId,
                     std::chrono::system_clock::time_point registeredAt,
                     RegistrationStatus status = RegistrationStatus::Registered);

        void cancel(std::chrono::system_clock::time_point now, std::chrono::system_clock::time_point eventStart);
        void checkIn();

        int id() const noexcept { return id_; }
        const std::string& eventId() const noexcept { return eventId_; }
        const std::string& studentId() const noexcept { return studentId_; }
        RegistrationStatus status() const noexcept { return status_; }
        std::chrono::system_clock::time_point registeredAt() const noexcept { return registeredAt_; }

    private:
        int id_;
        std::string eventId_;   // Association to Event
        std::string studentId_; // Association to Student
        RegistrationStatus status_;
        std::chrono::system_clock::time_point registeredAt_;
    };
} // namespace clubhub
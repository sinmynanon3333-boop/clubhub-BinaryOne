// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#include "clubhub/registration_rules.hpp"
#include <string>

namespace clubhub {
    std::string_view toString(RegistrationStatus s) {
        switch (s) {
            case RegistrationStatus::Registered: return "Registered";
            case RegistrationStatus::Cancelled:  return "Cancelled";
            case RegistrationStatus::CheckedIn:  return "CheckedIn";
            case RegistrationStatus::Waitlisted: return "Waitlisted";
        }
        return "Unknown";
    }

    std::string_view toString(Trigger t) {
        switch (t) {
            case Trigger::SeatFreed: return "SeatFreed";
            case Trigger::Cancel:    return "Cancel";
            case Trigger::CheckIn:   return "CheckIn";
        }
        return "Unknown";
    }

    RegistrationStatus next(RegistrationStatus from, Trigger t) {
        switch (from) {
            case RegistrationStatus::Registered:
                switch (t) {
                    case Trigger::Cancel:    return RegistrationStatus::Cancelled;
                    case Trigger::CheckIn:   return RegistrationStatus::CheckedIn;
                    case Trigger::SeatFreed: break;
                }
                break;

            case RegistrationStatus::Waitlisted:
                switch (t) {
                    case Trigger::SeatFreed: return RegistrationStatus::Registered;
                    case Trigger::Cancel:    return RegistrationStatus::Cancelled;
                    case Trigger::CheckIn:   break;
                }
                break;

            case RegistrationStatus::Cancelled:
            case RegistrationStatus::CheckedIn:
                break;
        }

        throw IllegalTransition{
            std::string{"Illegal transition from "} + std::string{toString(from)} +
            " on trigger " + std::string{toString(t)}
        };
    }
} // namespace clubhub
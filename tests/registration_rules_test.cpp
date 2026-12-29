// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#include <gtest/gtest.h>
#include <chrono>
#include "clubhub/registration_rules.hpp"

using namespace std::chrono_literals;
using clubhub::IllegalTransition;
using clubhub::next;
using clubhub::Registration;
using clubhub::RegistrationError;
using clubhub::RegistrationStatus;
using clubhub::Trigger;

namespace {
    std::chrono::sys_seconds makeTime(int hoursOffset) {
        return std::chrono::sys_days{std::chrono::year{2026} / 12 / 20} + std::chrono::hours{hoursOffset};
    }
}

// --- 4 Legal transitions ---
TEST(RegistrationRules, WaitlistedBecomesRegisteredWhenSeatFreed) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::SeatFreed), RegistrationStatus::Registered);
}

TEST(RegistrationRules, WaitlistedBecomesCancelledOnCancel) {
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::Cancel), RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredBecomesCancelledOnCancel) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::Cancel), RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredBecomesCheckedInOnCheckIn) {
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::CheckIn), RegistrationStatus::CheckedIn);
}

// --- 3+ Illegal transitions ---
TEST(RegistrationRules, CheckedInCannotBeCancelled) {
    EXPECT_THROW(next(RegistrationStatus::CheckedIn, Trigger::Cancel), IllegalTransition);
}

TEST(RegistrationRules, CancelledCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Cancelled, Trigger::CheckIn), IllegalTransition);
}

TEST(RegistrationRules, WaitlistedCannotCheckIn) {
    EXPECT_THROW(next(RegistrationStatus::Waitlisted, Trigger::CheckIn), IllegalTransition);
}

TEST(RegistrationRules, RegisteredIgnoresSeatFreed) {
    EXPECT_THROW(next(RegistrationStatus::Registered, Trigger::SeatFreed), IllegalTransition);
}

// --- Guard tests (BR-03: >= 24h before start) ---
TEST(RegistrationRules, CancelGuardEnforces24HourCutoff) {
    const auto registeredAt = makeTime(0);
    const auto eventStart   = makeTime(48);

    Registration lateReg{1, "E001", "e20230001", registeredAt};
    const auto tooLate = eventStart - 23h;
    EXPECT_THROW(lateReg.cancel(tooLate, eventStart), RegistrationError);
    EXPECT_EQ(lateReg.status(), RegistrationStatus::Registered);

    Registration onTimeReg{2, "E001", "e20230002", registeredAt};
    const auto exactly24h = eventStart - 24h;
    EXPECT_NO_THROW(onTimeReg.cancel(exactly24h, eventStart));
    EXPECT_EQ(onTimeReg.status(), RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, WaitlistedRegistrationCanBeCancelled) {
    const auto registeredAt = makeTime(0);
    const auto eventStart = makeTime(48);
    Registration waitlistedReg{
        3,
        "E001",
        "e20230003",
        registeredAt,
        RegistrationStatus::Waitlisted
    };

    EXPECT_NO_THROW(waitlistedReg.cancel(eventStart - 24h, eventStart));
    EXPECT_EQ(waitlistedReg.status(), RegistrationStatus::Cancelled);
}
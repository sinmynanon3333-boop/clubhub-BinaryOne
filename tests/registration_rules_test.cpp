#include <gtest/gtest.h>
#include "clubhub/registration_rules.hpp"

using clubhub::IllegalTransition;
using clubhub::next;
using clubhub::RegistrationStatus;
using clubhub::Trigger;

TEST(RegistrationRules, WaitlistedBecomesRegisteredWhenSeatFreed)
{
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::SeatFreed),
              RegistrationStatus::Registered);
}

TEST(RegistrationRules, WaitlistedCanBeCancelled)
{
    EXPECT_EQ(next(RegistrationStatus::Waitlisted, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanBeCancelled)
{
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::Cancel),
              RegistrationStatus::Cancelled);
}

TEST(RegistrationRules, RegisteredCanCheckIn)
{
    EXPECT_EQ(next(RegistrationStatus::Registered, Trigger::CheckIn),
              RegistrationStatus::CheckedIn);
}

TEST(RegistrationRules, CheckedInCannotBeCancelled)
{
    EXPECT_THROW(next(RegistrationStatus::CheckedIn, Trigger::Cancel), IllegalTransition);
}

TEST(RegistrationRules, CancelledCannotCheckIn)
{
    EXPECT_THROW(next(RegistrationStatus::Cancelled, Trigger::CheckIn), IllegalTransition);
}

TEST(RegistrationRules, WaitlistedCannotCheckIn)
{
    EXPECT_THROW(next(RegistrationStatus::Waitlisted, Trigger::CheckIn), IllegalTransition);
}

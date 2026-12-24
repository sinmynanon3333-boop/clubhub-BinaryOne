// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ITC Club Hub contributors
#pragma once
#include <stdexcept>
#include <string_view>
#include "clubhub/registration.hpp"

namespace clubhub
{
    enum class Trigger
    {
        SeatFreed,
        Cancel,
        CheckIn
    };

    class IllegalTransition : public std::logic_error
    {
    public:
        using std::logic_error::logic_error;
    };

    std::string_view toString(RegistrationStatus s);
    std::string_view toString(Trigger t);
    RegistrationStatus next(RegistrationStatus from, Trigger t);
} // namespace clubhub
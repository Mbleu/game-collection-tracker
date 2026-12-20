#pragma once
#include <expected>
#include <utility>

// This macro automates the checking of std::expected results and propagates errors upwards
// Usage: ASSIGN_ELSE_RETURN_ERROR(option, get_option(iss))
//        Note that in this example, option does not need a type or predefining, as the macro handles those.
#define ASSIGN_ELSE_RETURN_ERROR(var_to_assign, expr)              \
    auto var_to_assign##_result{expr};                             \
    if (!var_to_assign##_result)                                   \
        return std::unexpected{var_to_assign##_result.error()};    \
    auto var_to_assign{std::move(var_to_assign##_result.value())}

// Similar to ASSIGN_ELSE_RETURN_ERROR but for use when a successful return value is void or not required
// Usage: DO_ELSE_RETURN_ERROR(load_collection())
//        Note that the do while loop is only to avoid edge case compilation errors and never loops more than once
#define DO_ELSE_RETURN_ERROR(expr)                             \
    do {                                                       \
        auto result{expr};                                     \
        if (!result)                                           \
            return std::unexpected{std::move(result.error())}; \
    } while (false)
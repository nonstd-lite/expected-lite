// Copyright 2026 by Muhammad Umar Nadeem
//
// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

struct assertion_failure {};

#define nsel_CONFIG_SELECT_EXPECTED nsel_EXPECTED_NONSTD
#define nsel_CONFIG_ASSERT(condition) ((condition) ? void(0) : throw assertion_failure())
#include "nonstd/expected.hpp"

#include <utility>

template< typename F >
bool rejects( F access )
{
    try
    {
        access();
    }
    catch ( assertion_failure const & )
    {
        return true;
    }
    return false;
}

int main()
{
    nonstd::expected<int, int> value( 42 );
    nonstd::expected<int, int> error( nonstd::unexpect, 7 );
    nonstd::expected<int, int> const & cvalue = value;
    nonstd::expected<int, int> const & cerror = error;
    nonstd::expected<void, int> void_value;
    nonstd::expected<void, int> void_error( nonstd::unexpect, 7 );
    nonstd::expected<void, int> const & cvoid_value = void_value;

    if ( *value != 42 || *cvalue != 42 || *value.operator->() != 42
        || *cvalue.operator->() != 42 || error.error() != 7 || void_error.error() != 7 )
        return 1;

    return !(
        rejects( [&] { (void) *error; } )
        && rejects( [&] { (void) *cerror; } )
        && rejects( [&] { (void) *std::move(error); } )
        && rejects( [&] { (void) *std::move(cerror); } )
        && rejects( [&] { (void) error.operator->(); } )
        && rejects( [&] { (void) cerror.operator->(); } )
        && rejects( [&] { (void) value.error(); } )
        && rejects( [&] { (void) cvalue.error(); } )
        && rejects( [&] { (void) std::move(value).error(); } )
        && rejects( [&] { (void) std::move(cvalue).error(); } )
        && rejects( [&] { (void) void_value.error(); } )
        && rejects( [&] { (void) cvoid_value.error(); } )
        && rejects( [&] { (void) std::move(void_value).error(); } )
        && rejects( [&] { (void) std::move(cvoid_value).error(); } )
    );
}

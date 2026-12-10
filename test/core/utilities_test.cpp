//
// (c) Copyright 2026 DESY
//
// This file is part of h5cpp.
//
// This library is free software; you can redistribute it and/or modify it
// under the terms of the GNU Lesser General Public License as published
// by the Free Software Foundation; either version 2.1 of the License, or
// (at your option) any later version.
//
// This library is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
// or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
// License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library; if not, write to the
// Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor
// Boston, MA  02110-1301 USA
// ===========================================================================
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/core/utilities.hpp>
#include <cstdint>
#include <stdexcept>

TEST_CASE("signed2unsigned conversion") {
  SECTION("values which fit into the target type") {
    REQUIRE(signed2unsigned<std::uint8_t>(0) == 0);
    REQUIRE(signed2unsigned<std::uint8_t>(255) == 255);
    REQUIRE(signed2unsigned<std::uint64_t>(std::int64_t(1) << 40) ==
            std::uint64_t(1) << 40);
  }
  SECTION("negative values") {
    REQUIRE_THROWS_AS(signed2unsigned<std::uint8_t>(-1), std::range_error);
  }
  SECTION("values which don't fit into the target type") {
    REQUIRE_THROWS_AS(signed2unsigned<std::uint8_t>(256), std::range_error);
    REQUIRE_THROWS_AS(signed2unsigned<std::uint8_t>(300), std::range_error);
    REQUIRE_THROWS_AS(signed2unsigned<std::uint16_t>(std::int64_t(1) << 20),
                      std::range_error);
  }
}

TEST_CASE("unsigned2signed conversion") {
  REQUIRE(unsigned2signed<std::int8_t>(127u) == 127);
  REQUIRE_THROWS_AS(unsigned2signed<std::int8_t>(128u), std::range_error);
}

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
// WITHOUT ANY WARRANTY; without even the implied warranty ofMERCHANTABILITY
// or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
// License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library; if not, write to the
// Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor
// Boston, MA  02110-1301 USA
// ===========================================================================
//
// Author: Jan Kotanski <jan.kotanski@desy.de>
// Created on: Dec 9, 2026
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <string>
#include <vector>

using namespace hdf5;

SCENARIO("reading attributes into new instances") {
  auto f = file::create("attribute_read_value_test.h5",
                        file::AccessFlags::Truncate);
  auto root = f.root();

  GIVEN("a scalar attribute") {
    root.attributes.create<int>("count").write(7);
    THEN("a scalar value is read") {
      REQUIRE(root.attributes["count"].read<int>() == 7);
    }
  }

  GIVEN("a multidimensional attribute") {
    std::vector<double> data{0.5, 1.5, 2.5, 3.5, 4.5, 5.5};
    root.attributes.create<double>("matrix", {2, 3}).write(data);
    THEN("a vector of all elements is read") {
      REQUIRE(root.attributes["matrix"].read<std::vector<double>>() == data);
    }
    THEN("a scalar value cannot be read from all elements") {
      REQUIRE_THROWS_AS(root.attributes["matrix"].read<double>(),
                        std::runtime_error);
    }
  }

  GIVEN("a string attribute") {
    root.attributes.create<std::string>("author").write(std::string("me"));
    THEN("a string is read") {
      REQUIRE(root.attributes["author"].read<std::string>() == "me");
    }
  }

  GIVEN("an attribute of strings") {
    std::vector<std::string> data{"x", "y", "z"};
    root.attributes.create<std::string>("axes", {3}).write(data);
    THEN("a vector of strings is read") {
      REQUIRE(root.attributes["axes"].read<std::vector<std::string>>() ==
              data);
    }
  }
}

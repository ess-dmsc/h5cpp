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
#include <h5cpp/contrib/stl/stl.hpp>
#include <array>
#include <complex>
#include <numeric>
#include <string>
#include <vector>

using namespace hdf5;
using Ints = std::vector<int>;
using Strings = std::vector<std::string>;

// the dataspace traits which create instances for a dataspace
static_assert(dataspace::detail::HasTraitAllocate<Ints>::value, "");
static_assert(dataspace::detail::HasTraitAllocate<Strings>::value, "");
static_assert(!dataspace::detail::HasTraitAllocate<int>::value, "");
static_assert(!dataspace::detail::HasTraitAllocate<std::string>::value, "");

SCENARIO("reading datasets into new instances") {
  auto f = file::create("dataset_read_value_test.h5",
                        file::AccessFlags::Truncate);
  auto root = f.root();

  GIVEN("a scalar dataset") {
    node::Dataset dataset(root, "scalar", datatype::create<int>(),
                          dataspace::Scalar());
    dataset.write(42);
    THEN("a scalar value is read") {
      REQUIRE(dataset.read<int>() == 42);
    }
    THEN("a vector of one element is read") {
      REQUIRE(dataset.read<Ints>() == Ints({42}));
    }
  }

  GIVEN("a one dimensional dataset") {
    Ints data(10);
    std::iota(data.begin(), data.end(), 0);
    node::Dataset dataset(root, "data", datatype::create<int>(),
                          dataspace::Simple({10}));
    dataset.write(data);
    THEN("a vector of all elements is read") {
      REQUIRE(dataset.read<Ints>() == data);
    }
    THEN("a vector of a different type is read") {
      REQUIRE(dataset.read<std::vector<double>>() ==
              std::vector<double>(data.begin(), data.end()));
    }
    THEN("a std::array of the size of the dataset is read") {
      auto values = dataset.read<std::array<int, 10>>();
      REQUIRE(Ints(values.begin(), values.end()) == data);
    }
    THEN("a selection is read into a vector of the selected elements") {
      REQUIRE(dataset.read<Ints>(dataspace::Hyperslab{{3}, {4}}) ==
              Ints({3, 4, 5, 6}));
    }
    THEN("a scalar value cannot be read from all elements") {
      REQUIRE_THROWS_AS(dataset.read<int>(), std::runtime_error);
    }
    THEN("a single element is read into a scalar value") {
      REQUIRE(dataset.read<int>(dataspace::Hyperslab{{7}, {1}}) == 7);
    }
    THEN("the dataset transfer property list can be given") {
      property::DatasetTransferList dtpl;
      REQUIRE(dataset.read<Ints>(dtpl) == data);
      REQUIRE(dataset.read<Ints>(dataspace::Hyperslab{{8}, {2}}, dtpl) ==
              Ints({8, 9}));
    }
  }

  GIVEN("a two dimensional dataset") {
    Ints data(12);
    std::iota(data.begin(), data.end(), 0);
    node::Dataset dataset(root, "image", datatype::create<int>(),
                          dataspace::Simple({3, 4}));
    dataset.write(data);
    THEN("all elements are read") {
      REQUIRE(dataset.read<Ints>() == data);
    }
    THEN("a row is read") {
      REQUIRE(dataset.read<Ints>(dataspace::Hyperslab{{1, 0}, {1, 4}}) ==
              Ints({4, 5, 6, 7}));
    }
    THEN("a column is read") {
      REQUIRE(dataset.read<Ints>(dataspace::Hyperslab{{0, 2}, {3, 1}}) ==
              Ints({2, 6, 10}));
    }
  }

  GIVEN("an empty extensible dataset") {
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({16});
    node::Dataset dataset(root, "empty", datatype::create<int>(),
                          dataspace::Simple({0}, {dataspace::Simple::unlimited}),
                          property::LinkCreationList(), dcpl);
    THEN("an empty vector is read") {
      REQUIRE(dataset.read<Ints>().empty());
    }
  }

  GIVEN("a dataset of variable length strings") {
    Strings data{"one", "two", "three"};
    node::Dataset dataset(root, "names", datatype::create<std::string>(),
                          dataspace::Simple({3}));
    dataset.write(data);
    THEN("a vector of strings is read") {
      REQUIRE(dataset.read<Strings>() == data);
    }
    THEN("a selected string is read") {
      REQUIRE(dataset.read<std::string>(dataspace::Hyperslab{{2}, {1}}) ==
              "three");
    }
  }

  GIVEN("a dataset of fixed length strings") {
    auto string_type = datatype::String::fixed(5);
    string_type.padding(datatype::StringPad::NullTerm);
    Strings data{"AAAAA", "BBBBB", "CCCCC", "DDDDD"};
    node::Dataset dataset(root, "fixed", string_type, dataspace::Simple({2, 2}));
    dataset.write(data, string_type, dataspace::Simple({2, 2}));
    THEN("a vector of strings is read") {
      REQUIRE(dataset.read<Strings>() == data);
    }
    THEN("a selected string is read") {
      REQUIRE(dataset.read<std::string>(dataspace::Hyperslab{{1, 0}, {1, 1}}) ==
              "CCCCC");
    }
    THEN("the strings are read into an existing vector of a const dataset") {
      const node::Dataset &const_dataset = dataset;
      Strings buffer(4);
      const_dataset.read(buffer);
      REQUIRE(buffer == data);
    }
    THEN("a selection is read into an existing vector") {
      Strings buffer(2);
      dataset.read(buffer, dataspace::Hyperslab{{0, 1}, {2, 1}});
      REQUIRE(buffer == Strings({"BBBBB", "DDDDD"}));
    }
  }

  GIVEN("a scalar complex dataset") {
    std::complex<double> value(1.5, -2.0);
    node::Dataset dataset(root, "complex",
                          datatype::create<std::complex<double>>(),
                          dataspace::Scalar());
    dataset.write(value);
    THEN("a type without allocate() in its trait is read") {
      REQUIRE(dataset.read<std::complex<double>>() == value);
    }
  }
}

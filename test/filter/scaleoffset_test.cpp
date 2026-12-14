//
// (c) Copyright 2017 DESY,ESS
//               2020 Eugen Wintersberger <eugen.wintersberger@gmail.com>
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
// Authors:
//         Eugen Wintersberger <eugen.wintersberger@gmail.com>
//         Jan Kotanski <jan.kotanski@desy.de>
// Created on: Dec 20, 2020
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <h5cpp/contrib/stl/stl.hpp>

using namespace hdf5;

SCENARIO("ScalaOffset filter tests") {
  GIVEN("a default constructed instance") {
    filter::ScaleOffset filter;
    THEN("we can expect") {
      REQUIRE(filter.id() == H5Z_FILTER_SCALEOFFSET);
      REQUIRE(filter.is_decoding_enabled());
      REQUIRE(filter.is_encoding_enabled());
    }
    THEN("we can set the scale type to FLOAT_DSCALE") {
      filter.scale_type(filter::ScaleOffset::ScaleType::FloatDScale);
      REQUIRE(filter.scale_type() == filter::ScaleOffset::ScaleType::FloatDScale);
    }
    THEN("we can set the scale factor to FLOAT_ESCALE") {
      filter.scale_type(filter::ScaleOffset::ScaleType::FloatEScale);
      REQUIRE(filter.scale_type() == filter::ScaleOffset::ScaleType::FloatEScale);
    }
    THEN("we can set the scale factor to 4") {
      filter.scale_factor(4);
      REQUIRE(filter.scale_factor() == 4);
    }
  }

  GIVEN("a filter constructed for integer") {
    filter::ScaleOffset scaleoffset(filter::ScaleOffset::ScaleType::Int, 2);
    THEN("the filter has the following properties") {
      REQUIRE(scaleoffset.scale_type() == filter::ScaleOffset::ScaleType::Int);
      REQUIRE(scaleoffset.scale_factor() == 2);
    }
    AND_GIVEN("a dataset creation property list") {
      property::DatasetCreationList dcpl;
      THEN("we can apply this filter to the property list") {
        scaleoffset(dcpl);
        REQUIRE(dcpl.nfilters() == 1u);

        AND_GIVEN("an external filter instance") {
          filter::ExternalFilters filters;
          THEN("we can load the filters back from the property list") {
            auto flags = filters.fill(dcpl);
            REQUIRE(filters.size() == 1lu);
            REQUIRE(flags.size() == 1lu);

            // check here the filter parameters
            REQUIRE(flags[0] == filter::Availability::Optional);
            using r = std::vector<unsigned int>;
            REQUIRE_THAT(filters[0].cd_values(), Catch::Matchers::Equals(r{2, 2}));
            REQUIRE(filters[0].is_decoding_enabled());
            REQUIRE(filters[0].is_encoding_enabled());
            REQUIRE(filters[0].id() ==
                    static_cast<int>(H5Z_FILTER_SCALEOFFSET));
            REQUIRE(filters[0].name() == "scaleoffset");
          }
        }
      }
    }
  }
}

SCENARIO("reading the scale-offset filter of a dataset") {
  auto f = file::create("scaleoffset_dataset_test.h5",
                        file::AccessFlags::Truncate);
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({16});
  filter::ScaleOffset scaleoffset(filter::ScaleOffset::ScaleType::Int, 2);
  scaleoffset(dcpl);

  GIVEN("a dataset with the scale-offset filter") {
    node::Dataset dataset(f.root(), "data", datatype::create<int>(),
                          dataspace::Simple{{64}},
                          property::LinkCreationList(), dcpl);
    THEN("the filter of the dataset is read with all its parameters") {
      // HDF5 stores 20 parameters for the filter of a dataset, i.e. more
      // than the default buffer for the parameters
      filter::ExternalFilters filters;
      REQUIRE_NOTHROW(filters = dataset.filters());
      REQUIRE(filters.size() == 1lu);
      REQUIRE(filters[0].id() == static_cast<int>(H5Z_FILTER_SCALEOFFSET));
      auto cd_values = filters[0].cd_values();
      REQUIRE(cd_values.size() == 20lu);
      REQUIRE(cd_values[0] == static_cast<unsigned int>(H5Z_SO_INT));
      REQUIRE(cd_values[1] == 2u);
    }
    THEN("the parameters do not depend on the size of the buffer") {
      filter::ExternalFilters small, large;
      small.fill(dataset.creation_list(), 2);
      large.fill(dataset.creation_list(), 32);
      REQUIRE(small.size() == 1lu);
      REQUIRE_THAT(small[0].cd_values(),
                   Catch::Matchers::Equals(large[0].cd_values()));
      REQUIRE(small[0].name() == "scaleoffset");
    }
  }
}

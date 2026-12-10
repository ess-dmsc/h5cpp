//
// (c) Copyright 2017 DESY,ESS
//               2020 Eugen Wintersberger <eugen.wintersberger@gmail.com>
//
// This file is part of h5pp.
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
//         Eugen Wintersberger <eugen.wintersberger@gmail.com>
// Created on: Sep 3, 2019
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <h5cpp/contrib/stl/stl.hpp>

using namespace hdf5;

using CdValues = std::vector<unsigned int>;
using Catch::Matchers::Equals;

SCENARIO("External filter LZ4") {
  const unsigned int FILTER_LZ4 = 32004;
  GIVEN("a filter instance") {
    filter::ExternalFilter filter(FILTER_LZ4, {0u, 0u});
    THEN("the id must be") {
      REQUIRE(filter.id() == static_cast<int>(FILTER_LZ4));
    }
    THEN("the filter parameters must be") {
      REQUIRE_THAT(filter.cd_values(), Equals(CdValues{0u, 0u}));
    }
  }
}

SCENARIO("External filter BitShuffle with LZ4") {
  const unsigned int FILTER_BITSHUFFLE = 32008;
  CdValues params{0u, 2u};
  GIVEN("a filter instance") {
    filter::ExternalFilter bfilter(FILTER_BITSHUFFLE, {0u, 2u});
    THEN("we can expect for the id") {
      REQUIRE(bfilter.id() == static_cast<int>(FILTER_BITSHUFFLE));
    }
    THEN("we get for the filter paramters") {
      REQUIRE_THAT(bfilter.cd_values(), Equals(params));
    }
    if (filter::is_filter_available(FILTER_BITSHUFFLE)) {
      AND_GIVEN("a dataset creation property list") {
        property::DatasetCreationList dcpl;
        WHEN("we appy the filter to the property list") {
          REQUIRE_NOTHROW(bfilter(dcpl));
          THEN("we can retrieve the filters back from the list") {
            filter::ExternalFilters filters;
            auto flags = filters.fill(dcpl);
            REQUIRE(filters.size() == 1lu);
            REQUIRE(flags.size() == 1lu);
            REQUIRE(flags[0] == filter::Availability::Mandatory);
            REQUIRE_THAT(filters[0].cd_values(), Equals(params));
            REQUIRE(filters[0].id() == static_cast<int>(FILTER_BITSHUFFLE));
            REQUIRE(filters[0].name() ==
                    "bitshuffle; see https://github.com/kiyo-masui/bitshuffle");
          }
        }
      }
    }
  }
}

SCENARIO("deflate filter as external filter") {
  CdValues params{8u};

  GIVEN("a filter instance") {
    filter::ExternalFilter filter(H5Z_FILTER_DEFLATE, params);
    AND_GIVEN("an instance of a dataset creation property list") {
      property::DatasetCreationList dcpl;
      WHEN("we apply the filter to the list") {
        filter(dcpl);
        AND_THEN("there should be one filter attached to the list") {
          REQUIRE(dcpl.nfilters() == 1u);
        }
        THEN("we can read the filter list from the property list") {
          filter::ExternalFilters filters;
          auto flags = filters.fill(dcpl);
          AND_THEN("we ge the following parameters") {
            REQUIRE(filters.size() == 1lu);
            REQUIRE(flags.size() == 1lu);
            REQUIRE(flags[0] == filter::Availability::Mandatory);
            REQUIRE_THAT(filters[0].cd_values(), Equals(params));
            REQUIRE(filters[0].id() == static_cast<int>(H5Z_FILTER_DEFLATE));
            REQUIRE(filters[0].name() == "deflate");
          }
        }
      }
    }
  }
}

SCENARIO("deflate and shuffle filters as external filter") {
  CdValues deflate_params{8u};
  CdValues shuffle_params{};
  GIVEN("a shuffle filter instance") {
    filter::Shuffle shuffle;
    AND_GIVEN("a deflate filter instance") {
      filter::ExternalFilter filter(H5Z_FILTER_DEFLATE, {8u});
      AND_GIVEN("a dataset creation property list") {
        property::DatasetCreationList dcpl;
        WHEN("we apply the two filters to the list") {
          filter(dcpl);
          shuffle(dcpl);
          THEN("two lists should be attached to the property list") {
            REQUIRE(dcpl.nfilters() == 2u);
          }
          THEN("we can read the filters back to an external filters instance") {
            filter::ExternalFilters filters;
            auto flags = filters.fill(dcpl);
            AND_THEN("we get") {
              REQUIRE(filters.size() == 2lu);
              REQUIRE(flags.size() == 2lu);
              REQUIRE(flags[0] == filter::Availability::Mandatory);
              REQUIRE(flags[1] == filter::Availability::Optional);
              REQUIRE_THAT(filters[0].cd_values(), Equals(deflate_params));
              REQUIRE(filters[0].id() == static_cast<int>(H5Z_FILTER_DEFLATE));
              REQUIRE(filters[0].name() == "deflate");
              REQUIRE(filters[0].is_decoding_enabled());
              REQUIRE(filters[0].is_encoding_enabled());
              REQUIRE_THAT(filters[1].cd_values(), Equals(shuffle_params));
              REQUIRE(filters[1].id() == static_cast<int>(H5Z_FILTER_SHUFFLE));
              REQUIRE(filters[1].is_decoding_enabled());
              REQUIRE(filters[1].is_encoding_enabled());
              REQUIRE(filters[1].name() == "shuffle");
            }
          }
        }
      }
    }
  }
}

SCENARIO("External filter Blosc LZ4") {
  const unsigned int FILTER_BLOSC = 32001;

  /* 0 to 3 (inclusive) param slots are reserved. */
  /* 4: compression level */
  /* 5: 0: shuffle not active, 1: shuffle active */
  /* 6: the actual compressor to use, 0: BLOSC_BLOSCLZ */

  CdValues params{0u, 0u, 0u, 0u, 4u, 0u, 0u};

  GIVEN("a filter instance") {
    filter::ExternalFilter bloscfilter(FILTER_BLOSC, {0u, 0u, 0u, 0u, 4u, 0u, 0u});
    THEN("we can expect for the id") {
      REQUIRE(bloscfilter.id() == static_cast<int>(FILTER_BLOSC));
    }
    THEN("we get for the filter paramters") {
      REQUIRE_THAT(bloscfilter.cd_values(), Equals(params));
    }
    if (filter::is_filter_available(FILTER_BLOSC)) {
      AND_GIVEN("a dataset creation property list") {
        property::DatasetCreationList dcpl;
        WHEN("we appy the filter to the property list") {
          REQUIRE_NOTHROW(bloscfilter(dcpl));
          THEN("we can retrieve the filters back from the list") {
            filter::ExternalFilters filters;
            auto flags = filters.fill(dcpl);
            REQUIRE(filters.size() == 1lu);
            REQUIRE(flags.size() == 1lu);
            REQUIRE(flags[0] == filter::Availability::Mandatory);
            REQUIRE_THAT(filters[0].cd_values(), Equals(params));
            REQUIRE(filters[0].id() == static_cast<int>(FILTER_BLOSC));
	    if (filters[0].name() != "blosc")
	      REQUIRE(filters[0].name() ==
		      "HDF5 blosc filter; see http://www.hdfgroup.org/services/contributions.html");
          }
        }
      }
    }
  }
}

SCENARIO("reading the parameters of several filters") {
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({10});
  GIVEN("a filter without parameters followed by a filter with parameters") {
    filter::Fletcher32()(dcpl);
    filter::Deflate(9)(dcpl);
    THEN("the parameters of every filter are read") {
      filter::ExternalFilters filters;
      auto flags = filters.fill(dcpl);
      REQUIRE(filters.size() == 2lu);
      REQUIRE(flags.size() == 2lu);
      REQUIRE(filters[0].id() == static_cast<int>(H5Z_FILTER_FLETCHER32));
      REQUIRE(filters[0].cd_values().empty());
      REQUIRE(filters[1].id() == static_cast<int>(H5Z_FILTER_DEFLATE));
      REQUIRE_THAT(filters[1].cd_values(), Equals(CdValues{9u}));
    }
    THEN("the filters can be read without their names") {
      filter::ExternalFilters filters;
      filters.fill(dcpl, 16, 0);
      REQUIRE(filters.size() == 2lu);
      REQUIRE(filters[1].name().empty());
      REQUIRE_THAT(filters[1].cd_values(), Equals(CdValues{9u}));
    }
    THEN("the parameters are read with a too small buffer") {
      filter::ExternalFilters filters;
      filters.fill(dcpl, 0);
      REQUIRE(filters.size() == 2lu);
      REQUIRE(filters[0].cd_values().empty());
      REQUIRE_THAT(filters[1].cd_values(), Equals(CdValues{9u}));
    }
  }
}

SCENARIO("checking the availability of filters") {
  THEN("built-in filters are available") {
    REQUIRE(filter::is_filter_available(H5Z_FILTER_DEFLATE));
    REQUIRE(filter::is_filter_available(H5Z_FILTER_SHUFFLE));
  }
  THEN("identifiers outside of the valid range are not available") {
    REQUIRE_FALSE(filter::is_filter_available(-1));
    REQUIRE_FALSE(filter::is_filter_available(H5Z_FILTER_MAX + 1));
  }
  THEN("an unregistered identifier is not available") {
    REQUIRE_FALSE(filter::is_filter_available(31999));
  }
}

SCENARIO("availability of the built-in filters") {
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({10});
  GIVEN("built-in filters applied without a flag") {
    filter::Deflate(9)(dcpl);
    filter::Shuffle()(dcpl);
    filter::NBit()(dcpl);
    filter::Fletcher32()(dcpl);
    THEN("they have the default availability of HDF5") {
      filter::ExternalFilters filters;
      auto flags = filters.fill(dcpl);
      REQUIRE(flags.size() == 4lu);
      REQUIRE(flags[0] == filter::Availability::Optional);
      REQUIRE(flags[1] == filter::Availability::Optional);
      REQUIRE(flags[2] == filter::Availability::Optional);
      REQUIRE(flags[3] == filter::Availability::Mandatory);
      REQUIRE_THAT(filters[0].cd_values(), Equals(CdValues{9u}));
    }
  }
  GIVEN("built-in filters applied with an explicit flag") {
    filter::Deflate(9)(dcpl, filter::Availability::Mandatory);
    filter::Shuffle()(dcpl, filter::Availability::Mandatory);
    filter::Fletcher32()(dcpl, filter::Availability::Optional);
    THEN("the requested availability is set") {
      filter::ExternalFilters filters;
      auto flags = filters.fill(dcpl);
      REQUIRE(flags.size() == 3lu);
      REQUIRE(flags[0] == filter::Availability::Mandatory);
      REQUIRE(flags[1] == filter::Availability::Mandatory);
      REQUIRE(flags[2] == filter::Availability::Optional);
      REQUIRE_THAT(filters[0].cd_values(), Equals(CdValues{9u}));
    }
    AND_THEN("a dataset with these filters can be written and read") {
      auto f = file::create("filter_availability.h5",
                            file::AccessFlags::Truncate);
      node::Dataset dataset(f.root(), "data", datatype::create<int>(),
                            dataspace::Simple({20}),
                            property::LinkCreationList(), dcpl);
      std::vector<int> data(20, 7);
      dataset.write(data);
      std::vector<int> buffer(20);
      dataset.read(buffer);
      REQUIRE(buffer == data);
    }
  }
  GIVEN("a built-in filter applied through a reference to the base class") {
    filter::Deflate deflate(5);
    const filter::Filter &base = deflate;
    base(dcpl);
    THEN("the default of the base class is used, i.e. mandatory") {
      filter::ExternalFilters filters;
      auto flags = filters.fill(dcpl);
      REQUIRE(flags.size() == 1lu);
      REQUIRE(flags[0] == filter::Availability::Mandatory);
    }
  }
}

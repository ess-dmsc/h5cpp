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
// Author: Eugen Wintersberger <eugen.wintersberger@gmail.com>
// Created on: Sep 12, 2017
//

#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <string>

using namespace hdf5;

SCENARIO("dataset construction") {
  auto f = file::create("dataset_test.h5", file::AccessFlags::Truncate);
  auto r = f.root();

  GIVEN("a default constructed dataset") {
    node::Dataset dset;
    THEN("method access throws exceptions") {
      REQUIRE_THROWS_AS(dset.dataspace(), std::runtime_error);
      REQUIRE_THROWS_AS(dset.datatype(), std::runtime_error);
      REQUIRE_THROWS_AS(dset.extent({10, 100}), std::runtime_error);
    }
  }

  GIVEN("a node reference to the root group") {
    const node::Node& root_node = r;
    THEN("attempting to construct a dataset from this reference will fail") {
      REQUIRE_THROWS_AS(node::Dataset(root_node), std::runtime_error);
    }
  }

  GIVEN("an integer datatype") {
    auto dt = datatype::create<int>();
    AND_GIVEN("a scalar datatspace") {
      auto ds = dataspace::Scalar{};
      THEN("we can construct a dataset from this below the root group") {
        node::Dataset dset(r, "data", dt, ds);
        WHEN("checking the dataset properties") {
          REQUIRE(dset.dataspace().type() == dataspace::Type::Scalar);
          REQUIRE(dset.datatype().get_class() == datatype::Class::Integer);
        }
        WHEN("trying to set the extend") {
          THEN("the operation must fail") {
            REQUIRE_THROWS_AS(dset.extent({10}), std::runtime_error);
          }
        }
        GIVEN("a node reference to the dataset") {
          const node::Node& dset_ref = dset;
          THEN("a copy of the dataset can be constructed") {
            node::Dataset dset_copy(dset_ref);
            AND_THEN("the path must be the same as to the original") { 
              REQUIRE(dset_copy.link().path().name() == "data");
            }
          }
        }
      }
    }
  }
}

#if H5_VERSION_GE(1, 10, 0)
SCENARIO("writing a dataset in SWMR mode") {
  const std::string filename = "dataset_swmr_test.h5";
  property::FileAccessList fapl;
  fapl.library_version_bounds(property::LibVersion::Latest,
                              property::LibVersion::Latest);
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({4});
  const std::vector<int> data{1, 2, 3, 4};

  GIVEN("a file with the latest file format and an extendible dataset") {
    {
      auto f = file::create(filename, file::AccessFlags::Truncate,
                            property::FileCreationList(), fapl);
      dataspace::Simple space{{0}, {dataspace::Simple::unlimited}};
      node::Dataset dset(f.root(), "data", datatype::create<int>(), space,
                         property::LinkCreationList(), dcpl);
      node::Group(f.root(), "entry");

      THEN("we can switch to SWMR writing and flush the appended data") {
        REQUIRE((static_cast<file::AccessFlagsBase>(f.intent()) &
                 H5F_ACC_SWMR_WRITE) == 0);
        REQUIRE_NOTHROW(f.start_swmr_write());
        REQUIRE((static_cast<file::AccessFlagsBase>(f.intent()) &
                 H5F_ACC_SWMR_WRITE) != 0);
        dset.extent({4});
        dset.write(data);
        REQUIRE_NOTHROW(dset.flush());
        AND_THEN("any object can be flushed as a node") {
          const node::Node &node = dset;
          REQUIRE_NOTHROW(node.flush());
          node::Node group = f.root()["entry"];
          REQUIRE_NOTHROW(group.flush());
        }
      }
      THEN("flushing a closed dataset fails") {
        node::Dataset closed = dset;
        closed.close();
        REQUIRE_THROWS_AS(closed.flush(), std::runtime_error);
        node::Node &node = closed;
        REQUIRE_THROWS_AS(node.flush(), std::runtime_error);
        AND_THEN("the dataset flush is used for a dataset as a node") {
          std::string message;
          try {
            node.flush();
          } catch (const std::runtime_error &error) {
            message = error.what();
          }
          REQUIRE(message.find("Failure to flush dataset") !=
                  std::string::npos);
        }
      }
    }
  }

  GIVEN("data written and flushed in SWMR writing mode") {
    {
      auto f = file::create(filename, file::AccessFlags::Truncate,
                            property::FileCreationList(), fapl);
      dataspace::Simple space{{0}, {dataspace::Simple::unlimited}};
      node::Dataset dset(f.root(), "data", datatype::create<int>(), space,
                         property::LinkCreationList(), dcpl);
      f.start_swmr_write();
      dset.extent({4});
      dset.write(data);
      dset.flush();
    }
    THEN("a reader in SWMR reading mode can read it") {
      auto f = file::open(filename, file::AccessFlags::SWMRRead, fapl);
      REQUIRE(f.intent() == file::AccessFlags::SWMRRead);
      node::Dataset dset = f.root()["data"];
      REQUIRE_NOTHROW(dset.refresh());
      REQUIRE(dset.dataspace().size() ==
              static_cast<hssize_t>(data.size()));
      std::vector<int> read(data.size());
      dset.read(read);
      REQUIRE(read == data);
    }
  }

  GIVEN("a file opened read-only") {
    {
      auto f = file::create(filename, file::AccessFlags::Truncate,
                            property::FileCreationList(), fapl);
    }
    auto f = file::open(filename, file::AccessFlags::ReadOnly, fapl);
    THEN("SWMR writing can't be started") {
      REQUIRE_THROWS_AS(f.start_swmr_write(), std::runtime_error);
    }
  }

  GIVEN("a file without the latest file format") {
    auto f = file::create(filename, file::AccessFlags::Truncate);
    THEN("SWMR writing can't be started") {
      REQUIRE_THROWS_AS(f.start_swmr_write(), std::runtime_error);
    }
  }
}
#endif

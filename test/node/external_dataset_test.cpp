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
// Created on: Dec 1, 2026
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

using namespace hdf5;

namespace {

using DataVector = std::vector<uint32_t>;

void write_raw(const fs::path &path, size_t header, const DataVector &data) {
  std::ofstream stream(path.string(), std::ios::binary);
  std::string head(header, 'H');
  stream.write(head.data(), static_cast<std::streamsize>(head.size()));
  stream.write(reinterpret_cast<const char *>(data.data()),
               static_cast<std::streamsize>(data.size() * sizeof(uint32_t)));
}

DataVector read_raw(const fs::path &path, size_t header, size_t size) {
  std::ifstream stream(path.string(), std::ios::binary);
  stream.seekg(static_cast<std::streamoff>(header));
  DataVector data(size);
  stream.read(reinterpret_cast<char *>(data.data()),
              static_cast<std::streamsize>(size * sizeof(uint32_t)));
  return data;
}

}  // namespace

SCENARIO("datasets with external files") {
  auto type = datatype::create<uint32_t>();
  fs::path raw = fs::absolute("external_dataset_raw.bin");
  write_raw(raw, 16, {1, 2, 3, 4, 5, 6});
  auto file = file::create("external_dataset_test.h5",
                           file::AccessFlags::Truncate);

  GIVEN("a dataset stored in a segment of a raw file") {
    property::DatasetCreationList dcpl;
    dcpl.external(raw, 16, 24);
    node::Dataset dataset(file.root(), "data", type,
                          dataspace::Simple({2, 3}),
                          property::LinkCreationList(), dcpl);
    THEN("the dataset reads the data of the raw file") {
      DataVector buffer(6);
      dataset.read(buffer);
      REQUIRE(buffer == DataVector({1, 2, 3, 4, 5, 6}));
      REQUIRE(dataset.creation_list().external_count() == 1u);
      REQUIRE(dataset.creation_list().layout() ==
              property::DatasetLayout::Contiguous);
    }
    WHEN("writing data to the dataset") {
      dataset.write(DataVector{7, 8, 9, 10, 11, 12});
      file.flush(file::Scope::Global);
      THEN("the data is written into the raw file after the header") {
        REQUIRE(read_raw(raw, 16, 6) == DataVector({7, 8, 9, 10, 11, 12}));
      }
    }
  }

  GIVEN("a dataset stored in two raw files with an unlimited dimension") {
    fs::path part1 = fs::absolute("external_dataset_part1.bin");
    fs::path part2 = fs::absolute("external_dataset_part2.bin");
    write_raw(part1, 0, {1, 2, 3});
    write_raw(part2, 8, {4, 5, 6});
    property::DatasetCreationList dcpl;
    dcpl.external(part1, 0, 12);
    dcpl.external(part2, 8);
    node::Dataset dataset(
        file.root(), "parts", type,
        dataspace::Simple({2, 3}, {dataspace::Simple::unlimited, 3}),
        property::LinkCreationList(), dcpl);
    THEN("the dataset reads both files") {
      DataVector buffer(6);
      dataset.read(buffer);
      REQUIRE(buffer == DataVector({1, 2, 3, 4, 5, 6}));
    }
    WHEN("extending the dataset") {
      dataset.extent(0, 1);
      dataset.write(DataVector{7, 8, 9}, dataspace::Hyperslab({2, 0}, {1, 3}));
      file.flush(file::Scope::Global);
      THEN("the new data is appended to the last file") {
        REQUIRE(read_raw(part2, 8, 6) == DataVector({4, 5, 6, 7, 8, 9}));
      }
    }
  }

  GIVEN("a chunked dataset creation property list with an external file") {
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({1, 3});
    THEN("the dataset cannot be created") {
      REQUIRE_THROWS_AS(
          [&]() {
            dcpl.external(raw, 16, 24);
            node::Dataset(file.root(), "chunked", type,
                          dataspace::Simple({2, 3}),
                          property::LinkCreationList(), dcpl);
          }(),
          std::runtime_error);
    }
  }
}

#if H5_VERSION_GE(1, 10, 0)
SCENARIO("external files relative to the HDF5 file") {
  auto type = datatype::create<uint32_t>();
  fs::path dir = fs::absolute("external_dataset_origin");
  fs::create_directories(dir);
  write_raw(dir / "relative.bin", 4, {21, 22, 23});
  fs::path cwd = fs::current_path();
  // the external file is not found from the working directory
  fs::current_path(dir.parent_path());

  property::DatasetAccessList dapl;
  dapl.efile_prefix("${ORIGIN}");

  GIVEN("a dataset created with the prefix of the HDF5 file directory") {
    {
      auto file = file::create(dir / "relative.h5",
                               file::AccessFlags::Truncate);
      property::DatasetCreationList dcpl;
      dcpl.external("relative.bin", 4, 12);
      node::Dataset dataset(file.root(), "data", type, dataspace::Simple({3}),
                            property::LinkCreationList(), dcpl, dapl);
      THEN("the dataset reads the relative external file") {
        DataVector buffer(3);
        dataset.read(buffer);
        REQUIRE(buffer == DataVector({21, 22, 23}));
        REQUIRE(dataset.access_list().efile_prefix() ==
                fs::path(dir.string() + "/"));
      }
    }
    AND_WHEN("the dataset is reopened with the prefix") {
      auto file = file::open(dir / "relative.h5");
      auto dataset = file.root().get_dataset("data", dapl);
      THEN("the relative external file is found") {
        DataVector buffer(3);
        dataset.read(buffer);
        REQUIRE(buffer == DataVector({21, 22, 23}));
      }
    }
    AND_WHEN("the dataset is reopened with an absolute path and the prefix") {
      auto file = file::open(dir / "relative.h5");
      auto dataset = node::get_dataset(file.root(), Path("/data"), dapl);
      THEN("the relative external file is found") {
        DataVector buffer(3);
        dataset.read(buffer);
        REQUIRE(buffer == DataVector({21, 22, 23}));
        REQUIRE(dataset.link().path() == Path("/data"));
      }
    }
  }
  fs::current_path(cwd);
}
#endif

#if H5_VERSION_GE(1, 10, 0)
SCENARIO("reopening a dataset with different access properties") {
  auto type = datatype::create<uint32_t>();
  auto file = file::create("external_dataset_reopen.h5",
                           file::AccessFlags::Truncate);
  property::DatasetAccessList dapl_a;
  dapl_a.efile_prefix("/tmp/prefix_a");
  property::DatasetAccessList dapl_b;
  dapl_b.efile_prefix("/tmp/prefix_b");
  GIVEN("a dataset which is still open with one prefix") {
    node::Dataset dataset(file.root(), "data", type, dataspace::Simple({3}),
                          property::LinkCreationList(),
                          property::DatasetCreationList(), dapl_a);
    THEN("reopening it with another prefix fails") {
      REQUIRE_THROWS_AS(file.root().get_dataset("data", dapl_b),
                        std::runtime_error);
    }
    THEN("reopening it with the same prefix works") {
      REQUIRE_NOTHROW(file.root().get_dataset("data", dapl_a));
    }
    AND_WHEN("the dataset is closed") {
      dataset = node::Dataset();
      THEN("it can be reopened with another prefix") {
        auto reopened = file.root().get_dataset("data", dapl_b);
        REQUIRE(reopened.access_list().efile_prefix() ==
                fs::path("/tmp/prefix_b"));
      }
    }
  }
}
#endif

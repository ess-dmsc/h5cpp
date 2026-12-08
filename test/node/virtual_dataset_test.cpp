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
// Author: Eugen Wintersberger <eugen.wintersberger@gmail.com>
// Created on: Nov 10, 2017
//
#include <algorithm>
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <memory>
#include <vector>

using namespace hdf5;

using PathVector = std::vector<fs::path>;
using DataVector = std::vector<int>;
using dataspace::Hyperslab;
using dataspace::View;
using hdf5::Path;


#if H5_VERSION_GE(1, 10, 0)

namespace { 

  static const size_t kModuleSize = 30;
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wglobal-constructors"
#pragma clang diagnostic ignored "-Wexit-time-destructors"
#endif
  const static PathVector vds_files = {"vds_source_1.h5", "vds_source_2.h5",
                                     "vds_source_3.h5"};

  const static dataspace::Simple module_space{{kModuleSize}};
  const static auto module_type = datatype::create<int>();
#ifdef __clang__
#pragma clang diagnostic pop
#endif

  static void create_module_file(const fs::path& filename, const DataVector& data) {
    const property::FileCreationList gfcpl;
    const property::FileAccessList gfapl;
    file::File f =
        file::create(filename, file::AccessFlags::Truncate, gfcpl, gfapl);
    node::Dataset dataset(f.root(), Path("module_data"), module_type,
                          module_space);
    dataset.write(data);
  }

  static DataVector create_data(size_t size, int initial_value) {
    DataVector data(size);
    std::fill(std::begin(data), std::end(data), initial_value);
    return data;
  }
}




SCENARIO("testing virtual datasets") {
  const property::FileCreationList gfcpl;
  const property::FileAccessList gfapl;
  auto data_module_1 = create_data(kModuleSize, 1);
  auto data_module_2 = create_data(kModuleSize, 2);
  auto data_module_3 = create_data(kModuleSize, 3);
  create_module_file("vds_source_1.h5", data_module_1);
  create_module_file("vds_source_2.h5", data_module_2);
  create_module_file("vds_source_3.h5", data_module_3);
  auto f = file::create("VirtualDatasetTest.h5", file::AccessFlags::Truncate,
                        gfcpl, gfapl);

  GIVEN("a virtual data map connecting the individual modules") {
    dataspace::Simple file_space{{3, kModuleSize}};
    property::VirtualDataMaps vds_map = {
        {View{file_space, Hyperslab{{0, 0}, {1, 30}}}, "vds_source_1.h5",
         Path("/module_data"), View{module_space}},
        {View{file_space, Hyperslab{{1, 0}, {1, 30}}}, "vds_source_2.h5",
         Path("/module_data"), View{module_space}},
        {View{file_space, Hyperslab{{2, 0}, {1, 30}}}, "vds_source_3.h5",
         Path("/module_data"), View{module_space}}};
    THEN("we can create a new virtual dataset") {
      node::VirtualDataset vds(f.root(), Path("all"), module_type, file_space,
                               vds_map);
      AND_THEN("the size of the total dataspace should be 90") {
        REQUIRE(vds.dataspace().size() == 90);
      }
      AND_THEN("we can read the data of the individual modules back") {
        DataVector read(kModuleSize);
        Hyperslab slab{{0, 0}, {1, kModuleSize}};
        REQUIRE_NOTHROW(vds.read(read, slab));
        REQUIRE_THAT(read, Catch::Matchers::Equals(data_module_1));
        slab.offset({1, 0});
        REQUIRE_NOTHROW(vds.read(read, slab));
        REQUIRE_THAT(read, Catch::Matchers::Equals(data_module_2));

        slab.offset({2, 0});
        REQUIRE_NOTHROW(vds.read(read, slab));
        REQUIRE_THAT(read, Catch::Matchers::Equals(data_module_3));
      }
    }
  }
  // Create the virtual data maps
  GIVEN("a virtual data map for interleaving data") {
    dataspace::Simple file_space{{3* kModuleSize}};
    Dimensions count{kModuleSize};
    Dimensions stride{3};
    Dimensions block{1};
    property::VirtualDataMaps vds_map = {
        {View{file_space, Hyperslab{{0}, block, count, stride}},
         "vds_source_1.h5", Path("/module_data"), View{module_space}},
        {View{file_space, Hyperslab{{1}, block, count, stride}},
         "vds_source_2.h5", Path("/module_data"), View{module_space}},
        {View{file_space, Hyperslab{{2}, block, count, stride}},
         "vds_source_3.h5", Path("/module_data"), View{module_space}}};
    THEN("we can create a virtual dataset") {
      node::VirtualDataset vds(f.root(), Path("interleave"), module_type, file_space,
                               vds_map);
      AND_THEN("the size of the virtual dataset must be the total size") {
        REQUIRE(vds.dataspace().size() == 90);
      }
      AND_THEN("we can read the interleaved data back") {
        DataVector data(3);
        for (size_t offset = 0; offset < kModuleSize * 3; offset += 3) {
          REQUIRE_NOTHROW(vds.read(data, Hyperslab{{offset}, {3}}));
          REQUIRE_THAT(data, Catch::Matchers::Equals(DataVector{1,2,3}));
        }
      }
    }
  }
}


SCENARIO("reusing a dataset creation property list for virtual datasets") {
  auto data_module_1 = create_data(kModuleSize, 1);
  auto data_module_2 = create_data(kModuleSize, 2);
  create_module_file("vds_source_1.h5", data_module_1);
  create_module_file("vds_source_2.h5", data_module_2);
  auto f = file::create("VirtualDatasetReuseTest.h5",
                        file::AccessFlags::Truncate);
  dataspace::Simple file_space{{kModuleSize}};
  property::DatasetCreationList dcpl;
  property::VirtualDataMaps map_1 = {{View{file_space}, "vds_source_1.h5",
                                      Path("/module_data"), View{module_space}}};
  property::VirtualDataMaps map_2 = {{View{file_space}, "vds_source_2.h5",
                                      Path("/module_data"), View{module_space}}};
  GIVEN("a virtual dataset created with the property list") {
    node::VirtualDataset vds_1(f.root(), Path("first"), module_type,
                               file_space, map_1, property::LinkCreationList(),
                               dcpl);
    THEN("the property list of the caller is not modified") {
      REQUIRE(dcpl.layout() == property::DatasetLayout::Contiguous);
    }
    AND_WHEN("a second virtual dataset is created with the same list") {
      node::VirtualDataset vds_2(f.root(), Path("second"), module_type,
                                 file_space, map_2,
                                 property::LinkCreationList(), dcpl);
      THEN("every dataset reads only its own source") {
        DataVector read(kModuleSize);
        vds_1.read(read);
        REQUIRE_THAT(read, Catch::Matchers::Equals(data_module_1));
        vds_2.read(read);
        REQUIRE_THAT(read, Catch::Matchers::Equals(data_module_2));
      }
    }
  }
}


namespace {

  //! regular hyperslab of a view, i.e. (start, stride, count, block)
  static std::vector<Dimensions> regular_hyperslab(const View &view) {
    hid_t space = static_cast<hid_t>(view);
    int rank = H5Sget_simple_extent_ndims(space);
    REQUIRE(rank > 0);
    REQUIRE(H5Sis_regular_hyperslab(space) > 0);
    std::vector<Dimensions> slab(4, Dimensions(static_cast<size_t>(rank)));
    REQUIRE(H5Sget_regular_hyperslab(space, slab[0].data(), slab[1].data(),
                                     slab[2].data(), slab[3].data()) >= 0);
    return slab;
  }
}

SCENARIO("reading the mappings of virtual datasets") {
  create_module_file("vds_source_1.h5", create_data(kModuleSize, 1));
  create_module_file("vds_source_2.h5", create_data(kModuleSize, 2));
  create_module_file("vds_source_3.h5", create_data(kModuleSize, 3));
  dataspace::Simple file_space{{3 * kModuleSize}};
  Dimensions count{kModuleSize};
  Dimensions stride{3};
  Dimensions block{1};
  {
    auto f = file::create("VirtualDatasetMapsTest.h5",
                          file::AccessFlags::Truncate);
    property::VirtualDataMaps vds_map;
    for (size_t index = 0; index < 3; ++index)
      vds_map.push_back(property::VirtualDataMap(
          View{file_space, Hyperslab{{index}, block, count, stride}},
          vds_files[index], Path("/module_data"), View{module_space}));
    node::VirtualDataset vds(f.root(), Path("interleave"), module_type,
                             file_space, vds_map);
  }

  GIVEN("a virtual dataset of a reopened file") {
    auto f = file::open("VirtualDatasetMapsTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["interleave"];
    auto dcpl = vds.creation_list();
    THEN("we can read its mappings back") {
      REQUIRE(dcpl.layout() == property::DatasetLayout::Virtual);
      REQUIRE(dcpl.virtual_count() == 3);
      auto maps = dcpl.virtual_maps();
      REQUIRE(maps.size() == 3);
      for (size_t index = 0; index < 3; ++index) {
        const auto &map = maps[index];
        REQUIRE(map.source_file() == vds_files[index]);
        REQUIRE(map.source_dataset() == Path("/module_data"));
        REQUIRE(map.target_view().size() == kModuleSize);
        REQUIRE(map.source_view().size() == kModuleSize);
        auto slab = regular_hyperslab(map.target_view());
        REQUIRE(slab[0] == Dimensions{index});
        REQUIRE(slab[1] == stride);
        REQUIRE(slab[2] == count);
        REQUIRE(slab[3] == block);
      }
      AND_THEN("a single mapping is the same as in all mappings") {
        auto map = dcpl.virtual_map(2);
        REQUIRE(map.source_file() == vds_files[2]);
        REQUIRE(regular_hyperslab(map.target_view())[0] == Dimensions{2});
      }
      AND_THEN("an index out of range fails") {
        REQUIRE_THROWS_AS(dcpl.virtual_map(3), std::runtime_error);
      }
    }
    THEN("we can create a copy of the virtual dataset with its mappings") {
      auto f2 = file::create("VirtualDatasetMapsCopyTest.h5",
                             file::AccessFlags::Truncate);
      node::VirtualDataset copy(f2.root(), Path("copy"), module_type,
                                file_space, dcpl.virtual_maps());
      DataVector data(3);
      for (size_t offset = 0; offset < kModuleSize * 3; offset += 3) {
        REQUIRE_NOTHROW(copy.read(data, Hyperslab{{offset}, {3}}));
        REQUIRE_THAT(data, Catch::Matchers::Equals(DataVector{1, 2, 3}));
      }
    }
  }

  GIVEN("a dataset which is not virtual") {
    auto f = file::open("vds_source_1.h5", file::AccessFlags::ReadOnly);
    node::Dataset dataset = f.root()["module_data"];
    auto dcpl = dataset.creation_list();
    THEN("it has no mappings") {
      REQUIRE(dcpl.virtual_count() == 0);
      REQUIRE(dcpl.virtual_maps().empty());
      REQUIRE_THROWS_AS(dcpl.virtual_map(0), std::runtime_error);
    }
  }

  GIVEN("a virtual dataset with an unlimited printf-style mapping") {
    dataspace::Simple space{{0, kModuleSize},
                            {dataspace::Simple::unlimited, kModuleSize}};
    property::DatasetCreationList dcpl;
    property::VirtualDataMap(
        View{space, Hyperslab{{0, 0}, {1, kModuleSize},
                              {H5S_UNLIMITED, 1}, {1, 1}}},
        "vds_source_%b.h5", Path("/module_data"),
        View{module_space})(dcpl);
    THEN("we can read the mapping back") {
      REQUIRE(dcpl.virtual_count() == 1);
      auto map = dcpl.virtual_map(0);
      REQUIRE(map.source_file() == fs::path("vds_source_%b.h5"));
      REQUIRE(map.source_dataset() == Path("/module_data"));
      auto slab = regular_hyperslab(map.target_view());
      REQUIRE(slab[2] == Dimensions{H5S_UNLIMITED, 1});
      REQUIRE(slab[3] == Dimensions{1, kModuleSize});
    }
  }
}


namespace {

const size_t kSize = 30;

void create_source(const fs::path &filename, const dataspace::Simple &space,
                   int value) {
  auto f = file::create(filename, file::AccessFlags::Truncate);
  node::Dataset dataset(f.root(), Path("module_data"),
                        datatype::create<int>(), space);
  DataVector data(static_cast<size_t>(space.size()), value);
  dataset.write(data);
}

Dimensions extent(const View &view) {
  hid_t space = static_cast<hid_t>(view);
  int rank = H5Sget_simple_extent_ndims(space);
  REQUIRE(rank >= 0);
  Dimensions dims(static_cast<size_t>(rank));
  REQUIRE(H5Sget_simple_extent_dims(space, dims.data(), nullptr) >= 0);
  return dims;
}

} // namespace

//
// Finding 1: a printf-style mapping (unlimited virtual selection) whose
// source is mapped as a whole loses its source extent in the file.  The
// fallback in virtual_map() uses H5Sget_select_npoints of the unlimited
// virtual selection, which is not positive, so the source view stays scalar
// and the map can no longer be applied.
//
SCENARIO("reading an unlimited printf-style mapping back from a file") {
  dataspace::Simple module_space{{kSize}};
  for (int index = 0; index < 3; ++index)
    create_source("vds_printf_source_" + std::to_string(index) + ".h5",
                  module_space, index + 1);
  dataspace::Simple vds_space{{0, kSize},
                              {dataspace::Simple::unlimited, kSize}};
  {
    auto f = file::create("VirtualDatasetPrintfMapsTest.h5",
                          file::AccessFlags::Truncate);
    property::VirtualDataMaps maps{property::VirtualDataMap(
        View{vds_space,
             Hyperslab{{0, 0}, {1, kSize}, {H5S_UNLIMITED, 1}, {1, 1}}},
        "vds_printf_source_%b.h5", Path("/module_data"),
        View{module_space})};
    node::VirtualDataset vds(f.root(), Path("printf"),
                             datatype::create<int>(), vds_space, maps);
  }

  GIVEN("the mapping of the reopened virtual dataset") {
    auto f = file::open("VirtualDatasetPrintfMapsTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["printf"];
    auto dcpl = vds.creation_list();
    REQUIRE(dcpl.virtual_count() == 1);
    auto map = dcpl.virtual_map(0);

    THEN("the source view has the number of elements of one block") {
      REQUIRE(map.source_view().size() == kSize);
    }

    THEN("the mapping can be applied to a new virtual dataset") {
      auto f2 = file::create("VirtualDatasetPrintfMapsCopyTest.h5",
                             file::AccessFlags::Truncate);
      std::unique_ptr<node::VirtualDataset> copy;
      REQUIRE_NOTHROW(copy.reset(new node::VirtualDataset(
          f2.root(), Path("copy"), datatype::create<int>(), vds_space,
          dcpl.virtual_maps())));
      AND_THEN("it reads the data of all source files") {
        DataVector data(kSize);
        for (size_t row = 0; row < 3; ++row) {
          REQUIRE_NOTHROW(
              copy->read(data, Hyperslab{{row, 0}, {1, kSize}}));
          REQUIRE_THAT(data,
                       Catch::Matchers::Equals(DataVector(
                           kSize, static_cast<int>(row) + 1)));
        }
      }
    }
  }
}

//
// Finding 2: the fallback for sources mapped as a whole rewrites the source
// dataspace to a one dimensional Simple dataspace, even for an in-memory
// property list which still knows the real source extent, e.g. a scalar
// source mapped to one element, and also for multi-dimensional sources.
//
SCENARIO("source views of mappings which select a whole source") {
  GIVEN("an in-memory mapping of a scalar source") {
    dataspace::Simple vds_space{{3}};
    property::DatasetCreationList dcpl;
    property::VirtualDataMap(View{vds_space, Hyperslab{{1}, {1}}},
                             "scalar_source.h5", Path("/value"),
                             View{dataspace::Scalar()})(dcpl);
    THEN("the source view keeps the scalar dataspace") {
      auto map = dcpl.virtual_map(0);
      hid_t space = static_cast<hid_t>(map.source_view());
      REQUIRE(H5Sget_simple_extent_type(space) == H5S_SCALAR);
      REQUIRE(map.source_view().size() == 1);
    }
  }

  GIVEN("a two dimensional source mapped as a whole into a reopened file") {
    dataspace::Simple source_space{{2, kSize / 2}};
    create_source("vds_2d_source.h5", source_space, 7);
    dataspace::Simple vds_space{{2, kSize}};
    {
      auto f = file::create("VirtualDataset2DMapsTest.h5",
                            file::AccessFlags::Truncate);
      property::VirtualDataMaps maps{property::VirtualDataMap(
          View{vds_space, Hyperslab{{0, 0}, {2, kSize / 2}}},
          "vds_2d_source.h5", Path("/module_data"), View{source_space})};
      node::VirtualDataset vds(f.root(), Path("vds"),
                               datatype::create<int>(), vds_space, maps);
    }
    auto f = file::open("VirtualDataset2DMapsTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["vds"];
    auto dcpl = vds.creation_list();
    auto map = dcpl.virtual_map(0);

    THEN("the source view has the number of mapped elements") {
      REQUIRE(map.source_view().size() == kSize);
    }
    THEN("the source view does not get a rank which differs from the source") {
      // the extent is either the stored one ({2, 15}) or unknown; a
      // synthesized one dimensional extent ({30}) contradicts the source
      REQUIRE(extent(map.source_view()) != Dimensions{kSize});
    }
    THEN("a copy of the mapping reads the source data") {
      auto f2 = file::create("VirtualDataset2DMapsCopyTest.h5",
                             file::AccessFlags::Truncate);
      node::VirtualDataset copy(f2.root(), Path("copy"),
                                datatype::create<int>(), vds_space,
                                dcpl.virtual_maps());
      DataVector data(kSize / 2);
      for (size_t row = 0; row < 2; ++row) {
        REQUIRE_NOTHROW(copy.read(data, Hyperslab{{row, 0}, {1, kSize / 2}}));
        REQUIRE_THAT(data, Catch::Matchers::Equals(DataVector(kSize / 2, 7)));
      }
    }
  }
}

SCENARIO("looking up the source extents of a virtual dataset") {
  dataspace::Simple source_space{{2, kSize / 2}};
  dataspace::Simple vds_space{{2, kSize}};
  auto whole_source = [&](const fs::path &file) {
    return property::VirtualDataMaps{property::VirtualDataMap(
        View{vds_space, Hyperslab{{0, 0}, {2, kSize / 2}}}, file,
        Path("/module_data"), View{source_space})};
  };

  GIVEN("a source dataset in the file of the virtual dataset") {
    {
      auto f = file::create("VirtualDatasetSameFileTest.h5",
                            file::AccessFlags::Truncate);
      node::Dataset source(f.root(), Path("module_data"),
                           datatype::create<int>(), source_space);
      source.write(DataVector(kSize, 5));
      node::VirtualDataset vds(f.root(), Path("vds"),
                               datatype::create<int>(), vds_space,
                               whole_source("."));
    }
    auto f = file::open("VirtualDatasetSameFileTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["vds"];
    THEN("the mapping gets the extent of the source dataset") {
      auto map = vds.creation_list().virtual_map(0);
      REQUIRE(extent(map.source_view()) == Dimensions{2, kSize / 2});
      REQUIRE(map.source_view().size() == kSize);
    }
    THEN("the dataset provides the same mappings") {
      auto maps = vds.virtual_maps();
      REQUIRE(maps.size() == 1);
      REQUIRE(extent(maps[0].source_view()) == Dimensions{2, kSize / 2});
      REQUIRE(maps[0].source_file() == fs::path("."));
      REQUIRE(maps[0].source_dataset() == Path("/module_data"));
    }
  }

  GIVEN("a source file next to the virtual dataset file in a directory") {
    fs::path directory("vds_source_lookup_dir");
    fs::create_directories(directory);
    create_source(directory / "vds_lookup_source.h5", source_space, 4);
    {
      auto f = file::create(directory / "VirtualDatasetLookupTest.h5",
                            file::AccessFlags::Truncate);
      node::VirtualDataset vds(f.root(), Path("vds"),
                               datatype::create<int>(), vds_space,
                               whole_source("vds_lookup_source.h5"));
    }
    auto f = file::open(directory / "VirtualDatasetLookupTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["vds"];
    THEN("the source is found in the directory of the virtual dataset") {
      auto map = vds.creation_list().virtual_map(0);
      REQUIRE(extent(map.source_view()) == Dimensions{2, kSize / 2});
    }
  }

  GIVEN("a virtual dataset with a missing source file") {
    {
      auto f = file::create("VirtualDatasetMissingSourceTest.h5",
                            file::AccessFlags::Truncate);
      node::VirtualDataset vds(f.root(), Path("vds"),
                               datatype::create<int>(), vds_space,
                               whole_source("vds_missing_source.h5"));
    }
    auto f = file::open("VirtualDatasetMissingSourceTest.h5",
                        file::AccessFlags::ReadOnly);
    node::Dataset vds = f.root()["vds"];
    THEN("the mapping gets a one dimensional source view") {
      property::VirtualDataMaps maps;
      REQUIRE_NOTHROW(maps = vds.virtual_maps());
      REQUIRE(maps.size() == 1);
      REQUIRE(extent(maps[0].source_view()) == Dimensions{kSize});
    }
  }

  GIVEN("a dataset which is not virtual") {
    auto f = file::create("VirtualDatasetNoMapsTest.h5",
                          file::AccessFlags::Truncate);
    node::Dataset dataset(f.root(), Path("data"), datatype::create<int>(),
                          source_space);
    THEN("it has no mappings") {
      REQUIRE(dataset.virtual_maps().empty());
    }
  }
}

SCENARIO("source views of in-memory mappings") {
  GIVEN("an unlimited printf-style mapping of whole sources") {
    dataspace::Simple module_space{{kSize}};
    dataspace::Simple vds_space{{0, kSize},
                                {dataspace::Simple::unlimited, kSize}};
    property::DatasetCreationList dcpl;
    property::VirtualDataMap(
        View{vds_space,
             Hyperslab{{0, 0}, {1, kSize}, {H5S_UNLIMITED, 1}, {1, 1}}},
        "source_%b.h5", Path("/module_data"), View{module_space})(dcpl);
    THEN("the source view keeps the source extent") {
      REQUIRE(dcpl.virtual_map(0).source_view().size() == kSize);
    }
  }

  GIVEN("a mapping with a known source dataspace") {
    dataspace::Simple vds_space{{2, kSize}};
    property::DatasetCreationList dcpl;
    property::VirtualDataMap(View{vds_space, Hyperslab{{0, 0}, {1, kSize}}},
                             "source.h5", Path("/data"),
                             View{dataspace::Simple{{kSize}}})(dcpl);
    THEN("a source space can't be set for a mapping which doesn't exist") {
      REQUIRE_THROWS_AS(
          dcpl.virtual_source_space(1, dataspace::Simple{{kSize}}),
          std::runtime_error);
    }
  }
}

#endif

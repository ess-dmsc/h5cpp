//
// (c) Copyright 2017 DESY,ESS
//               2021 Eugen Wintersberger <eugen.wintersberger@gmail.com>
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
// Created on: Nov 12, 2018
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <algorithm>
#include <fstream>
#include <numeric>
#include <sstream>

using namespace hdf5;

namespace { 
const long long unsigned int xdim = 867;
const long long unsigned int ydim = 700;
const long long unsigned int sxdim = 17;
const long long unsigned int nframe = 33;

using UShorts = std::vector<unsigned short int>;

/**
 * @brief create a Simple dataspace with unlimited dimension
 * 
 * @param current the current dimensions for the dataspace
 * @return hdf5::dataspace::Simple new instance
 */
static hdf5::dataspace::Simple unlimited_space(const hdf5::Dimensions& current) {
  using hdf5::dataspace::Simple;
  hdf5::Dimensions limits(current.size());
  std::fill(std::begin(limits), std::end(limits), Simple::unlimited);

  return Simple(current, limits);
}

}


SCENARIO("testing dataset access via chunks") {
#if H5_VERSION_GE(1, 10, 0)
  property::FileCreationList fcpl;
  property::FileAccessList fapl;
  fapl.library_version_bounds(property::LibVersion::Latest,
                              property::LibVersion::Latest);
  auto f = file::create("dataset_direct_chunk.h5", file::AccessFlags::Truncate,
                        fcpl, fapl);
#else
  auto f = file::create("dataset_direct_chunk.h5", file::AccessFlags::Truncate);
#endif
  auto root = f.root();
  auto space = unlimited_space({0, xdim, ydim});
  auto sspace = unlimited_space({0, sxdim});
  auto smemspace = unlimited_space({sxdim});
  auto memspace = unlimited_space({xdim, ydim});

  property::LinkCreationList lcpl;
  property::DatasetAccessList dapl;
  property::DatasetTransferList dtpl;
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({1, xdim, ydim});

  UShorts frame(xdim * ydim);
  std::generate(frame.begin(), frame.end(), std::rand);

  dataspace::Hyperslab framespace{{0, 0, 0}, {1, xdim, ydim}};
  dataspace::Hyperslab sframespace{{0, 0}, {1, sxdim}};

  UShorts sframe(sxdim);
  for (size_t i = 0; i != sxdim; i++)
    sframe[i] = static_cast<unsigned short>(i / 2);

  UShorts tframe(sxdim);
  for (size_t i = 0; i != sxdim; i++)
    tframe[i] = static_cast<unsigned short>(i / 4);

  GIVEN("an integer dataset") {
    node::Dataset dataset(root, "data1", datatype::create<unsigned short int>(),
                          space, lcpl, dcpl, dapl);
    WHEN("writting the data with with_chunk") {
      for (long long unsigned int i = 0; i != nframe; i++) {
        dataset.extent(0, 1);
        dataset.write_chunk(frame, {i, 0, 0});
      }
      THEN("we can read the data back with selections") {
        UShorts read_value(xdim * ydim);
        for (long long unsigned int i = 0; i != nframe; i++) {
          framespace.offset({i, 0, 0});
          dataset.read(read_value, framespace);
          REQUIRE(frame == read_value);
        }
	AND_THEN("we can read chunk the data back") {
	  UShorts read_chunk_value(xdim * ydim);
	  for (long long unsigned int i = 0; i != nframe; i++) {
	    dataset.read_chunk(read_chunk_value, {i, 0, 0});
	    REQUIRE(frame == read_chunk_value);
	  }
	  AND_THEN("we can read chunk the data back with given buffer byte_size") {
	    UShorts read_chunk_svalue(xdim * ydim);
	    for (long long unsigned int i = 0; i != nframe; i++) {
	      dataset.read_chunk(read_chunk_svalue, xdim * ydim * sizeof(UShorts), {i, 0, 0});
	      REQUIRE(frame == read_chunk_svalue);
	    }
	  }
	}
      }
    }
  }

  GIVEN("a chunk written with a filter mask") {
    // the filter mask of a chunk is only stored with a filter pipeline,
    // i.e. the mask 1 marks the deflate filter as skipped
    property::DatasetCreationList mask_dcpl(dcpl);
    filter::Deflate(2)(mask_dcpl);
    {
      auto mask_file = file::create("dataset_chunk_mask.h5",
                                    file::AccessFlags::Truncate);
      node::Dataset dataset(mask_file.root(), "data",
                            datatype::create<unsigned short int>(), space,
                            lcpl, mask_dcpl, dapl);
      dataset.extent(0, 1);
      dataset.write_chunk(frame, {0, 0, 0}, 1u);
    }
    // HDF5 returns the stored filter mask after reopening the file
    auto mask_file = file::open("dataset_chunk_mask.h5");
    auto dataset = mask_file.root().get_dataset("data");
    THEN("reading the chunk returns the filter mask") {
      UShorts read_value(xdim * ydim);
      REQUIRE(dataset.read_chunk(read_value, {0, 0, 0}) == 1u);
      REQUIRE(frame == read_value);
      AND_THEN("also with a given buffer byte size") {
        UShorts read_svalue(xdim * ydim);
        REQUIRE(dataset.read_chunk(read_svalue, xdim * ydim * sizeof(UShorts),
                                   {0, 0, 0}) == 1u);
        REQUIRE(frame == read_svalue);
      }
    }
  }

#if H5_VERSION_GE(1, 10, 2)
  GIVEN("a new dataset") { 

  }
/*

TEST_F(DatasetDirectChunkTest, read_chunk) {
  auto dtype = datatype::create<unsigned short int>();
  node::Dataset data2 =
      node::Dataset(root, "data2", datatype::create<unsigned short int>(),
                    space, lcpl, dcpl, dapl);

  for (long long unsigned int i = 0; i != nframe; i++) {
    data2.extent(0, 1);
    framespace.offset({i, 0, 0});
    dataspace::Dataspace file_space = data2.dataspace();
    file_space.selection(dataspace::SelectionOperation::Set, framespace);
    data2.write(frame, dtype, memspace, file_space, dtpl);
  }

  std::vector<unsigned short int> read_value(xdim * ydim);
  std::uint32_t filter_mask = 0;

  for (long long unsigned int i = 0; i != nframe; i++) {
    filter_mask = data2.read_chunk(read_value, {i, 0, 0});
    EXPECT_EQ(frame, read_value);
    EXPECT_EQ(filter_mask, property::kDefault);
  }
}

TEST_F(DatasetDirectChunkTest, read_chunk_deflate) {
  auto dtype = datatype::create<unsigned short int>();
  property::DatasetCreationList dcpl;
  filter::Deflate filter(2u);
  filter(dcpl);
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({1, sxdim});
  node::Dataset data3 =
      node::Dataset(root, "data3", datatype::create<unsigned short int>(),
                    sspace, lcpl, dcpl, dapl);

  for (long long unsigned int i = 0; i != nframe; i++) {
    data3.extent(0, 1);
    sframespace.offset({i, 0});
    dataspace::Dataspace file_space = data3.dataspace();
    file_space.selection(dataspace::SelectionOperation::Set, sframespace);
    if (i % 2)
      data3.write(sframe, dtype, smemspace, file_space, dtpl);
    else
      data3.write(tframe, dtype, smemspace, file_space, dtpl);
  }

  long long unsigned int tcxdim = data3.chunk_storage_size({0, 0});
  long long unsigned int scxdim = data3.chunk_storage_size({1, 0});
  std::vector<unsigned short int> sread_value(scxdim / 2);
  std::vector<unsigned short int> tread_value(tcxdim / 2);
  std::vector<unsigned short int> scpvalue = {
      24184, 49677, 4609,  12288, 49156, 6832, 65478, 44127,
      151,   40580, 42322, 55254, 14696, 2563, 16640};

  std::vector<unsigned short int> tcpvalue = {24184, 24675, 128,   1606,
                                              25608, 32866, 26176, 2054,
                                              24932, 0,     20993, 7424};
  std::uint32_t filter_mask = 0;

  for (long long unsigned int i = 0; i != nframe; i++) {
    if (i % 2) {
      filter_mask = data3.read_chunk(sread_value, {i, 0});
      EXPECT_EQ(scpvalue, sread_value);
    } else {
      filter_mask = data3.read_chunk(tread_value, {i, 0});
      EXPECT_EQ(tcpvalue, tread_value);
    }

    EXPECT_EQ(filter_mask, property::kDefault);
  }
}
*/
#endif
}

/*
TEST_F(DatasetDirectChunkTest, write_chunk_deflate) {
  auto dtype = datatype::create<unsigned short int>();
  property::DatasetCreationList dcpl;
  filter::Deflate filter(2u);
  filter(dcpl);
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({1, sxdim});
  node::Dataset data4 =
      node::Dataset(root, "data4", datatype::create<unsigned short int>(),
                    sspace, lcpl, dcpl, dapl);

  std::vector<unsigned short int> scpframe = {
      24184, 49677, 4609,  12288, 49156, 6832, 65478, 44127,
      151,   40580, 42322, 55254, 14696, 2563, 16640};

  std::vector<unsigned short int> tcpframe = {24184, 24675, 128,   1606,
                                              25608, 32866, 26176, 2054,
                                              24932, 0,     20993, 7424};

  for (long long unsigned int i = 0; i != nframe; i++) {
    data4.extent(0, 1);
    if (i % 2)
      data4.write_chunk(scpframe, {i, 0});
    else
      data4.write_chunk(tcpframe, {i, 0});
  }
  std::vector<unsigned short int> read_value(sxdim);

  for (long long unsigned int i = 0; i != nframe; i++) {
    sframespace.offset({i, 0});
    data4.read(read_value, sframespace);
    if (i % 2)
      EXPECT_EQ(sframe, read_value);
    else
      EXPECT_EQ(tframe, read_value);
  }

  auto filters = data4.filters();
  std::vector<unsigned int> cdvalues({2u});
  EXPECT_EQ(filters.size(), 1lu);
  EXPECT_EQ(filters[0].cd_values(), cdvalues);
  EXPECT_EQ(filters[0].id(), static_cast<int>(H5Z_FILTER_DEFLATE));
  EXPECT_EQ(filters[0].name(), "deflate");
}
*/

#if H5_VERSION_GE(1, 10, 2)
SCENARIO("reading chunks into buffers which are too small") {
  using Ints = std::vector<int>;
  const hsize_t chunk = 8;
  auto f = file::create("dataset_chunk_buffer.h5",
                        file::AccessFlags::Truncate);
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({chunk});
  node::Dataset dataset(f.root(), "data", datatype::create<int>(),
                        dataspace::Simple{{2 * chunk}},
                        property::LinkCreationList(), dcpl);
  Ints data(2 * chunk);
  std::iota(data.begin(), data.end(), 0);
  dataset.write(data);

  THEN("a buffer of the chunk size is read") {
    Ints read(chunk);
    REQUIRE_NOTHROW(dataset.read_chunk(read, {chunk}));
    REQUIRE(read == Ints(data.begin() + chunk, data.end()));
  }
  THEN("a larger buffer is read") {
    Ints read(chunk + 3, -1);
    REQUIRE_NOTHROW(dataset.read_chunk(read, {0}));
    REQUIRE(Ints(read.begin(), read.begin() + chunk) ==
            Ints(data.begin(), data.begin() + chunk));
    REQUIRE(read[chunk] == -1);
  }
  THEN("a smaller buffer is not overwritten") {
    Ints read(chunk - 1, -1);
    REQUIRE_THROWS_AS(dataset.read_chunk(read, {0}), std::runtime_error);
    REQUIRE(read == Ints(chunk - 1, -1));
    auto mem_type = datatype::create<int>();
    std::vector<hsize_t> offset{0};
    REQUIRE_THROWS_AS(dataset.read_chunk(read, mem_type, offset),
                      std::runtime_error);
  }
}
#endif

#if H5_VERSION_GE(1, 10, 5)
SCENARIO("reading storage and chunk information of datasets") {
  using Ints = std::vector<int>;
  const hsize_t chunk = 16;
  auto f = file::create("dataset_chunk_info.h5", file::AccessFlags::Truncate);
  auto root = f.root();
  dataspace::Simple space{{4 * chunk}};

  GIVEN("a chunked dataset with some written chunks") {
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({chunk});
    node::Dataset dataset(root, "chunked", datatype::create<int>(), space,
                          property::LinkCreationList(), dcpl);
    REQUIRE(dataset.space_status() == node::SpaceStatus::NotAllocated);
    REQUIRE(dataset.chunk_count() == 0);
    REQUIRE(dataset.chunks().empty());

    // the first and the third chunk
    Ints data(chunk);
    for (hsize_t start : {hsize_t(0), 2 * chunk}) {
      std::iota(data.begin(), data.end(), static_cast<int>(start));
      dataset.write(data, dataspace::Hyperslab{{start}, {chunk}});
    }
    THEN("the chunks are listed") {
      REQUIRE(dataset.space_status() == node::SpaceStatus::PartAllocated);
      REQUIRE(dataset.storage_size() == 2 * chunk * sizeof(int));
      REQUIRE(dataset.offset() == HADDR_UNDEF);
      REQUIRE(dataset.chunk_count() == 2);
      auto chunks = dataset.chunks();
      REQUIRE(chunks.size() == 2);
      REQUIRE(chunks[0].offset == Dimensions{0});
      REQUIRE(chunks[1].offset == Dimensions{2 * chunk});
      for (size_t index = 0; index < chunks.size(); ++index) {
        const auto &info = chunks[index];
        REQUIRE(info.allocated());
        REQUIRE(info.size == chunk * sizeof(int));
        REQUIRE(info.filter_mask == 0);
        // the same chunk by its index and by its offset
        auto by_index = dataset.chunk_info(index);
        auto by_offset = dataset.chunk_info(info.offset);
        REQUIRE(by_index.offset == info.offset);
        REQUIRE(by_index.address == info.address);
        REQUIRE(by_offset.address == info.address);
        REQUIRE(by_offset.size == info.size);
        // the chunk can be read with direct chunk IO
        Ints read(chunk);
        std::vector<hsize_t> offset(info.offset.begin(), info.offset.end());
        dataset.read_chunk(read, offset);
        Ints expected(chunk);
        std::iota(expected.begin(), expected.end(),
                  static_cast<int>(info.offset[0]));
        REQUIRE(read == expected);
      }
      AND_THEN("a chunk which is not written is not allocated") {
        auto info = dataset.chunk_info(Dimensions{chunk});
        REQUIRE_FALSE(info.allocated());
        REQUIRE(info.size == 0);
      }
      AND_THEN("wrong indices and offsets fail") {
        REQUIRE_THROWS_AS(dataset.chunk_info(size_t(2)), std::runtime_error);
        REQUIRE_THROWS_AS(dataset.chunk_info(Dimensions{0, 0}),
                          std::runtime_error);
      }
    }
  }

  GIVEN("a compressed chunked dataset") {
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({chunk});
    filter::Deflate(9)(dcpl);
    node::Dataset dataset(root, "compressed", datatype::create<int>(), space,
                          property::LinkCreationList(), dcpl);
    dataset.write(Ints(4 * chunk, 7));
    THEN("the storage size is smaller than the data size") {
      // hdf5 1.10 reports compressed chunked datasets as partly allocated
      // even when all chunks are written
      REQUIRE(dataset.space_status() != node::SpaceStatus::NotAllocated);
      REQUIRE(dataset.chunk_count() == 4);
      REQUIRE(dataset.storage_size() < 4 * chunk * sizeof(int));
      hsize_t total = 0;
      for (const auto &info : dataset.chunks())
        total += info.size;
      REQUIRE(total == dataset.storage_size());
    }
  }

  GIVEN("a contiguous dataset") {
    node::Dataset dataset(root, "contiguous", datatype::create<int>(), space);
    REQUIRE(dataset.space_status() == node::SpaceStatus::NotAllocated);
    REQUIRE(dataset.storage_size() == 0);
    REQUIRE(dataset.chunk_count() == 0);
    REQUIRE(dataset.chunks().empty());
    Ints data(4 * chunk);
    std::iota(data.begin(), data.end(), 0);
    dataset.write(data);
    THEN("its raw data are stored at its offset") {
      REQUIRE(dataset.space_status() == node::SpaceStatus::Allocated);
      REQUIRE(dataset.storage_size() == 4 * chunk * sizeof(int));
      haddr_t offset = dataset.offset();
      REQUIRE(offset != HADDR_UNDEF);
      // the file is read by another stream only after HDF5 closed it,
      // e.g. on Windows an open HDF5 file can't be read by other streams
      dataset.close();
      root.close();
      f.close();
      std::ifstream stream("dataset_chunk_info.h5", std::ios::binary);
      REQUIRE(stream.is_open());
      stream.seekg(static_cast<std::streamoff>(offset));
      Ints raw(data.size());
      stream.read(reinterpret_cast<char *>(raw.data()),
                  static_cast<std::streamsize>(raw.size() * sizeof(int)));
      REQUIRE(stream.good());
      REQUIRE(raw == data);
    }
  }

  GIVEN("a space status") {
    std::stringstream stream;
    stream << node::SpaceStatus::PartAllocated;
    REQUIRE(stream.str() == "PART_ALLOCATED");
  }
}
#endif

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
// Created on: Dec 10, 2026
//
// h5cpp version of the HDF Group example h5_cmprss.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_cmprss.c
//
// This example illustrates how to create a compressed dataset.  It is used
// in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "cmprss.h5";
static const size_t DIM0 = 100;
static const size_t DIM1 = 20;

int main() {
  std::vector<int> buf(DIM0 * DIM1);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < DIM1; j++)
      buf[i * DIM1 + j] = static_cast<int>(i + j);

  {
    // Create a file.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset "Compressed Data" in the group using absolute name.
    dataspace::Simple dataspace({DIM0, DIM1});

    property::DatasetCreationList plist;
    plist.layout(property::DatasetLayout::Chunked);
    plist.chunk({20, 20});

    // Set ZLIB / DEFLATE Compression using compression level 6.  To use
    // SZIP compression comment out this line.
    filter::Deflate(6)(plist);

    // Uncomment these lines to set SZIP Compression
    // filter::SZip(filter::SZip::OptionMask::NearestNeighbor, 16)(plist);

    datatype::Integer type = datatype::create<std::int32_t>();
    type.order(datatype::Order::BE);
    node::Dataset dataset(file.root(), "Compressed_Data", type, dataspace,
                          property::LinkCreationList(), plist);
    dataset.write(buf);
  }

  // Now reopen the file and dataset in the file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);
  node::Dataset dataset = file.root().get_dataset("Compressed_Data");

  // Retrieve filter information.
  filter::ExternalFilters filters = dataset.filters();
  std::cout << "Number of filters associated with dataset: "
            << filters.size() << std::endl;
  for (const filter::ExternalFilter &filter : filters) {
    std::cout << "Filter Type: ";
    switch (filter.id()) {
      case H5Z_FILTER_DEFLATE:
        std::cout << "H5Z_FILTER_DEFLATE" << std::endl;
        break;
      case H5Z_FILTER_SZIP:
        std::cout << "H5Z_FILTER_SZIP" << std::endl;
        break;
      default:
        std::cout << "Other filter type included." << std::endl;
    }
  }

  std::vector<int> rbuf(DIM0 * DIM1);
  dataset.read(rbuf);

  return 0;
}

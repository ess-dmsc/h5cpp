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
// h5cpp version of the HDF Group example h5ex_t_float.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_float.c
//
// This example shows how to read and write float datatypes to dataset.  The
// program first writes floats to dataset with a dataspace of DIM0xDIM1, then
// closes the file.  Next, it reopens the file, reads back the data, and
// outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_float.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;

int main() {
  // Initialize data.
  h5ex::Matrix<double> wdata(DIM0 * DIM1);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < DIM1; j++)
      wdata[i * DIM1 + j] = static_cast<double>(i) /
                            (static_cast<double>(j) + 0.5) +
                            static_cast<double>(j);
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // The file datatype: 64-bit little endian IEEE floating point numbers
    // (H5T_IEEE_F64LE).
    datatype::Float filetype = datatype::create<double>();
    filetype.order(datatype::Order::LE);

    // Create the dataset and write the data to it.
    node::Dataset dset(file.root(), DATASET, filetype,
                       dataspace::Simple({DIM0, DIM1}));
    dset.write(wdata);
  }

  // Now we begin the read section of this example.

  // Open file and dataset.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Get the dataspace and allocate memory for the read buffer.
  Dimensions dims = dataspace::Simple(dset.dataspace()).current_dimensions();
  h5ex::Matrix<double> rdata(dims[0] * dims[1]);

  // Read the data.
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << DATASET << ":" << std::endl;
  h5ex::print_fixed(rdata, dims[1]);

  return 0;
}

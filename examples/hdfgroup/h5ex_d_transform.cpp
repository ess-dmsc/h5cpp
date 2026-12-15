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
// h5cpp version of the HDF Group example h5ex_d_transform.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_transform.c
//
// This example shows how to read and write data to a dataset using a data
// transform expression.  The program first writes integers to a dataset
// using the transform expression TRANSFORM, then closes the file.  Next, it
// reopens the file, reads back the data without a transform, and outputs the
// data to the screen.  Finally it reads the data using the transform
// expression RTRANSFORM and outputs the results to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_transform.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;
static const char *const TRANSFORM = "x+1";
static const char *const RTRANSFORM = "x-1";

// h5cpp does not wrap data transforms yet.  As every h5cpp object can be
// converted to its HDF5 identifier, the C function is called for the
// dataset transfer property list.
static void set_data_transform(const property::DatasetTransferList &dxpl,
                               const std::string &expression) {
  if (H5Pset_data_transform(static_cast<hid_t>(dxpl), expression.c_str()) < 0)
    throw std::runtime_error("Failure to set the data transform");
}

int main() {
  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  // Output the data to the screen.
  std::cout << "Original Data:" << std::endl;
  h5ex::print(wdata, DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the dataset transfer property list and define the
    // transform expression.
    property::DatasetTransferList dxpl;
    set_data_transform(dxpl, TRANSFORM);

    // Create the dataset using the default properties.  Unfortunately we
    // must save as a native type or the transform operation will fail.
    node::Dataset dset(file.root(), DATASET, datatype::create<int>(),
                       dataspace::Simple({DIM0, DIM1}));

    // Write the data to the dataset using the dataset transfer property
    // list.
    dset.write(wdata, dxpl);
  }

  // Open the file and the dataset using the default properties.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << std::endl << "Data as written with transform \"" << TRANSFORM
            << "\":" << std::endl;
  h5ex::print(rdata, DIM1);

  // Create the dataset transfer property list and define the
  // transform expression.
  property::DatasetTransferList dxpl;
  set_data_transform(dxpl, RTRANSFORM);

  // Read the data using the dataset transfer property list.
  dset.read(rdata, dxpl);

  // Output the data to the screen.
  std::cout << std::endl << "Data as written with transform \"" << TRANSFORM
            << "\" and read with transform \"" << RTRANSFORM << "\":"
            << std::endl;
  h5ex::print(rdata, DIM1);

  return 0;
}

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
// Created on: Dec 14, 2026
//
// h5cpp version of the HDF Group example h5ex_t_cpxcmpdatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cpxcmpdatt.c
//
// This example shows how to read and write a complex compound datatype to
// an attribute.  The program first writes complex compound structures to an
// attribute with a dataspace of DIM0, then closes the file.  Next, it
// reopens the file, reads back selected fields in the structure, and
// outputs them to the screen.
//
// Unlike the other examples, this one uses the same datatypes in memory and
// in the file.  The compound type contains a variable-length sequence of a
// nested compound type, a variable-length string, an enumeration, an array,
// an object reference and a region reference.
//
#include "h5ex_cpxcmpd.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_cpxcmpdatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";

int main() {
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the vehicles with their datasets and groups.
    h5ex::Vehicles vehicles(file.root());

    // Create dataset with a null dataspace to serve as the parent for the
    // attribute.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the attribute and write the compound data to it.  The
    // datatype is given by the datatype trait of Vehicle.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, datatype::create<h5ex::Vehicle>(),
        dataspace::Simple({vehicles.wdata.size()}));
    attr.write(vehicles.wdata);
  }

  // Now we begin the read section of this example.  Here we assume the
  // attribute has the same name and rank, but can have any size.  We will
  // only read the "Name" field and the "Location" field of the sensors.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get dataspace and allocate memory for array of vlen structures.
  dataspace::Simple space = attr.dataspace();
  std::vector<h5ex::ReadVehicle> rdata(space.current_dimensions()[0]);

  // Read the data.  The memory datatype of the selected fields is given by
  // the datatype trait of ReadVehicle.
  attr.read(rdata);

  // Output the data to the screen.
  h5ex::print(ATTRIBUTE, rdata);

  // Reclaim the memory of the strings and sequences, which the HDF5 library
  // allocated.
  h5ex::reclaim(datatype::create<h5ex::ReadVehicle>(), space, rdata);

  return 0;
}

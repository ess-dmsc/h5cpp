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
// h5cpp version of the HDF Group example h5ex_t_regrefatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_regrefatt.c
//
// This example shows how to read and write region references to an
// attribute.  The program first creates a dataset containing characters and
// writes references to region of the dataset to a new attribute with a
// dataspace of DIM0, then closes the file.  Next, it reopens the file,
// dereferences the references, and outputs the referenced regions to the
// screen.
//
// h5cpp writes the references with the datatype H5T_STD_REF_DSETREG, as the
// C example does with the HDF5 1.10 API.  With the HDF5 1.12 API the C
// example writes them with H5T_STD_REF.
//
#include "h5ex_utils.hpp"
#include <cstring>

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_regrefatt.h5";
static const char *const DATASET = "DS1";
static const char *const DATASET2 = "DS2";
static const char *const ATTRIBUTE = "A1";
static const size_t DIM0 = 2;
static const size_t DS2DIM0 = 3;
static const size_t DS2DIM1 = 16;

int main() {
  // The characters of DS2: three null terminated strings of DS2DIM1 bytes.
  const char *const lines[DS2DIM0] = {"The quick brown", "fox jumps over ",
                                      "the 5 lazy dogs"};
  std::vector<char> wdata2(DS2DIM0 * DS2DIM1, '\0');
  for (size_t i = 0; i < DS2DIM0; i++)
    std::strncpy(&wdata2[i * DS2DIM1], lines[i], DS2DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
    node::Group root = file.root();

    // Create a dataset with character data.
    node::Dataset dset2(root, DATASET2, datatype::create<std::int8_t>(),
                        dataspace::Simple({DS2DIM0, DS2DIM1}));
    dset2.write(wdata2);

    // Create reference to a list of elements in dset2.
    // Create reference to a hyperslab in dset2: offset, block, count and
    // stride as h5cpp orders the parameters.
    std::vector<node::RegionReference> wdata{
        node::RegionReference(
            dset2, dataspace::Points({{0, 1}, {2, 11}, {1, 0}, {2, 4}})),
        node::RegionReference(
            dset2, dataspace::Hyperslab({0, 0}, {1, 3}, {2, 2}, {2, 11}))};

    // Create dataset with a null dataspace to serve as the parent for the
    // attribute.
    node::Dataset dset(root, DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the attribute and write the region references to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, datatype::create<node::RegionReference>(),
        dataspace::Simple({DIM0}));
    attr.write(wdata);
  }

  // Now we begin the read section of this example.  Here we assume the
  // attribute has the same name and rank, but can have any size.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get dataspace and allocate memory for read buffer.
  dataspace::Simple space = attr.dataspace();
  std::vector<node::RegionReference> rdata(space.current_dimensions()[0]);

  // Read the data.
  attr.read(rdata);

  // Output the data to the screen.
  for (size_t i = 0; i < rdata.size(); i++) {
    std::cout << ATTRIBUTE << "[" << i << "]:" << std::endl << "  ->";

    // Open the referenced object, retrieve its region as a dataspace
    // selection.
    node::Dataset dset2 = rdata[i].dereference(dset);
    dataspace::Dataspace region = rdata[i].selection(dset);

    // Allocate space for the read buffer.  We will only allocate enough
    // space for the selection.  The read buffer will be 1-dimensional.
    size_t npoints = region.selection.size();
    std::vector<char> rdata2(npoints);

    // Read the dataset region.
    dset2.read(rdata2, datatype::create<char>(), dataspace::Simple({npoints}),
               region);

    // Print the name and region data.
    std::cout << " " << rdata[i].path(dset) << ": "
              << std::string(rdata2.begin(), rdata2.end()) << std::endl;
  }

  return 0;
}

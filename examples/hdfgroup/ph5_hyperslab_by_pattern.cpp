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
// h5cpp version of the HDF Group example ph5_hyperslab_by_pattern.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_hyperslab_by_pattern.c
//
// This example writes data to the HDF5 file following some pattern: every
// process writes every second element in both dimensions, starting at a
// different offset.  Number of processes is assumed to be 4.
//
#include "h5ex_mpi_utils.hpp"
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDS_pat.h5";
static const char *const DATASETNAME = "IntArray";
static const size_t NX = 8;  // dataset dimensions
static const size_t NY = 4;

int main(int argc, char **argv) {
  // MPI variables
  MPI_Comm comm = MPI_COMM_WORLD;
  MPI_Info info = MPI_INFO_NULL;

  // Initialize MPI.
  h5ex::MPISession mpi(argc, argv);
  int mpi_size, mpi_rank;
  MPI_Comm_size(comm, &mpi_size);
  MPI_Comm_rank(comm, &mpi_rank);

  // Exit if number of processes is not 4.
  if (mpi_size != 4) {
    std::cout << "This example to set up to use only 4 processes "
              << std::endl;
    std::cout << "Quitting..." << std::endl;
    return 0;
  }

  {
    // Set up file access property list with parallel I/O access, and
    // create a new file collectively.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate,
                                   property::FileCreationList(),
                                   h5ex::parallel_fapl(comm, info));

    // Create the dataspace for the dataset and the dataset with default
    // properties.
    node::Dataset dset(file.root(), DATASETNAME, datatype::create<int>(),
                       dataspace::Simple({NX, NY}));

    // Each process writes 4x2 elements with the stride 2x2, starting at
    // (0,0), (1,0), (0,1) or (1,1).  The hyperslab arguments are: start,
    // count, stride.
    size_t rank = static_cast<size_t>(mpi_rank);
    dataspace::Simple memspace({NX});
    dataspace::Dataspace filespace =
        dset.dataspace() ||
        dataspace::Hyperslab({rank % 2, rank / 2}, {4, 2}, {2, 2});

    // Initialize data buffer.
    std::vector<int> data(NX, mpi_rank + 1);

    // Create property list for collective dataset write, and write the
    // data.
    property::DatasetTransferList dxpl;
    dxpl.mpi_transfer_mode(property::MPITransferMode::Collective);
    dset.write(data, datatype::create<int>(), memspace, filespace,
               dxpl);
  }

  if (mpi_rank == 0)
    std::cout << "PHDF5 example finished with no errors" << std::endl;

  return 0;
}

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
// h5cpp version of the HDF Group example ph5_file_create.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_file_create.c
//
// This example creates an HDF5 file in parallel.  Number of processes is
// arbitrary.
//
#include "h5ex_mpi_utils.hpp"
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDS_row.h5";

int main(int argc, char **argv) {
  // MPI variables
  MPI_Comm comm = MPI_COMM_WORLD;
  MPI_Info info = MPI_INFO_NULL;

  // Initialize MPI.
  h5ex::MPISession mpi(argc, argv);
  int mpi_size, mpi_rank;
  MPI_Comm_size(comm, &mpi_size);
  MPI_Comm_rank(comm, &mpi_rank);

  {
    // Set up file access property list with parallel I/O access, and
    // create a new file collectively.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate,
                                   property::FileCreationList(),
                                   h5ex::parallel_fapl(comm, info));

    // The file is closed at the end of its scope, before MPI is finalized.
  }

  if (mpi_rank == 0)
    std::cout << "PHDF5 example finished with no errors" << std::endl;

  return 0;
}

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
// h5cpp version of the HDF Group example ph5_comm_split.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_comm_split.c
//
// This example shows how a subset of the MPI ranks can do parallel HDF5 I/O:
// the communicator is split into two groups, the even ranks create a file,
// write a dataset and read it back with the communicator of their group,
// while the odd ranks do other work and never call HDF5.
//
#include "h5ex_mpi_utils.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace hdf5;

static const char *const EXAMPLE_FILE = "ph5_comm_split.h5";
static const char *const EXAMPLE_DSET_NAME = "DSET";
static const size_t EXAMPLE_DSET_ROW_LEN = 8;

// The name of the file in the directory HDF5_PARAPREFIX, if it is set.
static std::string file_name(const char *name) {
  const char *par_prefix = std::getenv("HDF5_PARAPREFIX");
  return par_prefix ? std::string(par_prefix) + "/" + name : name;
}

// Every rank of the group writes one row with its rank in MPI_COMM_WORLD.
static void write_dataset(const file::File &file, int world_rank,
                          int group_rank, int group_size) {
  node::Dataset dset(file.root(), EXAMPLE_DSET_NAME, datatype::create<int>(),
                     dataspace::Simple({static_cast<size_t>(group_size),
                                        EXAMPLE_DSET_ROW_LEN}));
  std::vector<int> data(EXAMPLE_DSET_ROW_LEN, world_rank);
  property::DatasetTransferList dxpl;
  dxpl.mpi_transfer_mode(property::MPITransferMode::Collective);
  dset.write(data,
             dataspace::Hyperslab({static_cast<size_t>(group_rank), 0},
                                  {1, EXAMPLE_DSET_ROW_LEN}),
             dxpl);
}

// Every rank of the group reads its row back and checks it.
static void verify_dataset(const file::File &file, int world_rank,
                           int group_rank) {
  node::Dataset dset = file.root().get_dataset(EXAMPLE_DSET_NAME);
  std::vector<int> data(EXAMPLE_DSET_ROW_LEN);
  property::DatasetTransferList dxpl;
  dxpl.mpi_transfer_mode(property::MPITransferMode::Collective);
  dset.read(data,
            dataspace::Hyperslab({static_cast<size_t>(group_rank), 0},
                                 {1, EXAMPLE_DSET_ROW_LEN}),
            dxpl);
  for (size_t i = 0; i < data.size(); i++)
    if (data[i] != world_rank) {
      std::cerr << "rank " << world_rank << " read " << data[i]
                << " at element " << i << " of its row, expected "
                << world_rank << std::endl;
      MPI_Abort(MPI_COMM_WORLD, 1);
    }
}

int main(int argc, char **argv) {
  // Initialize MPI.
  h5ex::MPISession mpi(argc, argv);
  int world_rank, world_size;
  MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
  MPI_Comm_size(MPI_COMM_WORLD, &world_size);
  std::string filename = file_name(EXAMPLE_FILE);

  // Split the ranks into two groups: the even ranks do HDF5 I/O.
  int color = world_rank % 2;
  MPI_Comm sub_comm = MPI_COMM_NULL;
  MPI_Comm_split(MPI_COMM_WORLD, color, world_rank, &sub_comm);
  int group_rank, group_size;
  MPI_Comm_rank(sub_comm, &group_rank);
  MPI_Comm_size(sub_comm, &group_size);

  if (color == 0) {
    if (group_rank == 0)
      std::cout << group_size << " of " << world_size
                << " ranks form the writer group" << std::endl;

    // Create the file with the communicator of the group and write the
    // dataset.  The file is closed at the end of the scope.
    {
      file::File file = file::create(filename, file::AccessFlags::Truncate,
                                     property::FileCreationList(),
                                     h5ex::parallel_fapl(sub_comm,
                                                         MPI_INFO_NULL));
      write_dataset(file, world_rank, group_rank, group_size);
    }

    // Reopen the file and verify the data.
    {
      file::File file = file::open(filename, file::AccessFlags::ReadOnly,
                                   h5ex::parallel_fapl(sub_comm,
                                                       MPI_INFO_NULL));
      verify_dataset(file, world_rank, group_rank);
    }
  } else {
    if (group_rank == 0)
      std::cout << group_size << " of " << world_size
                << " ranks are doing other work and stay out of HDF5"
                << std::endl;
  }

  MPI_Barrier(MPI_COMM_WORLD);
  if (world_rank == 0 && !std::getenv(HDF5_NOCLEANUP))
    MPI_File_delete(filename.c_str(), MPI_INFO_NULL);
  if (world_rank == 0)
    std::cout << "PHDF5 example finished with no errors" << std::endl;

  MPI_Comm_free(&sub_comm);
  return 0;
}

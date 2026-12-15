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
// h5cpp version of the HDF Group example ph5_filtered_writes.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_filtered_writes.c
//
// This example shows how to write data to filtered (here compressed) chunked
// datasets in parallel: first to chunks which every rank writes alone, then
// to chunks to which all the ranks write.
//
#include "h5ex_mpi_utils.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace hdf5;

static const char *const EXAMPLE_FILE = "ph5_filtered_writes.h5";
static const char *const EXAMPLE_DSET1_NAME = "DSET1";
static const char *const EXAMPLE_DSET2_NAME = "DSET2";
static const size_t EXAMPLE_DSET_CHUNK_DIM_SIZE = 10;

static int mpi_rank, mpi_size;

// The name of the file in the directory HDF5_PARAPREFIX, if it is set.
static std::string file_name(const char *name) {
  const char *par_prefix = std::getenv("HDF5_PARAPREFIX");
  return par_prefix ? std::string(par_prefix) + "/" + name : name;
}

// Add the deflate filter to the dataset creation property list, or the
// Fletcher32 checksum filter if deflate is not available.
static void set_filter(const property::DatasetCreationList &dcpl) {
  if (filter::is_filter_available(H5Z_FILTER_DEFLATE))
    filter::Deflate(6)(dcpl);
  else
    filter::Fletcher32()(dcpl);
}

// A chunked dataset with the filter.
static property::DatasetCreationList filtered_dcpl(const Dimensions &chunk) {
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk(chunk);
  set_filter(dcpl);
  return dcpl;
}

// Every rank writes to its own chunks: a block of 10 rows and 4 chunks.
static void write_dataset_no_overlap(
    const file::File &file, const property::DatasetTransferList &dxpl) {
  const size_t chunk = EXAMPLE_DSET_CHUNK_DIM_SIZE;
  size_t size = static_cast<size_t>(mpi_size);
  size_t rank = static_cast<size_t>(mpi_rank);
  node::Dataset dset(file.root(), EXAMPLE_DSET1_NAME, datatype::create<int>(),
                     dataspace::Simple({chunk * size, 4 * chunk}),
                     property::LinkCreationList(),
                     filtered_dcpl({chunk, chunk}));

  // Each rank writes its rank number to its block of rows.
  std::vector<int> data(chunk * 4 * chunk, mpi_rank);
  dset.write(data, dataspace::Hyperslab({rank * chunk, 0}, {chunk, 4 * chunk}),
             dxpl);
}

// Every rank writes one row of every chunk, i.e. all the ranks write to
// every chunk.
static void write_dataset_overlap(const file::File &file,
                                  const property::DatasetTransferList &dxpl) {
  const size_t chunk = EXAMPLE_DSET_CHUNK_DIM_SIZE;
  size_t size = static_cast<size_t>(mpi_size);
  size_t rank = static_cast<size_t>(mpi_rank);
  node::Dataset dset(file.root(), EXAMPLE_DSET2_NAME, datatype::create<int>(),
                     dataspace::Simple({size * size, chunk}),
                     property::LinkCreationList(),
                     filtered_dcpl({size, chunk}));

  // Each rank writes its rank number to every mpi_size-th row, starting at
  // the row mpi_rank.  The hyperslab arguments are: start, count, stride.
  std::vector<int> data(size * chunk, mpi_rank);
  dset.write(data,
             dataspace::Hyperslab({rank, 0}, {size, chunk}, {size, 1}), dxpl);
}

int main(int argc, char **argv) {
  // MPI variables
  MPI_Comm comm = MPI_COMM_WORLD;
  MPI_Info info = MPI_INFO_NULL;

  // Initialize MPI.
  h5ex::MPISession mpi(argc, argv);
  MPI_Comm_size(comm, &mpi_size);
  MPI_Comm_rank(comm, &mpi_rank);
  std::string filename = file_name(EXAMPLE_FILE);

  {
    // Set up file access property list with parallel I/O access.  Parallel
    // writes to filtered datasets require the latest file format.
    property::FileAccessList fapl = h5ex::parallel_fapl(comm, info);
    fapl.library_version_bounds(property::LibVersion::Latest,
                                property::LibVersion::Latest);

    // Create a new file collectively.
    file::File file = file::create(filename, file::AccessFlags::Truncate,
                                   property::FileCreationList(), fapl);

    // Parallel writes to filtered datasets have to be collective.
    property::DatasetTransferList dxpl;
    dxpl.mpi_transfer_mode(property::MPITransferMode::Collective);

    // Write to a dataset in which every rank writes its own chunks, and to a
    // dataset in which the ranks share the chunks.
    write_dataset_no_overlap(file, dxpl);
    write_dataset_overlap(file, dxpl);
  }

  std::cout << "PHDF5 example finished with no errors" << std::endl;

  // Delete the file unless HDF5_NOCLEANUP is set.
  if (!std::getenv(HDF5_NOCLEANUP))
    MPI_File_delete(filename.c_str(), MPI_INFO_NULL);

  return 0;
}

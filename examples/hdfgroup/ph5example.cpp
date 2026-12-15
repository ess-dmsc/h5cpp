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
// h5cpp version of the HDF Group example ph5example.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5example.c
//
// Example of using the parallel HDF5 library to access datasets: two
// datasets are written and read back independently and collectively by all
// the processes, by rows and by columns, and a file is created with a split
// communicator.  Last updated by the HDF Group from the test program
// testphdf5.  Options: -f <prefix> file prefix for the parallel test files
// (also $HDF5_PARAPREFIX), -r no read, -w no write, -v verbose.
//
#include "h5ex_mpi_utils.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace hdf5;

static const size_t SPACE1_DIM1 = 24;
static const size_t SPACE1_DIM2 = 24;
static const char *const DATASETNAME1 = "Data1";
static const char *const DATASETNAME2 = "Data2";
static const char *const PARAPREFIX = "HDF5_PARAPREFIX";  // file prefix
                                                          // environment
                                                          // variable name

enum class Slab { ByRow, ByCol };  // divide into slabs of rows or columns

static int nerrors = 0;  // errors count
static int mpi_size, mpi_rank;
static bool verbose = false;  // verbose, default as no.
static bool doread = true;    // read test
static bool dowrite = true;   // write test
static bool docleanup = true; // cleanup

// Print a message in verbose mode.
static void mesg(const std::string &text) {
  if (verbose)
    std::cout << text << std::endl;
}

// Print a banner with the rank of the process.
static void mpi_banner(const std::string &text) {
  std::cout << "--------------------------------" << std::endl;
  std::cout << "Proc " << mpi_rank << ": *** " << text << std::endl;
  std::cout << "--------------------------------" << std::endl;
}

// The block of a process: the rows or the columns divided by the number of
// processes.
struct Block {
  Dimensions start, count;
  dataspace::Hyperslab slab() const {
    return dataspace::Hyperslab(start, count);
  }
};

static Block slab_set(Slab mode) {
  size_t size = static_cast<size_t>(mpi_size);
  size_t rank = static_cast<size_t>(mpi_rank);
  if (mode == Slab::ByRow)
    return Block{{rank * (SPACE1_DIM1 / size), 0},
                 {SPACE1_DIM1 / size, SPACE1_DIM2}};
  return Block{{0, rank * (SPACE1_DIM2 / size)},
               {SPACE1_DIM1, SPACE1_DIM2 / size}};
}

// Put some trivial data in the data array: row * 100 + column + 1.
static std::vector<int> dataset_fill(const Block &block) {
  std::vector<int> data(block.count[0] * block.count[1]);
  auto it = data.begin();
  for (size_t i = 0; i < block.count[0]; i++)
    for (size_t j = 0; j < block.count[1]; j++)
      *it++ = static_cast<int>((i + block.start[0]) * 100 +
                               (j + block.start[1] + 1));
  return data;
}

// Print the content of the dataset.
static void dataset_print(const Block &block, const std::vector<int> &data) {
  auto it = data.begin();
  for (size_t i = 0; i < block.count[0]; i++) {
    std::cout << "Row " << i + block.start[0] << ": ";
    for (size_t j = 0; j < block.count[1]; j++)
      std::cout << std::setfill('0') << std::setw(3) << *it++ << " "
                << std::setfill(' ');
    std::cout << std::endl;
  }
}

// Verify the content of the dataset and count the errors.
static void dataset_vrfy(const Block &block, const std::vector<int> &data,
                         const std::vector<int> &original) {
  const int MAX_ERR_REPORT = 10;  // Maximum number of errors reported
  if (verbose)
    dataset_print(block, data);
  int nerr = 0;
  for (size_t i = 0; i < block.count[0]; i++)
    for (size_t j = 0; j < block.count[1]; j++) {
      size_t index = i * block.count[1] + j;
      if (data[index] != original[index] && ++nerr <= MAX_ERR_REPORT)
        std::cout << "Dataset Verify failed at [" << i << "][" << j
                  << "](row " << i + block.start[0] << ", col "
                  << j + block.start[1] << "): expect " << original[index]
                  << ", got " << data[index] << std::endl;
    }
  if (nerr > MAX_ERR_REPORT)
    std::cout << "[more errors ...]" << std::endl;
  if (nerr)
    std::cout << nerr << " errors found in dataset_vrfy" << std::endl;
  nerrors += nerr;
}

// A file access property list with the MPI-IO driver.
static property::FileAccessList mpio_fapl(MPI_Comm comm) {
  property::FileAccessList fapl;
  fapl.driver(file::MPIDriver(comm, MPI_INFO_NULL));
  return fapl;
}

// Create a file with two datasets and write data to them independently,
// every process its slab of rows.
static void phdf5writeInd(const std::string &filename) {
  mesg("Independent write test on file " + filename);
  file::File file = file::create(filename, file::AccessFlags::Truncate,
                                 property::FileCreationList(),
                                 h5ex::parallel_fapl(MPI_COMM_WORLD,
                                                     MPI_INFO_NULL));
  dataspace::Simple space({SPACE1_DIM1, SPACE1_DIM2});
  node::Dataset dataset1(file.root(), DATASETNAME1, datatype::create<int>(),
                         space);
  node::Dataset dataset2(file.root(), DATASETNAME2, datatype::create<int>(),
                         space);

  Block block = slab_set(Slab::ByRow);
  std::vector<int> data = dataset_fill(block);
  dataset1.write(data, block.slab());
  dataset2.write(data, block.slab());
}

// Read the data of the two datasets back independently and verify them.
static void phdf5readInd(const std::string &filename) {
  mesg("Independent read test on file " + filename);
  file::File file = file::open(filename, file::AccessFlags::ReadWrite,
                               mpio_fapl(MPI_COMM_WORLD));
  // (The C example opens DATASETNAME1 twice.)
  node::Dataset dataset1 = file.root().get_dataset(DATASETNAME1);
  node::Dataset dataset2 = file.root().get_dataset(DATASETNAME1);

  Block block = slab_set(Slab::ByRow);
  std::vector<int> original = dataset_fill(block);
  std::vector<int> data(original.size());
  dataset1.read(data, block.slab());
  dataset_vrfy(block, data, original);
  dataset2.read(data, block.slab());
  dataset_vrfy(block, data, original);
}

// Create a file with two datasets and write data to them collectively:
// the first dataset by rows, the second one by columns.
static void phdf5writeAll(const std::string &filename) {
  mesg("Collective write test on file " + filename);
  file::File file = file::create(filename, file::AccessFlags::Truncate,
                                 property::FileCreationList(),
                                 mpio_fapl(MPI_COMM_WORLD));
  dataspace::Simple space({SPACE1_DIM1, SPACE1_DIM2});
  node::Dataset dataset1(file.root(), DATASETNAME1, datatype::create<int>(),
                         space);
  node::Dataset dataset2(file.root(), DATASETNAME2, datatype::create<int>(),
                         space);
  property::DatasetTransferList xfer_plist;
  xfer_plist.mpi_transfer_mode(property::MPITransferMode::Collective);

  Block block = slab_set(Slab::ByRow);
  std::vector<int> data = dataset_fill(block);
  if (verbose)
    dataset_print(block, data);
  dataset1.write(data, block.slab(), xfer_plist);

  block = slab_set(Slab::ByCol);
  data = dataset_fill(block);
  if (verbose)
    dataset_print(block, data);
  dataset2.write(data, block.slab(), xfer_plist);
}

// Read the data of the two datasets back collectively and verify them:
// the first dataset by columns, the second one by rows.
static void phdf5readAll(const std::string &filename) {
  mesg("Collective read test on file " + filename);
  file::File file = file::open(filename, file::AccessFlags::ReadWrite,
                               mpio_fapl(MPI_COMM_WORLD));
  // (The C example opens DATASETNAME1 twice.)
  node::Dataset dataset1 = file.root().get_dataset(DATASETNAME1);
  node::Dataset dataset2 = file.root().get_dataset(DATASETNAME1);
  property::DatasetTransferList xfer_plist;
  xfer_plist.mpi_transfer_mode(property::MPITransferMode::Collective);

  Block block = slab_set(Slab::ByCol);
  std::vector<int> original = dataset_fill(block);
  std::vector<int> data(original.size());
  dataset1.read(data, block.slab(), xfer_plist);
  dataset_vrfy(block, data, original);

  block = slab_set(Slab::ByRow);
  original = dataset_fill(block);
  data.resize(original.size());
  dataset2.read(data, block.slab(), xfer_plist);
  dataset_vrfy(block, data, original);
}

// Split the communicator: the even processes create a file with their
// communicator, the odd ones only synchronize.
static void test_split_comm_access(const std::vector<std::string> &filenames) {
  mesg("Split Communicator access test");
  int color = mpi_rank % 2;
  MPI_Comm comm;
  MPI_Comm_split(MPI_COMM_WORLD, color, mpi_rank, &comm);
  if (color) {
    // odd-rank processes
    MPI_Barrier(comm);
  } else {
    // even-rank processes
    file::File file = file::create(filenames[0], file::AccessFlags::Truncate,
                                   property::FileCreationList(),
                                   mpio_fapl(comm));
    file.close();
    // delete the test file
    if (mpi_rank == 0)
      MPI_File_delete(filenames[0].c_str(), MPI_INFO_NULL);
  }
  MPI_Comm_free(&comm);
}

// Show command usage.
static void usage() {
  std::cout << "Usage: testphdf5 [-f <prefix>] [-r] [-w] [-v]" << std::endl
            << "\t-f\tfile prefix for parallel test files." << std::endl
            << "\t \t e.g. pfs:/PFS/myname" << std::endl
            << "\t \tcan be set via $" << PARAPREFIX << "." << std::endl
            << "\t \tDefault is current directory." << std::endl
            << "\t-c\tno cleanup" << std::endl
            << "\t-r\tno read" << std::endl
            << "\t-w\tno write" << std::endl
            << "\t-v\tverbose on" << std::endl
            << "\tdefault do write then read" << std::endl
            << std::endl;
}

// Compose the test filenames with the prefix supplied.
static void mkfilenames(const std::string &prefix,
                        std::vector<std::string> &testfiles) {
  for (size_t i = 0; i < testfiles.size(); i++)
    testfiles[i] = prefix + "/ParaEg" + std::to_string(i) + ".h5";
}

// Parse the command line options.
static bool parse_options(int argc, char **argv,
                          std::vector<std::string> &testfiles) {
  for (int i = 1; i < argc && argv[i][0] == '-'; i++) {
    switch (argv[i][1]) {
      case 'f':
        if (++i >= argc) {
          usage();
          nerrors++;
          return false;
        }
        mkfilenames(argv[i], testfiles);
        break;
      case 'c':
        docleanup = false;  // no cleanup
        break;
      case 'r':
        doread = false;
        break;
      case 'w':
        dowrite = false;
        break;
      case 'v':
        verbose = true;
        break;
      default:
        usage();
        nerrors++;
        return false;
    }
  }
  if (testfiles[0].empty()) {
    const char *env = std::getenv(PARAPREFIX);
    mkfilenames(env ? env : ".", testfiles);
  }
  return true;
}

// Cleanup temporary test files.
static void cleanup(const std::vector<std::string> &testfiles) {
  for (const std::string &name : testfiles)
    MPI_File_delete(name.c_str(), MPI_INFO_NULL);
}

int main(int argc, char **argv) {
  h5ex::MPISession mpi(argc, argv);
  MPI_Comm_size(MPI_COMM_WORLD, &mpi_size);
  MPI_Comm_rank(MPI_COMM_WORLD, &mpi_rank);
  std::vector<std::string> testfiles(2);  // names of the test files

  size_t size = static_cast<size_t>(mpi_size);
  if (SPACE1_DIM1 % size || SPACE1_DIM2 % size) {
    std::cout << "DIM1(" << SPACE1_DIM1 << ") and DIM2(" << SPACE1_DIM2
              << ") must be multiples of processes (" << mpi_size << ")"
              << std::endl;
    nerrors++;
  } else if (parse_options(argc, argv, testfiles)) {
    if (mpi_rank == 0) {
      std::cout << "Parallel test files are:" << std::endl;
      for (const std::string &name : testfiles)
        std::cout << "   " << name << std::endl;
    }

    if (dowrite) {
      mpi_banner("testing PHDF5 dataset using split communicators...");
      test_split_comm_access(testfiles);
      mpi_banner("testing PHDF5 dataset independent write...");
      phdf5writeInd(testfiles[0]);
      mpi_banner("testing PHDF5 dataset collective write...");
      phdf5writeAll(testfiles[1]);
    }
    if (doread) {
      mpi_banner("testing PHDF5 dataset independent read...");
      phdf5readInd(testfiles[0]);
      mpi_banner("testing PHDF5 dataset collective read...");
      phdf5readAll(testfiles[1]);
    }
    if (!(dowrite || doread)) {
      usage();
      nerrors++;
    }
  }

  if (mpi_rank == 0) {  // only process 0 reports
    if (nerrors) {
      std::cout << "***PHDF5 example detected " << nerrors << " errors***"
                << std::endl;
    } else {
      std::cout << "=====================================" << std::endl;
      std::cout << "PHDF5 example finished with no errors" << std::endl;
      std::cout << "=====================================" << std::endl;
    }
  }
  if (docleanup)
    cleanup(testfiles);
  return nerrors;
}

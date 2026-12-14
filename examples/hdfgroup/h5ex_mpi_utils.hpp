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
// Helpers of the h5cpp versions of the parallel HDF5 examples
//
#pragma once

#include <h5cpp/hdf5.hpp>
#include <mpi.h>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

// The name of the environment variable which keeps the files of the
// examples.  Older HDF5 versions do not define it in their public headers.
#ifndef HDF5_NOCLEANUP
#define HDF5_NOCLEANUP "HDF5_NOCLEANUP"
#endif

namespace h5ex {

//! aborts all the ranks if a rank terminates with an exception.  Without
//! it, the other ranks would wait forever in the collective calls.
[[noreturn]] inline void abort_all_ranks() {
  if (std::exception_ptr error = std::current_exception()) {
    try {
      std::rethrow_exception(error);
    } catch (const std::exception &e) {
      std::cerr << "Uncaught exception: " << e.what() << std::endl;
    } catch (...) {
      std::cerr << "Uncaught exception" << std::endl;
    }
  }
  MPI_Abort(MPI_COMM_WORLD, 1);
  std::abort();  // MPI_Abort does not return
}

//! initializes MPI and finalizes it at the end of its scope.  All the HDF5
//! objects have to be closed before, i.e. they have to be destroyed before
//! this object.  An uncaught exception of a rank aborts all the ranks.
class MPISession {
 public:
  MPISession(int &argc, char **&argv) {
    MPI_Init(&argc, &argv);
    std::set_terminate(abort_all_ranks);
  }
  MPISession(const MPISession &) = delete;
  MPISession &operator=(const MPISession &) = delete;
  ~MPISession() { MPI_Finalize(); }
};

//! a file access property list for parallel I/O with the MPI-IO driver and
//! collective metadata reads and writes.  h5cpp does not wrap the
//! collective metadata properties yet, so the C functions are called with
//! the identifier of the property list.
inline hdf5::property::FileAccessList parallel_fapl(MPI_Comm comm,
                                                    MPI_Info info) {
  hdf5::property::FileAccessList fapl;
  fapl.driver(hdf5::file::MPIDriver(comm, info));
  if (H5Pset_all_coll_metadata_ops(static_cast<hid_t>(fapl), true) < 0 ||
      H5Pset_coll_metadata_write(static_cast<hid_t>(fapl), true) < 0)
    throw std::runtime_error("Failure to set collective metadata access");
  return fapl;
}

}  // namespace h5ex

#
# h5cpp versions of the HDF Group examples, see README.md
#
set(H5EX_EXAMPLES
  # datasets (H5D)
  h5ex_d_alloc
  h5ex_d_checksum
  h5ex_d_chunk
  h5ex_d_compact
  h5ex_d_extern
  h5ex_d_fillval
  h5ex_d_gzip
  h5ex_d_hyper
  h5ex_d_nbit
  h5ex_d_rdwr
  h5ex_d_shuffle
  h5ex_d_sofloat
  h5ex_d_soint
  h5ex_d_szip
  h5ex_d_transform
  h5ex_d_unlimadd
  h5ex_d_unlimgzip
  h5ex_d_unlimmod
  # groups (H5G)
  h5ex_g_compact
  h5ex_g_corder
  h5ex_g_create
  h5ex_g_intermediate
  h5ex_g_iterate
  h5ex_g_phase
  h5ex_g_traverse
  h5ex_g_visit
  # datatypes (H5T)
  h5ex_t_array
  h5ex_t_arrayatt
  h5ex_t_cmpd
  h5ex_t_cmpdatt
  h5ex_t_cpxcmpd
  h5ex_t_cpxcmpdatt
  h5ex_t_enum
  h5ex_t_enumatt
  h5ex_t_float
  h5ex_t_floatatt
  h5ex_t_int
  h5ex_t_intatt
  h5ex_t_objref
  h5ex_t_objrefatt
  h5ex_t_regref
  h5ex_t_regrefatt
  h5ex_t_string
  h5ex_t_stringatt
  h5ex_t_vlen
  h5ex_t_vlenatt
  h5ex_t_vlstring
  h5ex_t_vlstringatt
  # filter plugins (H5FLT), the plugins have to be installed
  h5ex_d_bitgroom
  h5ex_d_blosc
  h5ex_d_blosc2
  h5ex_d_bshuf
  h5ex_d_bzip2
  h5ex_d_granularbr
  h5ex_d_jpeg
  h5ex_d_lz4
  h5ex_d_lzf
  h5ex_d_zfp
  h5ex_d_zstd
  # tutorial (TUTR)
  h5_attribute
  h5_chunk_read
  h5_cmprss
  h5_compound
  h5_crtatt
  h5_crtdat
  h5_crtgrp
  h5_crtgrpar
  h5_crtgrpd
  h5_extend
  h5_extend_write
  h5_group
  h5_interm_group
  h5_rdwt
  h5_read
  h5_ref2reg_deprec
  h5_reference_deprec
  h5_select
  h5_subset
  h5_write
  )

foreach(example ${H5EX_EXAMPLES})
  add_executable(${example} ${example}.cpp)
  target_link_libraries(${example} PRIVATE h5cpp::h5cpp)
  add_dependencies(examples ${example})
endforeach()

# virtual datasets (H5VDS) need HDF5 >= 1.10
if (NOT HDF5_VERSION OR HDF5_VERSION VERSION_GREATER_EQUAL "1.10.0")
  foreach(example h5ex_vds h5ex_vds-eiger h5ex_vds-exc h5ex_vds-exclim h5ex_vds-percival h5ex_vds-percival-unlim h5ex_vds-percival-unlim-maxmin h5ex_vds-simpleIO)
    add_executable(${example} ${example}.cpp)
    target_link_libraries(${example} PRIVATE h5cpp::h5cpp)
    add_dependencies(examples ${example})
  endforeach()
endif()

# parallel examples (H5PAR) need h5cpp and HDF5 with MPI, they are run with
# mpirun, e.g. mpirun -n 4 ph5_dataset.  H5CPP_MPI_ENABLED is set by an
# installed h5cpp, H5CPP_WITH_MPI when the examples are built with h5cpp.
if (H5CPP_MPI_ENABLED OR H5CPP_WITH_MPI)
  foreach(example ph5_comm_split ph5_dataset ph5_file_create ph5_filtered_writes ph5_filtered_writes_no_sel ph5_hyperslab_by_chunk ph5_hyperslab_by_col ph5_hyperslab_by_pattern ph5_hyperslab_by_row ph5example)
    add_executable(${example} ${example}.cpp)
    # the examples call MPI directly
    target_link_libraries(${example} PRIVATE h5cpp::h5cpp ${MPI_C_LIBRARIES})
    add_dependencies(examples ${example})
  endforeach()
endif()

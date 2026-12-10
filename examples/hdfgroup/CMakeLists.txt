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
  )

foreach(example ${H5EX_EXAMPLES})
  add_executable(${example} ${example}.cpp)
  target_link_libraries(${example} PRIVATE h5cpp::h5cpp)
endforeach()

# h5cpp versions of the HDF Group examples, see README.md
h5ex_examples = [
  # datasets (H5D)
  'h5ex_d_alloc',
  'h5ex_d_checksum',
  'h5ex_d_chunk',
  'h5ex_d_compact',
  'h5ex_d_extern',
  'h5ex_d_fillval',
  'h5ex_d_gzip',
  'h5ex_d_hyper',
  'h5ex_d_nbit',
  'h5ex_d_rdwr',
  'h5ex_d_shuffle',
  'h5ex_d_sofloat',
  'h5ex_d_soint',
  'h5ex_d_szip',
  'h5ex_d_transform',
  'h5ex_d_unlimadd',
  'h5ex_d_unlimgzip',
  'h5ex_d_unlimmod',
  # groups (H5G)
  'h5ex_g_compact',
  'h5ex_g_corder',
  'h5ex_g_create',
  'h5ex_g_intermediate',
  'h5ex_g_iterate',
  'h5ex_g_phase',
  'h5ex_g_traverse',
  'h5ex_g_visit',
  # datatypes (H5T)
  'h5ex_t_array',
  'h5ex_t_arrayatt',
  'h5ex_t_cmpd',
  'h5ex_t_cmpdatt',
  'h5ex_t_cpxcmpd',
  'h5ex_t_cpxcmpdatt',
  'h5ex_t_enum',
  'h5ex_t_enumatt',
  'h5ex_t_float',
  'h5ex_t_floatatt',
  'h5ex_t_int',
  'h5ex_t_intatt',
  'h5ex_t_objref',
  'h5ex_t_objrefatt',
  'h5ex_t_regref',
  'h5ex_t_regrefatt',
  'h5ex_t_string',
  'h5ex_t_stringatt',
  'h5ex_t_vlen',
  'h5ex_t_vlenatt',
  'h5ex_t_vlstring',
  'h5ex_t_vlstringatt',
  # filter plugins (H5FLT), the plugins have to be installed
  'h5ex_d_bitgroom',
  'h5ex_d_blosc',
  'h5ex_d_blosc2',
  'h5ex_d_bshuf',
  'h5ex_d_bzip2',
  'h5ex_d_granularbr',
  'h5ex_d_jpeg',
  'h5ex_d_lz4',
  'h5ex_d_lzf',
  'h5ex_d_zfp',
  'h5ex_d_zstd',
  # tutorial (TUTR)
  'h5_attribute',
  'h5_chunk_read',
  'h5_cmprss',
  'h5_compound',
  'h5_crtatt',
  'h5_crtdat',
  'h5_crtgrp',
  'h5_crtgrpar',
  'h5_crtgrpd',
  'h5_extend',
  'h5_extend_write',
  'h5_group',
  'h5_interm_group',
  'h5_rdwt',
  'h5_read',
  'h5_ref2reg_deprec',
  'h5_reference_deprec',
  'h5_select',
  'h5_subset',
  'h5_write',
]

# virtual datasets (H5VDS) need HDF5 >= 1.10
hdf5 = dependency('hdf5', language: 'c', required: false)
if not hdf5.found() or hdf5.version().version_compare('>=1.10.0')
  h5ex_examples += [
    'h5ex_vds',
    'h5ex_vds-eiger',
    'h5ex_vds-exc',
    'h5ex_vds-exclim',
    'h5ex_vds-percival',
    'h5ex_vds-percival-unlim',
    'h5ex_vds-percival-unlim-maxmin',
    'h5ex_vds-simpleIO',
  ]
endif

foreach example : h5ex_examples
  executable(example, example + '.cpp', dependencies: [h5cpp])
endforeach

# parallel examples (H5PAR), with h5cpp built with MPI (-Dwith-mpi=true)
if get_option('with-mpi')
  foreach example : [
    'ph5_comm_split',
    'ph5_dataset',
    'ph5_file_create',
    'ph5_filtered_writes',
    'ph5_filtered_writes_no_sel',
    'ph5_hyperslab_by_chunk',
    'ph5_hyperslab_by_col',
    'ph5_hyperslab_by_pattern',
    'ph5_hyperslab_by_row',
    'ph5example',
  ]
    executable(example, example + '.cpp',
               dependencies: [h5cpp, dependency('mpi', language: 'cpp')])
  endforeach
endif

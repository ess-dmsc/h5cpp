# h5cpp versions of the HDF Group examples

The programs in this directory do the same as the
[C examples of the HDF Group](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C), step by step and
with the same output, but with *h5cpp* instead of the C API.  Every program
has the name of the C example it is based on, so that the two can be compared
side by side.

They are built together with the other examples, see
[../Readme.md](../Readme.md).  Common helper functions, e.g. for printing
the data as the C examples do, are in [h5ex_utils.hpp](h5ex_utils.hpp).

## Datasets (H5D)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_d_alloc.cpp](h5ex_d_alloc.cpp) | [h5ex_d_alloc.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_alloc.c) | space allocation time, space status and storage size |
| [h5ex_d_checksum.cpp](h5ex_d_checksum.cpp) | [h5ex_d_checksum.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_checksum.c) | Fletcher32 checksum filter |
| [h5ex_d_chunk.cpp](h5ex_d_chunk.cpp) | [h5ex_d_chunk.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_chunk.c) | chunked layout, writing and reading by hyperslabs |
| [h5ex_d_compact.cpp](h5ex_d_compact.cpp) | [h5ex_d_compact.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_compact.c) | compact layout |
| [h5ex_d_extern.cpp](h5ex_d_extern.cpp) | [h5ex_d_extern.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_extern.c) | external storage |
| [h5ex_d_fillval.cpp](h5ex_d_fillval.cpp) | [h5ex_d_fillval.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_fillval.c) | fill value, extending a dataset |
| [h5ex_d_gzip.cpp](h5ex_d_gzip.cpp) | [h5ex_d_gzip.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_gzip.c) | gzip (deflate) compression |
| [h5ex_d_hyper.cpp](h5ex_d_hyper.cpp) | [h5ex_d_hyper.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_hyper.c) | writing and reading by hyperslabs |
| [h5ex_d_nbit.cpp](h5ex_d_nbit.cpp) | [h5ex_d_nbit.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_nbit.c) | N-Bit filter |
| [h5ex_d_rdwr.cpp](h5ex_d_rdwr.cpp) | [h5ex_d_rdwr.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_rdwr.c) | writing and reading a dataset |
| [h5ex_d_shuffle.cpp](h5ex_d_shuffle.cpp) | [h5ex_d_shuffle.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_shuffle.c) | shuffle filter with gzip compression |
| [h5ex_d_sofloat.cpp](h5ex_d_sofloat.cpp) | [h5ex_d_sofloat.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_sofloat.c) | Scale-Offset filter for floating point numbers |
| [h5ex_d_soint.cpp](h5ex_d_soint.cpp) | [h5ex_d_soint.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_soint.c) | Scale-Offset filter for integers |
| [h5ex_d_szip.cpp](h5ex_d_szip.cpp) | [h5ex_d_szip.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_szip.c) | szip compression |
| [h5ex_d_transform.cpp](h5ex_d_transform.cpp) | [h5ex_d_transform.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_transform.c) | data transform expressions |
| [h5ex_d_unlimadd.cpp](h5ex_d_unlimadd.cpp) | [h5ex_d_unlimadd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_unlimadd.c) | extending an unlimited dataset, writing the new part |
| [h5ex_d_unlimgzip.cpp](h5ex_d_unlimgzip.cpp) | [h5ex_d_unlimgzip.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_unlimgzip.c) | extending an unlimited dataset with gzip compression |
| [h5ex_d_unlimmod.cpp](h5ex_d_unlimmod.cpp) | [h5ex_d_unlimmod.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_unlimmod.c) | extending an unlimited dataset, rewriting all of it |

## Groups (H5G)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_g_compact.cpp](h5ex_g_compact.cpp) | [h5ex_g_compact.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_compact.c) | compact-or-indexed group format, file sizes |
| [h5ex_g_corder.cpp](h5ex_g_corder.cpp) | [h5ex_g_corder.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_corder.c) | tracking links by creation order |
| [h5ex_g_create.cpp](h5ex_g_create.cpp) | [h5ex_g_create.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_create.c) | creating, opening and closing a group |
| [h5ex_g_intermediate.cpp](h5ex_g_intermediate.cpp) | [h5ex_g_intermediate.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_intermediate.c) | creating intermediate groups |
| [h5ex_g_iterate.cpp](h5ex_g_iterate.cpp) | [h5ex_g_iterate.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_iterate.c) | iterating over the members of a group |
| [h5ex_g_phase.cpp](h5ex_g_phase.cpp) | [h5ex_g_phase.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_phase.c) | conversion between compact and dense groups |
| [h5ex_g_traverse.cpp](h5ex_g_traverse.cpp) | [h5ex_g_traverse.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_traverse.c) | recursive traversal with loop detection |
| [h5ex_g_visit.cpp](h5ex_g_visit.cpp) | [h5ex_g_visit.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_visit.c) | visiting all objects and all links of a file |

`h5ex_g_iterate`, `h5ex_g_traverse` and `h5ex_g_visit` read the files
`h5ex_g_iterate.h5`, `h5ex_g_traverse.h5` and `h5ex_g_visit.h5` of the
[H5G examples](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G) of the HDF Group, which have to be copied to the
directory where the programs are run.

`h5ex_g_compact` creates the first file with the default file access
properties.  Up to HDF5 1.14 its group has the original format
(`H5G_STORAGE_TYPE_SYMBOL_TABLE`, 1832 bytes), as in the expected output of
the C example.  HDF5 2.x creates files in a newer format by default, so both
files get compact groups (342 bytes), with the C example too.

## Datatypes (H5T)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_t_array.cpp](h5ex_t_array.cpp) | [h5ex_t_array.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_array.c) | array datatypes in a dataset |
| [h5ex_t_arrayatt.cpp](h5ex_t_arrayatt.cpp) | [h5ex_t_arrayatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_arrayatt.c) | array datatypes in an attribute |
| [h5ex_t_cmpd.cpp](h5ex_t_cmpd.cpp) | [h5ex_t_cmpd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cmpd.c) | compound datatypes in a dataset |
| [h5ex_t_cmpdatt.cpp](h5ex_t_cmpdatt.cpp) | [h5ex_t_cmpdatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cmpdatt.c) | compound datatypes in an attribute |
| [h5ex_t_cpxcmpd.cpp](h5ex_t_cpxcmpd.cpp) | [h5ex_t_cpxcmpd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cpxcmpd.c) | a complex compound datatype with references in a dataset |
| [h5ex_t_cpxcmpdatt.cpp](h5ex_t_cpxcmpdatt.cpp) | [h5ex_t_cpxcmpdatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cpxcmpdatt.c) | a complex compound datatype with references in an attribute |
| [h5ex_t_enum.cpp](h5ex_t_enum.cpp) | [h5ex_t_enum.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_enum.c) | enumerated datatypes in a dataset |
| [h5ex_t_enumatt.cpp](h5ex_t_enumatt.cpp) | [h5ex_t_enumatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_enumatt.c) | enumerated datatypes in an attribute |
| [h5ex_t_float.cpp](h5ex_t_float.cpp) | [h5ex_t_float.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_float.c) | floating point datatypes in a dataset |
| [h5ex_t_floatatt.cpp](h5ex_t_floatatt.cpp) | [h5ex_t_floatatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_floatatt.c) | floating point datatypes in an attribute |
| [h5ex_t_int.cpp](h5ex_t_int.cpp) | [h5ex_t_int.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_int.c) | integer datatypes in a dataset |
| [h5ex_t_intatt.cpp](h5ex_t_intatt.cpp) | [h5ex_t_intatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_intatt.c) | integer datatypes in an attribute |
| [h5ex_t_objref.cpp](h5ex_t_objref.cpp) | [h5ex_t_objref.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_objref.c) | object references in a dataset |
| [h5ex_t_objrefatt.cpp](h5ex_t_objrefatt.cpp) | [h5ex_t_objrefatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_objrefatt.c) | object references in an attribute |
| [h5ex_t_regref.cpp](h5ex_t_regref.cpp) | [h5ex_t_regref.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_regref.c) | region references in a dataset |
| [h5ex_t_regrefatt.cpp](h5ex_t_regrefatt.cpp) | [h5ex_t_regrefatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_regrefatt.c) | region references in an attribute |
| [h5ex_t_string.cpp](h5ex_t_string.cpp) | [h5ex_t_string.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_string.c) | fixed-length strings in a dataset |
| [h5ex_t_stringatt.cpp](h5ex_t_stringatt.cpp) | [h5ex_t_stringatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_stringatt.c) | fixed-length strings in an attribute |
| [h5ex_t_vlen.cpp](h5ex_t_vlen.cpp) | [h5ex_t_vlen.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlen.c) | variable-length datatypes in a dataset |
| [h5ex_t_vlenatt.cpp](h5ex_t_vlenatt.cpp) | [h5ex_t_vlenatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlenatt.c) | variable-length datatypes in an attribute |
| [h5ex_t_vlstring.cpp](h5ex_t_vlstring.cpp) | [h5ex_t_vlstring.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlstring.c) | variable-length strings in a dataset |
| [h5ex_t_vlstringatt.cpp](h5ex_t_vlstringatt.cpp) | [h5ex_t_vlstringatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlstringatt.c) | variable-length strings in an attribute |

The other datatype examples of the HDF Group need features which *h5cpp*
does not wrap yet, so they are not covered: bitfields (`h5ex_t_bit`), opaque
datatypes (`h5ex_t_opaque`), committed datatypes (`h5ex_t_commit`),
and datatype conversion (`h5ex_t_convert`).

The references are `node::ObjectReference` and `node::RegionReference`,
which are written with the datatypes `H5T_STD_REF_OBJ` and
`H5T_STD_REF_DSETREG`, as the C examples do with the HDF5 1.10 API
(`-DH5_USE_110_API`).  With the HDF5 1.12 API the C examples write them with
`H5T_STD_REF`, so only then do the files differ.  The types and the data of
the two complex compound examples are defined in
[h5ex_cpxcmpd.hpp](h5ex_cpxcmpd.hpp).

## Virtual datasets (H5VDS)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_vds.cpp](h5ex_vds.cpp) | [h5ex_vds.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds.c) | mapping rows of a virtual dataset to source datasets |
| [h5ex_vds-eiger.cpp](h5ex_vds-eiger.cpp) | [h5ex_vds-eiger.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-eiger.c) | unlimited mapping to files with printf-style names (Eiger) |
| [h5ex_vds-exc.cpp](h5ex_vds-exc.cpp) | [h5ex_vds-exc.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-exc.c) | unlimited mappings of alternating source datasets (Excalibur) |
| [h5ex_vds-exclim.cpp](h5ex_vds-exclim.cpp) | [h5ex_vds-exclim.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-exclim.c) | fixed-size mappings of alternating source datasets (Excalibur) |
| [h5ex_vds-percival.cpp](h5ex_vds-percival.cpp) | [h5ex_vds-percival.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-percival.c) | interleaved planes of source datasets (Percival) |
| [h5ex_vds-percival-unlim.cpp](h5ex_vds-percival-unlim.cpp) | [h5ex_vds-percival-unlim.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-percival-unlim.c) | interleaved planes of growing source datasets |
| [h5ex_vds-percival-unlim-maxmin.cpp](h5ex_vds-percival-unlim-maxmin.cpp) | [h5ex_vds-percival-unlim-maxmin.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-percival-unlim-maxmin.c) | first missing and last available virtual views |
| [h5ex_vds-simpleIO.cpp](h5ex_vds-simpleIO.cpp) | [h5ex_vds-simpleIO.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-simpleIO.c) | virtual dataset I/O |

`h5ex_vds-exclim.c` prints the selection in the virtual dataset as the
selection in the source dataset (it calls `H5Sget_regular_hyperslab` with
`vspace` instead of `src_space`) and prints its data beyond the end of its
buffer, so the outputs of the two programs differ in these lines.

## Filter plugins (H5FLT)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_d_bitgroom.cpp](h5ex_d_bitgroom.cpp) | [h5ex_d_bitgroom.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_bitgroom.c) | BitGroom quantization |
| [h5ex_d_blosc.cpp](h5ex_d_blosc.cpp) | [h5ex_d_blosc.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_blosc.c) | blosc compression |
| [h5ex_d_blosc2.cpp](h5ex_d_blosc2.cpp) | [h5ex_d_blosc2.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_blosc2.c) | blosc2 compression |
| [h5ex_d_bshuf.cpp](h5ex_d_bshuf.cpp) | [h5ex_d_bshuf.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_bshuf.c) | bitshuffle filter |
| [h5ex_d_bzip2.cpp](h5ex_d_bzip2.cpp) | [h5ex_d_bzip2.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_bzip2.c) | bzip2 compression |
| [h5ex_d_granularbr.cpp](h5ex_d_granularbr.cpp) | [h5ex_d_granularbr.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_granularbr.c) | Granular BitRound quantization |
| [h5ex_d_jpeg.cpp](h5ex_d_jpeg.cpp) | [h5ex_d_jpeg.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_jpeg.c) | jpeg compression |
| [h5ex_d_lz4.cpp](h5ex_d_lz4.cpp) | [h5ex_d_lz4.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_lz4.c) | lz4 compression |
| [h5ex_d_lzf.cpp](h5ex_d_lzf.cpp) | [h5ex_d_lzf.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_lzf.c) | lzf compression |
| [h5ex_d_zfp.cpp](h5ex_d_zfp.cpp) | [h5ex_d_zfp.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_zfp.c) | zfp compression |
| [h5ex_d_zstd.cpp](h5ex_d_zstd.cpp) | [h5ex_d_zstd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_zstd.c) | zstd compression |

The filters are applied with `filter::ExternalFilter`.  The plugins are
loaded by the HDF5 library at run time, see `HDF5_PLUGIN_PATH`.  Without the
plugin, a program prints `H5Zfilter_avail - not found.` and exits with 1, as
the C example does.  The C examples close the library with `H5close()`
before reading the data, to show that the plugin is loaded again; *h5cpp*
keeps datatype identifiers in static variables, so this is not done.

## Tutorial (TUTR)

| h5cpp | C API | topic |
|---|---|---|
| [h5_attribute.cpp](h5_attribute.cpp) | [h5_attribute.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_attribute.c) | attributes: by name, by index and by iteration |
| [h5_chunk_read.cpp](h5_chunk_read.cpp) | [h5_chunk_read.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_chunk_read.c) | reading parts of a chunked dataset (run after h5_extend_write) |
| [h5_cmprss.cpp](h5_cmprss.cpp) | [h5_cmprss.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_cmprss.c) | a compressed dataset |
| [h5_compound.cpp](h5_compound.cpp) | [h5_compound.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_compound.c) | compound datatypes and reading subsets of fields |
| [h5_crtatt.cpp](h5_crtatt.cpp) | [h5_crtatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtatt.c) | an attribute of a dataset (run after h5_crtdat) |
| [h5_crtdat.cpp](h5_crtdat.cpp) | [h5_crtdat.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtdat.c) | creating a dataset |
| [h5_crtgrp.cpp](h5_crtgrp.cpp) | [h5_crtgrp.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtgrp.c) | creating a group |
| [h5_crtgrpar.cpp](h5_crtgrpar.cpp) | [h5_crtgrpar.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtgrpar.c) | groups with absolute and relative names |
| [h5_crtgrpd.cpp](h5_crtgrpd.cpp) | [h5_crtgrpd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtgrpd.c) | datasets in groups (run after h5_crtgrpar) |
| [h5_extend.cpp](h5_extend.cpp) | [h5_extend.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_extend.c) | an extendible dataset |
| [h5_extend_write.cpp](h5_extend_write.cpp) | [h5_extend_write.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_extend_write.c) | extending a dataset in two dimensions |
| [h5_group.cpp](h5_group.cpp) | [h5_group.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_group.c) | hard links and iteration over groups |
| [h5_interm_group.cpp](h5_interm_group.cpp) | [h5_interm_group.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_interm_group.c) | intermediate groups |
| [h5_rdwt.cpp](h5_rdwt.cpp) | [h5_rdwt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_rdwt.c) | writing and reading a dataset (run after h5_crtdat) |
| [h5_read.cpp](h5_read.cpp) | [h5_read.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_read.c) | reading a hyperslab into a 3D buffer (run after h5_write) |
| [h5_ref2reg_deprec.cpp](h5_ref2reg_deprec.cpp) | [h5_ref2reg_deprec.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_ref2reg_deprec.c) | region references to a hyperslab and to points |
| [h5_reference_deprec.cpp](h5_reference_deprec.cpp) | [h5_reference_deprec.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_reference_deprec.c) | object references to a group and a dataset |
| [h5_select.cpp](h5_select.cpp) | [h5_select.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_select.c) | hyperslab, point and union selections |
| [h5_subset.cpp](h5_subset.cpp) | [h5_subset.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_subset.c) | writing and reading a subset |
| [h5_write.cpp](h5_write.cpp) | [h5_write.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_write.c) | writing a dataset |

The other tutorial examples need features which *h5cpp* does not wrap yet:
the references of the HDF5 1.12 API (`H5R_ref_t`), which can point to
objects of other files (`h5_ref_extern`) and which old references are
converted to (`h5_ref_compat`), file mounting (`h5_mount`), user-defined and
external link
classes (`h5_extlink`, `h5_elink_unix2win`), debug tracing
(`h5_debug_trace`), the split driver (`h5_drivers`) and shared object header
messages (`h5_shared_mesg`).  `h5_dtransform.c` does not build with HDF5
1.14.

## Parallel HDF5 (H5PAR)

| h5cpp | C API | topic | processes |
|---|---|---|---|
| [ph5_comm_split.cpp](ph5_comm_split.cpp) | [ph5_comm_split.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_comm_split.c) | parallel I/O of a subset of the ranks with a split communicator | 4 |
| [ph5_dataset.cpp](ph5_dataset.cpp) | [ph5_dataset.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_dataset.c) | collective write of a whole dataset | 4 |
| [ph5_file_create.cpp](ph5_file_create.cpp) | [ph5_file_create.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_file_create.c) | creating a file in parallel | 4 |
| [ph5_filtered_writes.cpp](ph5_filtered_writes.cpp) | [ph5_filtered_writes.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_filtered_writes.c) | collective writes to compressed chunked datasets | 4 |
| [ph5_filtered_writes_no_sel.cpp](ph5_filtered_writes_no_sel.cpp) | [ph5_filtered_writes_no_sel.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_filtered_writes_no_sel.c) | collective filtered writes with ranks without a selection | 4 |
| [ph5_hyperslab_by_chunk.cpp](ph5_hyperslab_by_chunk.cpp) | [ph5_hyperslab_by_chunk.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_hyperslab_by_chunk.c) | every rank writes one chunk | 4 |
| [ph5_hyperslab_by_col.cpp](ph5_hyperslab_by_col.cpp) | [ph5_hyperslab_by_col.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_hyperslab_by_col.c) | every rank writes every second column | 2 |
| [ph5_hyperslab_by_pattern.cpp](ph5_hyperslab_by_pattern.cpp) | [ph5_hyperslab_by_pattern.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_hyperslab_by_pattern.c) | every rank writes a strided pattern | 4 |
| [ph5_hyperslab_by_row.cpp](ph5_hyperslab_by_row.cpp) | [ph5_hyperslab_by_row.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5_hyperslab_by_row.c) | every rank writes a block of rows | 4 |
| [ph5example.cpp](ph5example.cpp) | [ph5example.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5PAR/ph5example.c) | independent and collective writes and reads, split communicator | 4 |

The parallel examples need *h5cpp* and HDF5 built with MPI.  They are run
with `mpirun`, e.g. `mpirun -n 4 ph5_dataset`; the third column is the
number of processes the C example is written for.  Common helpers are in
[h5ex_mpi_utils.hpp](h5ex_mpi_utils.hpp): `MPI_Init`/`MPI_Finalize`, a file
access property list with the MPI-IO driver and a dataset transfer property
list.  The collective metadata properties (`H5Pset_all_coll_metadata_ops`,
`H5Pset_coll_metadata_write`) are not wrapped by *h5cpp* yet and are set with
the C functions.

The verbose mode of `ph5example` (`-v`) prints the data, but not the
messages of the C example on the success of every C call.  `ph5_subfiling`
is not covered: *h5cpp* does not wrap the subfiling file driver, and the
Debian HDF5 packages are built without it.

## Differences to the C examples

* Objects are closed by their destructors, i.e. at the end of their scope,
  instead of by explicit calls.
* Data of two dimensional datasets are kept row by row in a `std::vector`.
* The datasets of the H5D examples are created with native 32-bit integers,
  which are `H5T_STD_I32LE` on little endian machines only.
* Memory datatypes of user defined types, e.g. enumerations, compound,
  array and variable-length types, are defined by datatype traits.
* Some features are not wrapped by *h5cpp* yet and use the C function with
  the identifier of the *h5cpp* object:
  * the blocks and the regular hyperslab of a selection
    (`H5Sget_select_hyper_blocklist`, `H5Sget_regular_hyperslab` in the
    virtual dataset examples),
  * data transform expressions (`H5Pset_data_transform` in
    `h5ex_d_transform`),
  * the storage type of a group (`H5Gget_info` in `h5ex_g_compact` and
    `h5ex_g_phase`),
  * null dataspaces (`H5Screate` in the attribute examples),
  * enumerations with a base type which is not native (`H5Tconvert` and
    `H5Tenum_insert` in `h5ex_t_enum`),
  * reclaiming the memory of variable-length fields of compound types
    (`H5Treclaim` in `h5ex_t_cmpd` and `h5ex_t_cpxcmpd`),
  * variable-length arrays in attributes, which are converted with the
    buffer trait by hand in `h5ex_t_vlenatt`.

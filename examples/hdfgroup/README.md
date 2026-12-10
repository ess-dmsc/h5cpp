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

## Datatypes (H5T)

| h5cpp | C API | topic |
|---|---|---|
| [h5ex_t_array.cpp](h5ex_t_array.cpp) | [h5ex_t_array.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_array.c) | array datatypes in a dataset |
| [h5ex_t_arrayatt.cpp](h5ex_t_arrayatt.cpp) | [h5ex_t_arrayatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_arrayatt.c) | array datatypes in an attribute |
| [h5ex_t_cmpd.cpp](h5ex_t_cmpd.cpp) | [h5ex_t_cmpd.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cmpd.c) | compound datatypes in a dataset |
| [h5ex_t_cmpdatt.cpp](h5ex_t_cmpdatt.cpp) | [h5ex_t_cmpdatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cmpdatt.c) | compound datatypes in an attribute |
| [h5ex_t_enum.cpp](h5ex_t_enum.cpp) | [h5ex_t_enum.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_enum.c) | enumerated datatypes in a dataset |
| [h5ex_t_enumatt.cpp](h5ex_t_enumatt.cpp) | [h5ex_t_enumatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_enumatt.c) | enumerated datatypes in an attribute |
| [h5ex_t_float.cpp](h5ex_t_float.cpp) | [h5ex_t_float.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_float.c) | floating point datatypes in a dataset |
| [h5ex_t_floatatt.cpp](h5ex_t_floatatt.cpp) | [h5ex_t_floatatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_floatatt.c) | floating point datatypes in an attribute |
| [h5ex_t_int.cpp](h5ex_t_int.cpp) | [h5ex_t_int.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_int.c) | integer datatypes in a dataset |
| [h5ex_t_intatt.cpp](h5ex_t_intatt.cpp) | [h5ex_t_intatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_intatt.c) | integer datatypes in an attribute |
| [h5ex_t_string.cpp](h5ex_t_string.cpp) | [h5ex_t_string.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_string.c) | fixed-length strings in a dataset |
| [h5ex_t_stringatt.cpp](h5ex_t_stringatt.cpp) | [h5ex_t_stringatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_stringatt.c) | fixed-length strings in an attribute |
| [h5ex_t_vlen.cpp](h5ex_t_vlen.cpp) | [h5ex_t_vlen.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlen.c) | variable-length datatypes in a dataset |
| [h5ex_t_vlenatt.cpp](h5ex_t_vlenatt.cpp) | [h5ex_t_vlenatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlenatt.c) | variable-length datatypes in an attribute |
| [h5ex_t_vlstring.cpp](h5ex_t_vlstring.cpp) | [h5ex_t_vlstring.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlstring.c) | variable-length strings in a dataset |
| [h5ex_t_vlstringatt.cpp](h5ex_t_vlstringatt.cpp) | [h5ex_t_vlstringatt.c](https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlstringatt.c) | variable-length strings in an attribute |

The other datatype examples of the HDF Group need features which *h5cpp*
does not wrap yet, so they are not covered: bitfields (`h5ex_t_bit`), opaque
datatypes (`h5ex_t_opaque`), committed datatypes (`h5ex_t_commit`),
datatype conversion (`h5ex_t_convert`), object and region references
(`h5ex_t_objref`, `h5ex_t_regref`) and the compound datatype with references
(`h5ex_t_cpxcmpd`).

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
  * data transform expressions (`H5Pset_data_transform` in
    `h5ex_d_transform`),
  * the storage type of a group (`H5Gget_info` in `h5ex_g_compact` and
    `h5ex_g_phase`),
  * null dataspaces (`H5Screate` in the attribute examples),
  * enumerations with a base type which is not native (`H5Tconvert` and
    `H5Tenum_insert` in `h5ex_t_enum`),
  * reclaiming the memory of variable-length fields of compound types
    (`H5Treclaim` in `h5ex_t_cmpd`),
  * variable-length arrays in attributes, which are converted with the
    buffer trait by hand in `h5ex_t_vlenatt`.
* `h5ex_d_sofloat` and `h5ex_d_soint` read the filters with
  `ExternalFilters::fill()`, because `Dataset::filters()` reads at most 16
  parameters of a filter and the Scale-Offset filter stores 20 (#743).

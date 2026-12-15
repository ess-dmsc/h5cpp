project('h5cpp-examples',['c','cpp'], default_options:'cpp_std=c++17')

h5cpp = dependency('h5cpp')

executable('basic_files', 'basic_files.cpp',
            dependencies: [h5cpp])

executable('enum_io', 'enum_io.cpp',
            dependencies: [h5cpp])

subdir('hdfgroup')
executable('point_selection', 'point_selection.cpp',
            dependencies: [h5cpp])

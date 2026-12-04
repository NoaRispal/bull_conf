project('portails4', 'c')

cc = meson.get_compiler('c')

portals4_headers = include_directories('include')

portals_lib = cc.find_library(
  'portals',
  dirs: meson.current_source_dir(),
  required: true,
)

portals_dep = declare_dependency(
  dependencies: portals_lib,
  include_directories: portals4_headers,
)

configure_file(
  input: 'libportals.so',
  output: 'libportals.so',
  copy: true,
)

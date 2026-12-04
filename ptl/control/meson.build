# Version distribution : bibliothèque fournie précompilée.
cc = meson.get_compiler('c')
ptlctf_prebuilt = cc.find_library(
  'ptlctf', 
  dirs: [meson.current_source_dir()],
)

ptlctf_lib_deps = declare_dependency(
  include_directories: include_directories('include'),
  dependencies: [ptlctf_prebuilt],
)

project(
  'ptl-ctf',
  'c',
  version: '0.0',
  default_options: [
    'warning_level=2',
    'werror=true',
  ],
)

portails4 = subproject('portails4', default_options: [ 'werror=false', 'warning_level=0' ])

portals_dep = portails4.get_variable('portals_dep')

add_project_arguments(
  '-Wdeclaration-after-statement',
  '-Wformat=2',
  '-Wimplicit-function-declaration',
  '-Wimplicit-int',
  '-Wincompatible-pointer-types',
  '-Wint-conversion',
  '-Wstrict-prototypes',
  language: 'c',
)

if get_option('solution')
  add_project_arguments('-DSOLUTION', language : 'c')
endif

subdir('ptl')

# Version distribution : le serveur est fourni précompilé.
fs = import('fs')

binary = configure_file(
  input: 'ptlctf-server',
  output: 'ptlctf-server',
  copy: true,
)

run_command(
  'patchelf',
  '--set-rpath', '$ORIGIN/../../subprojects/portails4',
  binary,
  check: true,
)

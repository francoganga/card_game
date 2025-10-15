cc = meson.get_compiler('c')

executable('game',
  ['main.c', 'game.c', 'cards.c', 'renderer.c'],
  dependencies : [dependency('raylib'), cc.find_library('m')],
  c_args : ['-std=gnu99', '-Wno-override-init']
)

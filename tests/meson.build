
# Unity is just a source + header, no need for dependency()
unity_src = files('../lib/unity/unity.c')

test_exe = executable('test_ui',
  ['test.c', unity_src],
  include_directories : include_directories('../lib/unity')
)

test('math tests', test_exe)

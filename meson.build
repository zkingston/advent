project(
  'advent',
  'c',
  version: '0.1',
  default_options: [
    'warning_level=3',
    'c_std=c2x',
    'optimization=3',
    'b_lto=true',
    'buildtype=release',
    # 'buildtype=debug',
  ],
)

fs = import('fs')
sh = find_program('sh')

c_args = [
  '-fsanitize-recover=all',
  '-march=native',
]

link_args = ['-fsanitize-recover=all']

cc = meson.get_compiler('c')
m_dep = cc.find_library('m', required : true)

foreach year : range(2015, 2100)
  ystr = year.to_string()
  if not fs.is_dir(ystr)
    continue
  endif

  foreach day : range(1, 26)
    dstr = day.to_string()

    script_filename = ystr + '/d' + dstr + '.c'
    if not fs.exists(script_filename)
      continue
    endif

    input_filename = meson.current_source_dir() + '/' + ystr + '/input/d' + dstr + '.txt'

    exe = executable(
      ystr + '_d' + dstr,
      script_filename,
      include_directories: ['include'],
      c_args: c_args + ['-DINPUT_FILENAME="' + input_filename + '"'],
      link_args: link_args,
      dependencies : m_dep
    )

    answer_filename = ystr + '/answer/d' + dstr + '.txt'
    if fs.exists(answer_filename)
      test(
        ystr + '_d' + dstr,
        sh,
        args: ['-c', 'out=$("$0") && printf "%s\\n" "$out" | diff -u "$1" -', exe, files(answer_filename)],
        suite: ystr,
        timeout: 300,
      )
    endif
  endforeach
endforeach

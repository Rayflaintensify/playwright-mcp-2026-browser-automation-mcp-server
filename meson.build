project('playwright_mcp_2026', 'c', version : '0.0.88', default_options : ['c_std=c11', 'warning_level=1'])

c = meson.get_compiler('c')
deps = [dependency('threads')]

executable('playwright_mcp_2026', 'bin/main.c', 'src/events.c', 'src/playlist.c', dependencies : deps, install : true)

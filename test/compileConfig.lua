local command =
	[[cd layout_config/compiler && ./compile_compiler ConfigCompiler.src && g++ -g -O0 ConfigCompiler.cpp -o ConfigCompiler && ./ConfigCompiler ../KeyLayout.conf && ./ConfigCopyPaster ../KeyLayout.cpp
]]

os.execute(command)

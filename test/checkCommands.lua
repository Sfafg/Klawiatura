local check_compile = [[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 .]]
local check_right =
	[[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 --build-property  "compiler.cpp.extra_flags=-DRIGHT_SIDE" tmp/]]

local success, _, exit_code = os.execute(check_compile)
if not success then
	return
end

success, _, exit_code =
	os.execute("mkdir -p tmp/ && find . -maxdepth 1 -type f -exec cp -a {} tmp/ \\; && mv tmp/test.ino tmp/tmp.ino")

if not success then
	print("Copying failed, exit code: " .. tostring(exit_code))
	return
end
os.execute(check_right)

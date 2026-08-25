local compile_left =
	[[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 -u -p /dev/ttyACM0 --output-dir .]]
local compile_right =
	[[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 --build-property  "compiler.cpp.extra_flags=-DRIGHT_SIDE" -u -p /dev/ttyACM1 tmp/]]

local success, _, exit_code =
	os.execute("mkdir -p tmp/ && find . -maxdepth 1 -type f -exec cp -a {} tmp/ \\; && mv tmp/test.ino tmp/tmp.ino")

if not success then
	print("Copying failed, exit code: " .. tostring(exit_code))
	return
end

os.execute(
	""
		.. "kitty sh -c '"
		.. compile_left
		.. " && arduino-cli monitor -p /dev/ttyACM0' & "
		.. "kitty sh -c 'sleep 2 && "
		.. compile_right
		.. " && arduino-cli monitor -p /dev/ttyACM1'"
)

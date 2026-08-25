local compile_left =
	[[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 -u -p /dev/ttyACM0 --output-dir .]]
local compile_right =
	[[arduino-cli compile -j 12 -q --fqbn adafruit:nrf52:feather52840 --build-property  "compiler.cpp.extra_flags=-DRIGHT_SIDE" -u -p /dev/ttyACM1 tmp/]]

local success, _, exit_code = os.execute("mkdir tmp/ && cp -a ./* tmp/")

if not success then
	print("Copying failed, exit code: " .. tostring(exit_code))
	return
end

success, _, exit_code = os.execute(compile_left .. " & " .. compile_right .. " & wait")
if not success then
	print("Compilation failed, exit code: " .. tostring(exit_code))
	return
end

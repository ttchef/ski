
local program = "ski"

local source = mbs.scan_dir("src", function(name)
  return string.sub(name, -2) == ".c"
end)

local target = mbs.create_executable("ski")

for _, v in ipairs(source) do
  target:add_source_file("src/" .. v, v)
end

target:add_option("std",      "c99")
target:add_option("w:all",    true)
target:add_option("w:extra",  true)
target:add_option("pedantic", true)
target:add_option("cc-flag", "-fsanitize=address")
target:add_option("cc-flag", "-g")
-- target:add_option("w:error",  true)
-- target:add_option("optimize", 2)

target:add_system_library("asan")
target:add_system_library("raylib")
target:add_system_library("m")



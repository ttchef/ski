
local program = "ski"

local source = mbs.scan_dir("src", function(name)
  return string.sub(name, -2) == ".c"
end)

local target = mbs.create_executable("ski")

for _, v in ipairs(source) do
  target:add_source_file("src/" .. v, v)
end

target:add_system_library("raylib")
target:add_system_library("m")

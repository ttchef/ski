
local cwd = mbs.getcwd()

-- Directories ------------
if (not mbs.path_exists(cwd .. "/build")) then
    mbs.mkdir("build")
end

if (not mbs.path_exists(cwd .. "/generated")) then
    mbs.mkdir("generated")
end
------------- 

-- Preproccessing ----------
if (mbs.is_file_newer_than_or_same_age(cwd .. "/generated", cwd .. "/build")) then
    local pre_target = mbs.create_executable("pre")
    pre_target:add_source_file("src/preprocess.c", "preprocess.c")

    pre_target:add_definition("GEN_DIR", "\"" .. cwd .. "/generated/\"")

    local pre_target_info = pre_target:info()
    local cmd = mbs.create_command_runner("preprocess", { pre_target_info.output_path, "Hello,", "world!", ":D" })
    cmd:after(pre_target)
end
---------------------

-- Application -----------
local source = mbs.scan_dir("src", function(name)
    if (name == "preprocess.c") then
      return false
    end
    return string.sub(name, -2) == ".c"end)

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

-- Clean -----------
local cmd_runner = mbs.create_command_runner(
    "clean",
    { "rm", "-r", "build", "generated" }
)

cmd_runner:no_auto()
-- 

-- include subprojects
includes("lib/commonlibsse", "extern/styyx-utils")

local MOD_NAME = "styyx-save-restrictions"
local MOD_VERSION = "3.1.0"
local MOD_DESC = "Limits where and when you can save"

-- set project constants
set_project(MOD_NAME)
set_version(MOD_VERSION)
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

-- set required xmake version
set_xmakever("2.8.2")

-- xmake rules
add_rules("mode.debug", "mode.releasedbg")
set_defaultmode("releasedbg")

-- commonlib options
set_config("commonlib_toml", true)
set_config("use-fui", true)
add_requires("magic_enum");

-- def plugin target
target(MOD_NAME)
    add_deps("styyx-util")
    add_packages("magic_enum")
    add_rules("commonlibsse.plugin", {
        name = MOD_NAME,
        author = "styyx",
        description = MOD_DESC
    })

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")



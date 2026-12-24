cmake_minimum_required(VERSION 3.20)
set(CMAKE_POLICY_DEFAULT_CMP0141 NEW)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT Embedded) # one debug database for 2,300 files would be a queue
set(CMAKE_C_FLAGS_RELWITHDEBINFO "" CACHE STRING "each target names its own options") # game_options says /Od
project(gpm2x VERSION 0.1.0 LANGUAGES C)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "gpm2x builds as a 32-bit program with Microsoft Visual C++ for now: pointers in the game are "
                        "32-bit integers. Use tools/build.py, or a compiler prompt for x86. See docs/ROADMAP.md.")
endif()
enable_language(ASM_MASM)

# The game: imported from gpm2-decomp. A file in src/port/functions/ replaces the imported file with the same name.
file(GLOB game_sources CONFIGURE_DEPENDS src/game/functions/*.c src/game/data/*.c)
file(GLOB port_sources CONFIGURE_DEPENDS src/port/functions/*.c)
foreach(source IN LISTS port_sources)
    get_filename_component(name "${source}" NAME)
    set(imported "${CMAKE_CURRENT_SOURCE_DIR}/src/game/functions/${name}")
    if(NOT EXISTS "${imported}")
        message(FATAL_ERROR "src/port/functions/${name} replaces nothing: there is no src/game/functions/${name}")
    endif()
    list(REMOVE_ITEM game_sources "${imported}")
endforeach()

# src/game/variables.asm holds these records in their place; see src/platform/main.c.
set_source_files_properties(src/game/data/season.c PROPERTIES COMPILE_DEFINITIONS
    "game_settings=game_settings_at_start;currency_choice=currency_choice_at_start")

# The original aligned the members of its structures to two bytes at most. Its tables and saved games depend on it.
# The headers of Windows check for the usual packing. The original gave Windows structures packed like this as well.
set(packing /Zp2 /DWINDOWS_IGNORE_PACKING_MISMATCH)

set(game_options ${packing}
    # The original did its arithmetic on the x87 unit and was not optimised. Keep both until tests can tell the difference.
    /Od /arch:IA32 /fp:precise /GS- /W3
    # Shifts and sums without parentheses, and other marks of old C that say nothing about a mistake.
    /wd4028 /wd4087 /wd4142 /wd4146 /wd4276 /wd4554
    # A local that is read before it is set (4700) and a missing return value (4715, 4716) worked by luck in 1996.
    # Such a function gets a replacement in src/port/functions/ that says what is meant.
    /we4700 /we4715 /we4716
    # Every function has a file of its own that declares what it calls the way the 1994 compiler accepted it.
    /FI${CMAKE_CURRENT_SOURCE_DIR}/src/platform/compat.h)

add_library(game OBJECT ${game_sources} ${port_sources} src/game/variables.asm src/game/callbacks.c)
target_include_directories(game PRIVATE src/game/include)
target_compile_definitions(game PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
target_compile_options(game PRIVATE $<$<COMPILE_LANGUAGE:C>:${game_options}>)

file(GLOB platform_sources CONFIGURE_DEPENDS src/platform/*.c)
add_executable(gpm2x WIN32 ${platform_sources} $<TARGET_OBJECTS:game>)
target_link_libraries(gpm2x PRIVATE user32 gdi32 winmm comdlg32 shell32 kernel32 legacy_stdio_definitions)
# The game writes into some of its texts. The 1997 compiler kept them among the variables, so make them writable here.
target_link_options(gpm2x PRIVATE /SAFESEH:NO /SECTION:.rdata,RW /MAP)
set_target_properties(gpm2x PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

enable_testing()
add_executable(platform_test tests/platform_test.c src/platform/runtime.c src/platform/screen.c src/platform/wing.c)
target_include_directories(platform_test PRIVATE src/platform)
target_link_libraries(platform_test PRIVATE user32 gdi32)
add_test(NAME platform COMMAND platform_test)
add_executable(layout_test tests/layout_test.c src/game/variables.asm)
target_include_directories(layout_test PRIVATE src/game/include)
target_compile_options(layout_test PRIVATE ${packing})
target_link_options(layout_test PRIVATE /SAFESEH:NO)
add_test(NAME layout COMMAND layout_test)
add_library(tested_functions OBJECT src/port/functions/set_system_colours.c)
target_compile_options(tested_functions PRIVATE ${game_options})
add_executable(functions_test tests/functions_test.c src/platform/screen.c $<TARGET_OBJECTS:tested_functions>)
target_link_libraries(functions_test PRIVATE user32 gdi32)
add_test(NAME functions COMMAND functions_test)
find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(NAME import COMMAND ${Python3_EXECUTABLE} -m unittest discover -s ${CMAKE_CURRENT_SOURCE_DIR}/tests)

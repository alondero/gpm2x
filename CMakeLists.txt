cmake_minimum_required(VERSION 3.20)
set(CMAKE_POLICY_DEFAULT_CMP0141 NEW)
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT Embedded) # one debug database for 2,300 files would be a queue
project(gpm2x VERSION 0.1.0 LANGUAGES C)
# Each target names its own options: game_options says /Od, and an /O2 before it gives warning D9025 for every file.
# These are plain variables, because a value in the cache of an older build folder would win over a new one there.
set(CMAKE_C_FLAGS_RELWITHDEBINFO "")
set(CMAKE_C_FLAGS_RELEASE "")
set(CMAKE_C_FLAGS_MINSIZEREL "")

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4 OR NOT (MSVC OR (MINGW AND CMAKE_C_COMPILER_ID STREQUAL "Clang")))
    message(FATAL_ERROR "gpm2x builds as a 32-bit Windows program, with Microsoft Visual C++ or with Clang and MinGW: "
                        "pointers in the game are 32-bit integers. Use tools/build.py. See docs/ROADMAP.md.")
endif()
find_package(Python3 COMPONENTS Interpreter REQUIRED)
if(MSVC)
    enable_language(ASM_MASM)
    set(variables src/game/variables.asm)
else()
    enable_language(ASM)
    set(variables ${CMAKE_BINARY_DIR}/variables.s)
    add_custom_command(OUTPUT ${variables}
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/gnu_variables.py
                ${CMAKE_CURRENT_SOURCE_DIR}/src/game/variables.asm ${variables}
        DEPENDS src/game/variables.asm tools/gnu_variables.py)
endif()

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

# Beside the replacements, src/port/ has parts of the game that the original did not have.
file(GLOB added_sources CONFIGURE_DEPENDS src/port/*.c)
list(APPEND port_sources ${added_sources})

# src/game/variables.asm holds these records in their place; see src/platform/main.c.
set_source_files_properties(src/game/data/season.c PROPERTIES COMPILE_DEFINITIONS
    "game_settings=game_settings_at_start;currency_choice=currency_choice_at_start")

# The original aligned the members of its structures to two bytes at most. Its tables and saved games depend on it.
# The headers of Windows check for the usual packing. The original gave Windows structures packed like this as well.
if(MSVC)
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
    set(plain_layout /SAFESEH:NO)
    # The game writes into some of its texts. The 1994 compiler kept them among the variables, so make them writable here.
    set(program_layout /SAFESEH:NO /SECTION:.rdata,RW)
    set(program_map /MAP)
else()
    # The same choices for Clang.
    set(packing -fpack-struct=2)
    set(game_options ${packing}
        -O0 -march=pentium -mno-sse -mfpmath=387 -std=gnu89 -fms-extensions -fno-strict-aliasing -fno-builtin -fcommon
        -w -Wno-error=int-conversion -Wno-error=incompatible-function-pointer-types -Wno-error=implicit-function-declaration
        -Werror=uninitialized -Werror=return-type
        "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/compat.h")
    set(plain_layout "")
    set(program_layout "SHELL:-Xlinker --Xlink=/section:.rdata,RW")
    set(program_map "LINKER:-Map=${CMAKE_BINARY_DIR}/gpm2x.map")
endif()

add_library(game OBJECT ${game_sources} ${port_sources} ${variables} src/game/callbacks.c)
target_include_directories(game PRIVATE src/game/include)
target_compile_definitions(game PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
target_compile_options(game PRIVATE $<$<COMPILE_LANGUAGE:C>:${game_options}>)

file(GLOB platform_sources CONFIGURE_DEPENDS src/platform/*.c)
add_library(platform OBJECT ${platform_sources})
target_compile_options(platform PRIVATE $<IF:$<BOOL:${MSVC}>,/O2,-O2>) # it draws every frame
if(NOT MSVC)
    target_compile_options(platform PRIVATE -fms-extensions) # for the linker names in src/platform/clang.c
endif()
# The modern career. It has no header of Windows or of the game in it, so tests/test_modern.py can build it for 64 bits too.
file(GLOB modern_sources CONFIGURE_DEPENDS src/modern/*.c)
add_library(modern OBJECT ${modern_sources})
target_compile_definitions(modern PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
target_compile_options(modern PRIVATE $<IF:$<BOOL:${MSVC}>,/O2,-O2>)
set(windows_libraries ws2_32 user32 gdi32 winmm comdlg32 shell32 kernel32 $<$<BOOL:${MSVC}>:legacy_stdio_definitions>)
add_executable(gpm2x WIN32 $<TARGET_OBJECTS:platform> $<TARGET_OBJECTS:game> $<TARGET_OBJECTS:modern>)
target_link_libraries(gpm2x PRIVATE ${windows_libraries})
target_link_options(gpm2x PRIVATE ${program_layout} ${program_map})
set_target_properties(gpm2x PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

enable_testing()
add_executable(platform_test tests/platform_test.c src/platform/runtime.c src/platform/screen.c src/platform/wing.c
    src/platform/view.c src/platform/hud.c src/platform/messages.c src/platform/card.c src/platform/dialogs.c
    src/platform/settings_page.c src/platform/options_page.c src/platform/icons.c src/platform/icon_pictures.c src/platform/options.c src/platform/paint.c src/platform/audio.c src/platform/mods.c
    src/platform/image.c src/platform/network.c src/platform/folder.c src/port/race_pace.c)
target_include_directories(platform_test PRIVATE src/platform)
target_link_libraries(platform_test PRIVATE ws2_32 user32 gdi32 winmm comdlg32)
add_test(NAME platform COMMAND platform_test)
foreach(part sharp smooth)
    add_test(NAME platform_${part} COMMAND platform_test ${part})
    set_tests_properties(platform_${part} PROPERTIES ENVIRONMENT "GPM2X_INI=${CMAKE_CURRENT_BINARY_DIR}/platform_${part}.ini")
endforeach()
add_executable(icons_test tests/icons_test.c src/platform/icons.c src/platform/icon_pictures.c)
target_include_directories(icons_test PRIVATE src/platform)
target_compile_definitions(icons_test PRIVATE _CRT_SECURE_NO_WARNINGS)
add_test(NAME icons COMMAND icons_test)
add_executable(layout_test tests/layout_test.c ${variables})
target_include_directories(layout_test PRIVATE src/game/include)
target_compile_options(layout_test PRIVATE ${packing})
target_link_options(layout_test PRIVATE ${plain_layout})
add_test(NAME layout COMMAND layout_test)
add_library(tested_functions OBJECT src/port/functions/set_system_colours.c)
target_compile_options(tested_functions PRIVATE ${game_options})
add_executable(functions_test tests/functions_test.c src/platform/screen.c $<TARGET_OBJECTS:tested_functions>)
target_link_libraries(functions_test PRIVATE user32 gdi32)
add_test(NAME functions COMMAND functions_test)
# The whole game, started by a test instead of WinMain.
add_executable(modern_test tests/modern_test.c $<TARGET_OBJECTS:modern>)
target_compile_definitions(modern_test PRIVATE _CRT_SECURE_NO_WARNINGS)
add_test(NAME modern COMMAND modern_test)
add_executable(game_test tests/game_test.c $<TARGET_OBJECTS:platform> $<TARGET_OBJECTS:game> $<TARGET_OBJECTS:modern>)
target_include_directories(game_test PRIVATE src/game/include)
target_compile_definitions(game_test PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_options(game_test PRIVATE ${packing})
target_link_libraries(game_test PRIVATE ${windows_libraries})
target_link_options(game_test PRIVATE ${program_layout})
foreach(part functions save race career modern livery)
    add_test(NAME game_${part} COMMAND game_test ${part})
    set_tests_properties(game_${part} PROPERTIES TIMEOUT 60) # a message box waits for ever
endforeach()
# Both open windows of the game, and only one window of the desktop is in front.
set_tests_properties(platform game_functions PROPERTIES RESOURCE_LOCK desktop)
add_test(NAME import COMMAND ${Python3_EXECUTABLE} -m unittest discover -s ${CMAKE_CURRENT_SOURCE_DIR}/tests)

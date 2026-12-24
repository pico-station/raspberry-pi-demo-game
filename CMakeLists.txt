cmake_minimum_required(VERSION 3.13)
option(BUILD_PC "Build for desktop" OFF)

if (NOT BUILD_PC)
    set(CMAKE_SYSTEM_NAME Generic)
    set(CMAKE_SYSTEM_PROCESSOR arm)
    set(CMAKE_C_COMPILER arm-none-eabi-gcc)
    set(CMAKE_OBJCOPY arm-none-eabi-objcopy)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
project(game C)

if (BUILD_PC)
    add_library(game SHARED main.c)
    set_target_properties(game PROPERTIES PREFIX "")
    target_compile_definitions(game PRIVATE BUILD_PC)
    target_compile_options(game PRIVATE -Wall)
else()
    set(CPU_FLAGS -mcpu=cortex-m33 -mthumb)
    set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/game.ld)

    add_executable(game main.c)
    set_target_properties(game PROPERTIES
            SUFFIX ".elf"
            LINK_DEPENDS ${LINKER_SCRIPT})

    target_compile_options(game PRIVATE
            ${CPU_FLAGS}
            -Os -Wall -ffreestanding
            -ffunction-sections -fdata-sections
            -fno-tree-loop-distribute-patterns
            -fno-unwind-tables -fno-asynchronous-unwind-tables)

    target_link_options(game PRIVATE
            ${CPU_FLAGS}
            -nostdlib -nostartfiles
            -T${LINKER_SCRIPT}
            -Wl,--gc-sections
            -Wl,-Map=game.map)

    target_link_libraries(game PRIVATE gcc)

    add_custom_command(TARGET game POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:game> $<TARGET_FILE_DIR:game>/game.bin
            BYPRODUCTS ${CMAKE_CURRENT_BINARY_DIR}/game.bin
            COMMENT "Creating game.bin")
endif()

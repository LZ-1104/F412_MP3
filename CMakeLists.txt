cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME F412_MP3)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# FreeRTOS config
set(FREERTOS_PORT GCC_ARM_CM4F CACHE STRING "FreeRTOS port for Cortex-M4 with FPU")
set(FREERTOS_HEAP 4 CACHE STRING "FreeRTOS heap implementation")

add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM
    INTERFACE
        Core/Inc) # Directory containing FreeRTOSConfig.h

target_compile_definitions(freertos_config
    INTERFACE
        projCOVERAGE_TEST=0)

add_subdirectory(Middlewares/Third_Party/FreeRTOS-Kernel)

# Add LVGL library
add_subdirectory(LVGL/lvgl)
target_link_libraries(lvgl PRIVATE freertos_kernel freertos_config FatFs)


# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)


# Add sources to executable
file(GLOB_RECURSE BSP_SOURCES "BSP/Src/*.c")
file(GLOB_RECURSE APP_SOURCES "Application/Src/*.c")
# 批量增加源文件时，要先使用file(GLOB_RECURSE)命令获取文件列表，
#然后再将列表添加到target_sources中。
#直接在target_sources中使用GLOB会导致CMake无法正确跟踪文件的变化，从而无法触发重新构建。

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    ${BSP_SOURCES}
    ${APP_SOURCES}
    ${CMAKE_SOURCE_DIR}/Middlewares/Log/log.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    BSP/Inc
    Application/Inc
    Middlewares/Log
    Middlewares/Status
    "LVGL/lvgl"
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
    lvgl
    freertos_kernel
    freertos_config
    # Add user defined libraries
)

# Export firmware images after linking
set(FIRMWARE_ELF $<TARGET_FILE:${CMAKE_PROJECT_NAME}>)
set(FIRMWARE_HEX ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.hex)
set(FIRMWARE_BIN ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.bin)

add_custom_command(
    TARGET ${CMAKE_PROJECT_NAME}
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${FIRMWARE_ELF} ${FIRMWARE_HEX}
    COMMAND ${CMAKE_OBJCOPY} -O binary ${FIRMWARE_ELF} ${FIRMWARE_BIN}
    COMMENT "Generating ${CMAKE_PROJECT_NAME}.hex and ${CMAKE_PROJECT_NAME}.bin"
)

# # Flash task (default: OpenOCD + ST-Link)
# # Compatibility: if old cache still keeps FLASH_TOOL=st-flash, migrate to OpenOCD.
# if(DEFINED FLASH_TOOL AND FLASH_TOOL STREQUAL "st-flash")
#     set(FLASH_TOOL "openocd" CACHE STRING "Legacy flash utility command" FORCE)
# endif()

# set(OPENOCD_COMMAND "openocd" CACHE STRING "OpenOCD executable command")
# set(OPENOCD_INTERFACE_CFG "interface/stlink.cfg" CACHE STRING "OpenOCD interface config" FORCE)
# set(OPENOCD_TARGET_CFG "target/stm32f4x.cfg" CACHE STRING "OpenOCD target config" FORCE)
# set(OPENOCD_PROGRAM_ARGS "program ${FIRMWARE_ELF} verify reset exit" CACHE STRING "OpenOCD program command")

# add_custom_target(flash
#     COMMAND ${OPENOCD_COMMAND}
#             -f ${OPENOCD_INTERFACE_CFG}
#             -f ${OPENOCD_TARGET_CFG}
#             -c ${OPENOCD_PROGRAM_ARGS}
#     DEPENDS ${CMAKE_PROJECT_NAME}
#     WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
#     COMMENT "Flashing ${FIRMWARE_ELF} using OpenOCD"
# )

# Flash task (default: OpenOCD + DAPLink/CMSIS-DAP)
# Compatibility: if old cache still keeps FLASH_TOOL=st-flash, migrate to OpenOCD.
if(DEFINED FLASH_TOOL AND FLASH_TOOL STREQUAL "st-flash")
    set(FLASH_TOOL "openocd" CACHE STRING "Legacy flash utility command" FORCE)
endif()

set(OPENOCD_COMMAND "openocd" CACHE STRING "OpenOCD executable command")
set(OPENOCD_INTERFACE_CFG "interface/cmsis-dap.cfg" CACHE STRING "OpenOCD interface config")
set(OPENOCD_TARGET_CFG "target/stm32f4x.cfg" CACHE STRING "OpenOCD target config")
set(OPENOCD_PROGRAM_ARGS "program ${FIRMWARE_ELF} verify reset exit" CACHE STRING "OpenOCD program command")

add_custom_target(flash
    COMMAND ${OPENOCD_COMMAND}
            -f ${OPENOCD_INTERFACE_CFG}
            -f ${OPENOCD_TARGET_CFG}
            -c ${OPENOCD_PROGRAM_ARGS}
    DEPENDS ${CMAKE_PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Flashing ${FIRMWARE_ELF} using OpenOCD"
)

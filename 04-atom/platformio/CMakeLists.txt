# atom-gif-wamr -- run the shared gifdec WASM on the ESP32 via WAMR.
cmake_minimum_required(VERSION 3.16)

# WAMR's ESP-IDF component defaults WAMR_BUILD_LIBC_WASI to ON when the CMake
# variable is undefined. Force it off because this reactor has zero WASI imports
# and ESP-IDF 6 lacks the POSIX stat/fstatat surface used by espidf_file.c.
set(WAMR_BUILD_LIBC_WASI 0 CACHE BOOL "Disable WAMR WASI libc" FORCE)
set(WAMR_BUILD_LIBC_UVWASI 0 CACHE BOOL "Disable WAMR uvwasi libc" FORCE)
set(WAMR_BUILD_LIB_WASI_THREADS 0 CACHE BOOL "Disable WAMR WASI threads" FORCE)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(atom_gif_wamr)

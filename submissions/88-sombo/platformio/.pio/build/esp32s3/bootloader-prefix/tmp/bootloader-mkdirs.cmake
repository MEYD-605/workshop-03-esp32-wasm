# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/root/.no10-home/.platformio/packages/framework-espidf@src-cc4312567577e9ab9549a6c2b0e13958/components/bootloader/subproject")
  file(MAKE_DIRECTORY "/root/.no10-home/.platformio/packages/framework-espidf@src-cc4312567577e9ab9549a6c2b0e13958/components/bootloader/subproject")
endif()
file(MAKE_DIRECTORY
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader"
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix"
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/tmp"
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/src/bootloader-stamp"
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/src"
  "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/root/Code/github.com/MEYD-605/workshop-03-esp32-wasm/submissions/88-sombo/platformio/.pio/build/esp32s3/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()

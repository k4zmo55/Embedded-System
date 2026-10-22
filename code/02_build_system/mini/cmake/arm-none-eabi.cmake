# arm-none-eabi.cmake — toolchain dosyası (Bölüm 2).
# CMake'e "bu proje bilgisayar için değil, işletim sistemsiz ARM için derlenecek" der.
#
#   cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake

set(CMAKE_SYSTEM_NAME      Generic)     # işletim sistemi yok (bare-metal)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY    arm-none-eabi-objcopy)
set(CMAKE_SIZE       arm-none-eabi-size)

# CMake derleyiciyi küçük bir test programıyla dener. Bizim startup ve linker
# dosyamız olmadan program bağlanamayacağı için denemeyi kütüphane olarak yaptır.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

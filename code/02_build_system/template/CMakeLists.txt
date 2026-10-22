# Proje şablonu — Bölüm 2. Makefile ile aynı işi CMake ile yapar.
#
#   cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake   (bir kez: yapılandır)
#   cmake --build build                                             (derle)
#   cmake --build build --target flash                              (karta yükle)

cmake_minimum_required(VERSION 3.21)
project(blink C)

# ---- projeye göre değişenler -------------------------------------------------
add_executable(blink
    src/main.c
    src/led.c
    startup.c
)
target_include_directories(blink PRIVATE inc)
set(LDSCRIPT ${CMAKE_SOURCE_DIR}/linker.ld)

# ---- bayraklar (Makefile'daki CFLAGS ve LDFLAGS) --------------------------------
set(CPU -mcpu=cortex-m4 -mthumb)
target_compile_options(blink PRIVATE ${CPU} -O0 -g -Wall -Wextra -ffreestanding)
target_link_options(blink PRIVATE ${CPU} -nostdlib -T ${LDSCRIPT}
                    -Wl,-Map=${CMAKE_BINARY_DIR}/blink.map)

set_target_properties(blink PROPERTIES
    SUFFIX ".elf"                       # çıktı: blink.elf
    LINK_DEPENDS ${LDSCRIPT})           # linker.ld değişirse yeniden bağla

# ---- derlemeden sonra: .bin üret ve boyutu yaz ----------------------------------
add_custom_command(TARGET blink POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:blink> blink.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:blink>)

# ---- cmake --build build --target flash ------------------------------------------
add_custom_target(flash
    COMMAND openocd -f board/stm32f4discovery.cfg
            -c "program $<TARGET_FILE:blink> verify reset exit"
    DEPENDS blink)

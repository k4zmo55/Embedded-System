# button — Bölüm 2 mini proje. Proje şablonundan (../template) kuruldu.
#
#   cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake
#   cmake --build build
#   cmake --build build --target flash

cmake_minimum_required(VERSION 3.21)
project(button C)

# ---- projeye göre değişenler -------------------------------------------------
add_executable(button
    src/main.c
    src/led.c
    src/button.c
    startup.c
)
target_include_directories(button PRIVATE inc)
set(LDSCRIPT ${CMAKE_SOURCE_DIR}/linker.ld)

# ---- bayraklar (Makefile'daki CFLAGS ve LDFLAGS) --------------------------------
set(CPU -mcpu=cortex-m4 -mthumb)
target_compile_options(button PRIVATE ${CPU} -O0 -g -Wall -Wextra -ffreestanding)
target_link_options(button PRIVATE ${CPU} -nostdlib -T ${LDSCRIPT}
                    -Wl,-Map=${CMAKE_BINARY_DIR}/button.map)

set_target_properties(button PROPERTIES
    SUFFIX ".elf"
    LINK_DEPENDS ${LDSCRIPT})

# ---- derlemeden sonra: .bin üret ve boyutu yaz ----------------------------------
add_custom_command(TARGET button POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:button> button.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:button>)

# ---- cmake --build build --target flash ------------------------------------------
add_custom_target(flash
    COMMAND openocd -f board/stm32f4discovery.cfg
            -c "program $<TARGET_FILE:button> verify reset exit"
    DEPENDS button)

/*
 * main.c — Bölüm 12: derleme aşamalarını adım adım izlemek için küçük program.
 *
 *   make stages    main.i (önişleme), main.s (derleme), main.o (assembly)
 *   make           util.o ile bağlayıp prog.elf, prog.bin, prog.hex üretir
 */
#include "util.h"

volatile uint32_t g_result;     /* .bss: sonucu GDB ile görmek için */

int main(void)
{
    g_result = scale(14u);      /* scale() başka dosyada: adresi bağlamada belli olur */
    for (;;) {
    }
}

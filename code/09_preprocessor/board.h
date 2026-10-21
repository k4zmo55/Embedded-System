/*
 * board.h — Kart seçimi örneği (Bölüm 9.1, 9.5). Derlerken -DBOARD_xxx verilir.
 */
#ifndef BOARD_H
#define BOARD_H

#if defined(BOARD_DISCOVERY)
#define CPU_HZ        16000000u          /* reset sonrası HSI */
#define BOARD_NAME    "STM32F4DISCOVERY"
#elif defined(BOARD_NUCLEO)
#define CPU_HZ        16000000u
#define BOARD_NAME    "NUCLEO-F401RE"
#else
#error "Kart seçilmedi: -DBOARD_DISCOVERY veya -DBOARD_NUCLEO ile derle"
#endif

#ifndef DEBUG_BUILD
#define DEBUG_BUILD   0
#endif

#endif /* BOARD_H */

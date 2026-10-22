/*
 * pll_search.c — Lab 14.2 çözümü: istenen SYSCLK için geçerli PLL ayarlarını bulur (host).
 *
 * RM0090 7.3.2'deki kurallar:
 *   2 <= M <= 63      VCO girişi 1..2 MHz (2 MHz önerilir: daha az jitter)
 *   50 <= N <= 432    VCO çıkışı 100..432 MHz
 *   P = 2, 4, 6, 8    SYSCLK = VCO / P, en çok 168 MHz
 *   2 <= Q <= 15      USB için VCO / Q tam olarak 48 MHz
 *
 *   make pll_search
 *   ./pll_search 8 168        (giriş MHz, hedef MHz)
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "kullanım: %s <giriş MHz> <hedef SYSCLK MHz>\n", argv[0]);
        return 1;
    }
    const unsigned in_khz  = (unsigned)(atof(argv[1]) * 1000.0);
    const unsigned out_khz = (unsigned)(atof(argv[2]) * 1000.0);
    int found = 0;

    printf("  M    N  P   Q   VCO giriş   VCO çıkış   SYSCLK   USB\n");
    for (unsigned m = 2; m <= 63; m++) {
        if (in_khz % m != 0) {
            continue;                                   /* tam bölünmeyen girişi atla */
        }
        unsigned vin = in_khz / m;                      /* kHz */
        if (vin < 1000 || vin > 2000) {
            continue;
        }
        for (unsigned p = 2; p <= 8; p += 2) {
            unsigned vco = out_khz * p;                 /* SYSCLK = VCO / P */
            if (vco < 100000 || vco > 432000 || vco % vin != 0) {
                continue;
            }
            unsigned n = vco / vin;
            if (n < 50 || n > 432) {
                continue;
            }
            for (unsigned q = 2; q <= 15; q++) {
                if (vco == 48000u * q) {                /* USB tam 48 MHz */
                    printf("%3u  %3u  %u  %2u   %5.2f MHz  %6.1f MHz  %5.1f   48.0%s\n",
                           m, n, p, q, vin / 1000.0, vco / 1000.0, out_khz / 1000.0,
                           vin == 2000 ? "  <-- önerilen" : "");
                    found++;
                }
            }
        }
    }
    if (!found) {
        printf("USB için 48 MHz veren ayar yok.\n");
    }
    return 0;
}

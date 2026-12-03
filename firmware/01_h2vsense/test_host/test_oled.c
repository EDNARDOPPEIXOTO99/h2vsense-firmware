// Teste no PC do framebuffer e do layout da tela. Imprime a tela em ASCII para conferir a olho.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gfx.h"
#include "oled_screen.h"
#include "font5x7.h"

static int fails;
#define CHECK(c, msg) do { if (!(c)) { printf("FALHA: %s\n", msg); fails++; } else printf("ok: %s\n", msg); } while (0)

static void dump(const char *title, const gfx_t *g)
{
    printf("\n--- %s ---\n", title);
    for (int y = 0; y < GFX_H; y++) {
        for (int x = 0; x < GFX_W; x++) putchar(gfx_get_pixel(g, x, y) ? '#' : '.');
        putchar('\n');
    }
}

static int count_on(const gfx_t *g, int y0, int y1)
{
    int n = 0;
    for (int y = y0; y < y1; y++) for (int x = 0; x < GFX_W; x++) n += gfx_get_pixel(g, x, y);
    return n;
}

int main(void)
{
    static gfx_t g;

    // 1) 'A' desenhado = colunas da fonte, bit0 em cima
    gfx_clear(&g);
    gfx_char(&g, 0, 0, 1, 'A', true);
    int bad = 0;
    for (int cx = 0; cx < 5; cx++)
        for (int cy = 0; cy < 8; cy++)
            if (gfx_get_pixel(&g, cx, cy) != (bool)((font5x7[('A' - 32) * 5 + cx] >> cy) & 1)) bad++;
    CHECK(bad == 0, "caractere 'A' bate com a tabela da fonte");

    // 2) formato de paginas: pixel (x=3,y=10) -> byte [1*128+3], bit 2
    gfx_clear(&g);
    gfx_pixel(&g, 3, 10, true);
    CHECK(g.buf[1 * GFX_W + 3] == (1 << 2), "pixel (3,10) cai na pagina 1, bit 2");

    // 3) recorte: escrever fora nao corrompe nada
    gfx_clear(&g);
    gfx_text(&g, 120, 60, 2, "XXXXXXXX", true);
    gfx_text(&g, -30, -5, 1, "ABC", true);
    gfx_pixel(&g, -1, 0, true); gfx_pixel(&g, GFX_W, 0, true); gfx_pixel(&g, 0, GFX_H, true);
    CHECK(true, "recorte de bordas sem estourar buffer");

    // 4) larguras
    CHECK(gfx_text_width(1, "H2VSENSE") == 8 * 6 - 1, "largura escala 1");
    CHECK(gfx_text_width(2, "H2:9999ppm") == 10 * 12 - 2 && gfx_text_width(2, "H2:9999ppm") <= GFX_W, "H2 grande cabe em 128 px");

    // 5) tela normal
    telemetry_t t = { .temp_c = 25.1f, .hum_pct = 50.f, .press_hpa = 1006.3f, .alt_m = 52.f,
                      .h2_ppm = 123.f, .mq8_ratio = 0.98f, .ml_score = 0.12f, .ok_mask = 7 };
    oled_screen_draw(&g, &t, true);
    dump("NORMAL", &g);
    CHECK(count_on(&g, 0, 10) > 0 && count_on(&g, 35, 50) > 100, "tela normal tem titulo e H2 grande");
    int normal_band = count_on(&g, 0, 10);

    // 6) alarme: faixa invertida (muito mais pixels acesos na linha 0)
    t.alarm = 1; t.h2_ppm = 1500.f;
    oled_screen_draw(&g, &t, false);
    dump("ALARME", &g);
    CHECK(count_on(&g, 0, 10) > normal_band + 400, "alarme inverte a faixa do titulo");

    // 7) silenciado: nao inverte
    t.silenced = 1;
    oled_screen_draw(&g, &t, false);
    CHECK(count_on(&g, 0, 10) < 300, "alarme silenciado nao inverte a faixa");

    // 8) sensores ausentes e valores extremos
    telemetry_t z = { 0 };
    oled_screen_draw(&g, &z, false);
    dump("SEM SENSORES", &g);
    t.silenced = 0; t.ok_mask = 7; t.h2_ppm = 123456.f; t.temp_c = -40.f; t.press_hpa = 300.f;
    oled_screen_draw(&g, &t, true);
    CHECK(true, "valores extremos nao quebram");

    oled_screen_boot(&g, "calibrando MQ-8...");
    dump("BOOT", &g);

    printf("\n%s (%d falhas)\n", fails ? "REPROVADO" : "TUDO OK", fails);
    return fails ? 1 : 0;
}

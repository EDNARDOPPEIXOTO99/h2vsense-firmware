#include "oled_screen.h"
#include <stdio.h>

void oled_screen_boot(gfx_t *g, const char *l2)
{
    gfx_clear(g);
    gfx_text(g, 16, 14, 2, "H2VSENSE", true);
    gfx_text(g, 10, 36, 1, "Peixoto Energy", true);
    if (l2) gfx_text(g, 10, 50, 1, l2, true);
}

void oled_screen_draw(gfx_t *g, const telemetry_t *t, bool net_ok)
{
    char l[32];
    const bool aht = t->ok_mask & 1, bmp = t->ok_mask & 2, mq = t->ok_mask & 4;
    gfx_clear(g);

    // Linha 0: nome + estado. Alarme ativo e nao silenciado = faixa invertida.
    const char *st = !t->alarm ? "NORMAL" : t->silenced ? "SILENC." : "ALARME";
    const bool band = t->alarm && !t->silenced;
    if (band) gfx_fill_rect(g, 0, 0, GFX_W, 10, true);
    gfx_text(g, 2, 1, 1, "H2VSENSE", !band);
    gfx_text(g, GFX_W - 2 - gfx_text_width(1, st), 1, 1, st, !band);

    // Linhas 1 e 2: ambiente (campo sem leitura valida mostra "--")
    if (aht) snprintf(l, sizeof l, "T:%.1fC UR:%.0f%%", t->temp_c, t->hum_pct);
    else     snprintf(l, sizeof l, "T:--C UR:--%%");
    gfx_text(g, 0, 13, 1, l, true);

    if (bmp) snprintf(l, sizeof l, "P:%.0fhPa Alt:%.0fm", t->press_hpa, t->alt_m);
    else     snprintf(l, sizeof l, "P:--hPa Alt:--m");
    gfx_text(g, 0, 24, 1, l, true);

    // Linha 3: H2 em fonte grande (limita a 4 digitos para caber em 128 px)
    if (mq) {
        float v = t->h2_ppm; if (v > 9999.f) v = 9999.f; if (v < 0.f) v = 0.f;
        snprintf(l, sizeof l, "H2:%.0fppm", v);
    } else {
        snprintf(l, sizeof l, "H2:----ppm");
    }
    gfx_text(g, 0, 35, 2, l, true);

    // Linha 4: honestidade sobre o ppm (EST = curva generica) + razao Rs/R0 + ML + MQTT
    snprintf(l, sizeof l, "%s R:%.2f ML:%.2f", t->h2_calibrated ? "CAL" : "EST", mq ? t->mq8_ratio : 0.f, t->ml_score);
    gfx_text(g, 0, 55, 1, l, true);
    gfx_text(g, GFX_W - 6, 55, 1, net_ok ? "M" : ".", true);
}

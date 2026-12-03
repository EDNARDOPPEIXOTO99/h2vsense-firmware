#include "gfx.h"
#include <string.h>
#include "font5x7.h"

void gfx_clear(gfx_t *g) { memset(g->buf, 0, sizeof(g->buf)); }

void gfx_pixel(gfx_t *g, int x, int y, bool on)
{
    if (x < 0 || x >= GFX_W || y < 0 || y >= GFX_H) return;   // recorte: nunca escreve fora do buffer
    uint8_t *p = &g->buf[(y >> 3) * GFX_W + x];
    if (on) *p |= (uint8_t)(1u << (y & 7));
    else    *p &= (uint8_t)~(1u << (y & 7));
}

bool gfx_get_pixel(const gfx_t *g, int x, int y)
{
    if (x < 0 || x >= GFX_W || y < 0 || y >= GFX_H) return false;
    return (g->buf[(y >> 3) * GFX_W + x] >> (y & 7)) & 1;
}

void gfx_fill_rect(gfx_t *g, int x, int y, int w, int h, bool on)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) gfx_pixel(g, x + i, y + j, on);
}

int gfx_char(gfx_t *g, int x, int y, int scale, char c, bool on)
{
    if (scale < 1) scale = 1;
    unsigned u = (unsigned char)c;
    if (u < FONT_FIRST || u > FONT_LAST) u = '?';
    const uint8_t *col = &font5x7[(u - FONT_FIRST) * FONT_W];
    for (int cx = 0; cx < FONT_W; cx++)
        for (int cy = 0; cy < 8; cy++)
            if ((col[cx] >> cy) & 1)
                gfx_fill_rect(g, x + cx * scale, y + cy * scale, scale, scale, on);
    return (FONT_W + FONT_SPACING) * scale;
}

int gfx_text(gfx_t *g, int x, int y, int scale, const char *s, bool on)
{
    for (; *s; s++) x += gfx_char(g, x, y, scale, *s, on);
    return x;
}

int gfx_text_width(int scale, const char *s)
{
    if (scale < 1) scale = 1;
    int n = (int)strlen(s);
    return n ? n * (FONT_W + FONT_SPACING) * scale - FONT_SPACING * scale : 0;
}

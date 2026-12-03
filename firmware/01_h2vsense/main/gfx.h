#pragma once
// Framebuffer monocromático 128x64 (formato de páginas do SSD1306). Código puro: testável no PC.
#include <stdint.h>
#include <stdbool.h>

#define GFX_W 128
#define GFX_H 64
#define GFX_BUF_SIZE (GFX_W * GFX_H / 8)

typedef struct { uint8_t buf[GFX_BUF_SIZE]; } gfx_t;

void gfx_clear(gfx_t *g);
void gfx_pixel(gfx_t *g, int x, int y, bool on);
bool gfx_get_pixel(const gfx_t *g, int x, int y);
void gfx_fill_rect(gfx_t *g, int x, int y, int w, int h, bool on);
// Desenha um caractere ASCII (escala 1 = 5x7 px). Retorna o avanço horizontal em pixels.
int gfx_char(gfx_t *g, int x, int y, int scale, char c, bool on);
// Retorna a coordenada x logo após o texto.
int gfx_text(gfx_t *g, int x, int y, int scale, const char *s, bool on);
int gfx_text_width(int scale, const char *s);

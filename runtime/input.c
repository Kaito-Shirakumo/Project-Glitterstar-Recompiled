/* Entrada: atualiza a memória compartilhada do HID (botões, direcional analógico e tela de toque)
 * a cada ~1/60 s, no layout que a biblioteca hid do jogo lê (3dbrew "HID Shared Memory"):
 *   +0x00 ticks do último reinício do índice, +0x08 anterior, +0x10 índice da última entrada,
 *   +0x1C estado atual, +0x28 8 entradas {estado, apertados, soltos, analógico x/y} de 16 bytes;
 *   toque em +0xA8: ticks, ticks anterior, índice (+0xB8), entrada bruta (+0xC0), 8 entradas (+0xC8).
 * Fontes de entrada: a janela (display.c, quando compilada com SDL) e um roteiro em TECLAS:
 *   TECLAS="300:A,310:-,400:DOWN,410:-,500:T160x120,505:T-"   (quadro:botões; "-" solta; T = toque)
 */
#include "kernel.h"
#include "plat.h"
#include "idioma_ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t g_hid_shmem_addr;
extern long g_gsp_frames;

volatile uint32_t g_buttons;              /* bits do 3DS: A=0 B=1 SELECT=2 START=3 DIR=4 ESQ=5 CIMA=6 BAIXO=7 R=8 L=9 X=10 Y=11 */
volatile int g_touch_down, g_touch_x, g_touch_y;
volatile int g_circle_x, g_circle_y;

static uint32_t g_prev_buttons; static int g_pad_index = 7, g_touch_index = 7;

static uint32_t parse_buttons(const char *s) {
    static const struct { const char *n; uint32_t bit; } k[] = {
        { "A", 0 }, { "B", 1 }, { "SELECT", 2 }, { "START", 3 }, { "RIGHT", 4 }, { "LEFT", 5 }, { "UP", 6 }, { "DOWN", 7 },
        { "R", 8 }, { "L", 9 }, { "X", 10 }, { "Y", 11 } };
    uint32_t b = 0; char tmp[64]; snprintf(tmp, sizeof tmp, "%s", s);
    for (char *t = strtok(tmp, "+"); t; t = strtok(NULL, "+"))
        for (unsigned i = 0; i < sizeof k / sizeof k[0]; i++) if (!strcmp(t, k[i].n)) b |= 1u << k[i].bit;
    return b;
}

/* aplica os eventos do roteiro TECLAS cujo quadro já chegou */
static void scripted_input(void) {
    static char *script; static char *cur; static int init;
    if (!init) { init = 1; const char *e = getenv("TECLAS"); if (e) { script = strdup(e); cur = script; } }
    while (cur && *cur) {
        char *comma = strchr(cur, ','); char item[80];
        size_t len = comma ? (size_t)(comma - cur) : strlen(cur);
        if (len >= sizeof item) len = sizeof item - 1;
        memcpy(item, cur, len); item[len] = 0;
        long frame = atol(item); char *what = strchr(item, ':');
        if (!what || g_gsp_frames < frame) break;
        what++;
        if (what[0] == 'T') {
            if (what[1] == '-') g_touch_down = 0;
            else { g_touch_down = 1; g_touch_x = atoi(what + 1); char *x = strchr(what, 'x'); g_touch_y = x ? atoi(x + 1) : 0; }
        } else if (what[0] == '-') g_buttons = 0;
        else g_buttons = parse_buttons(what);
        fprintf(stderr, "[input] quadro %ld: %s\n", g_gsp_frames, what);
        cur = comma ? comma + 1 : NULL;
    }
}

/* entrada ao vivo: se existir o arquivo teclas_agora.txt (ex.: "A" ou "DOWN+B" ou "-"), aplica e apaga */
static void live_input(void) {
    static int tick; if (++tick % 6) return;
    { FILE *m = fopen("memoria_agora.txt", "r");      /* depuração: retrato da memória do jogo (nome no arquivo) */
      if (m) { char nm[256] = {0}; if (!fgets(nm, sizeof nm, m)) nm[0] = 0; fclose(m); remove("memoria_agora.txt");
               nm[strcspn(nm, "\r\n")] = 0; if (!nm[0]) snprintf(nm, sizeof nm, "mem_%ld", g_gsp_frames);
               static const uint32_t rg[][2] = { { 0x00100000u, 0x00600000u }, { 0x08000000u, 0x04000000u } };
               char p2[300]; snprintf(p2, sizeof p2, "%s.bin", nm); FILE *o = fopen(p2, "wb");
               if (o) { for (int i = 0; i < 2; i++) fwrite(g_mem + rg[i][0], 1, rg[i][1], o); fclose(o); }
               fprintf(stderr, "[input] memória salva em %s (quadro %ld)\n", p2, g_gsp_frames); } }
    FILE *f = fopen("teclas_agora.txt", "r"); if (!f) return;
    char line[64] = {0}; if (!fgets(line, sizeof line, f)) line[0] = 0; fclose(f); remove("teclas_agora.txt");
    line[strcspn(line, "\r\n")] = 0;
    if (line[0] == 'T') {                          /* toque: T160x120 / T- */
        if (line[1] == '-') g_touch_down = 0;
        else { g_touch_down = 1; g_touch_x = atoi(line + 1); char *x = strchr(line, 'x'); g_touch_y = x ? atoi(x + 1) : 0; }
    } else if (line[0] == '-' || !line[0]) g_buttons = 0; else g_buttons = parse_buttons(line);
    fprintf(stderr, "[input] ao vivo, quadro %ld: %s\n", g_gsp_frames, line);
}

/* tela de idioma do jogo (só sem save): confirma sozinha o idioma escolhido no menu (services.c) */
int ldr_loaded(const char *name); int idioma_jogo_auto(void);
int g_lang_select;                                   /* 1 enquanto a tela de idioma está aberta (o menu a esconde) */
static uint32_t lang_auto(void) {
    static long t0 = -1; static int on = -1;
    if (on < 0) on = idioma_jogo_auto();
    g_lang_select = ldr_loaded("DllLangSelect");
    if (!on || !g_lang_select) { t0 = -1; return 0; }
    if (t0 < 0) { t0 = g_gsp_frames; fprintf(stderr, "[idioma] tela de idioma do jogo: confirmando sozinho\n"); }
    long d = g_gsp_frames - t0;
    return d >= 90 && (d - 90) % 40 < 6 ? 1u << 0 : 0;      /* A por 6 quadros a cada 40 */
}

void shared_time_update(void);
int g_ui_lang = -1;
void (*g_ui_aviso)(const char *msg);

/* "reiniciar jogo" do menu (RESET_DIRETO): pula a abertura e o título apertando A até a tela de continuar abrir */
static uint32_t reset_auto(void) {
    static int on = -1, fim; static long t0 = -1;
    if (on < 0) on = getenv("RESET_DIRETO") != NULL;
    if (!on || fim) return 0;
    if (ldr_loaded("DllStartMenu") || g_gsp_frames > 6000) { fim = 1; fprintf(stderr, "[input] reinício: tela de continuar\n"); return 0; }
    if (!ldr_loaded("DllTitle")) { t0 = -1; return 0; }
    if (t0 < 0) t0 = g_gsp_frames;
    long d = g_gsp_frames - t0;
    return d >= 60 && (d - 60) % 30 < 5 ? 1u << 0 : 0;     /* A por 5 quadros a cada 30 */
}

void hid_update(void) {
    { static uint64_t last; uint64_t t = k_now_ns(); if (t - last > 60000000000ull) { last = t; shared_time_update(); } }   /* relógio do PC, 1x por minuto */
    scripted_input();
    live_input();
    uint32_t auto_a = lang_auto() | reset_auto();
    uint32_t m = g_hid_shmem_addr;
    if (!m) return;
    uint64_t ticks = k_now_ns() / 1000 * 268111856ull / 1000000ull;
    /* ---- botões */
    uint32_t b = g_buttons | g_host_buttons | auto_a;         /* roteiro + teclado/controle (+ tela de idioma) */
    int cx = g_circle_x + g_host_circle_x, cy = g_circle_y + g_host_circle_y;
    if (cx > 156) cx = 156; if (cx < -156) cx = -156; if (cy > 156) cy = 156; if (cy < -156) cy = -156;
    int touch = g_touch_down || g_host_touch;
    int tx = g_host_touch ? g_host_touch_x : g_touch_x, ty = g_host_touch ? g_host_touch_y : g_touch_y;
    if (cx > 40) b |= 1u << 28; if (cx < -40) b |= 1u << 29; if (cy > 40) b |= 1u << 30; if (cy < -40) b |= 1u << 31;
    g_pad_index = (g_pad_index + 1) & 7;
    if (g_pad_index == 0) { MEM32(m + 0x08) = MEM32(m); MEM32(m + 0x0C) = MEM32(m + 4); MEM32(m) = (uint32_t)ticks; MEM32(m + 4) = (uint32_t)(ticks >> 32); }
    uint32_t e = m + 0x28 + g_pad_index * 16;
    MEM32(e) = b; MEM32(e + 4) = b & ~g_prev_buttons; MEM32(e + 8) = g_prev_buttons & ~b;
    MEM16(e + 12) = (uint16_t)(int16_t)cx; MEM16(e + 14) = (uint16_t)(int16_t)cy;
    MEM32(m + 0x1C) = b;
    MEM32(m + 0x10) = (uint32_t)g_pad_index;
    g_prev_buttons = b;
    /* ---- toque (coordenadas da tela de baixo, 320x240) */
    uint32_t t = m + 0xA8;
    g_touch_index = (g_touch_index + 1) & 7;
    if (g_touch_index == 0) { MEM32(t + 8) = MEM32(t); MEM32(t + 0xC) = MEM32(t + 4); MEM32(t) = (uint32_t)ticks; MEM32(t + 4) = (uint32_t)(ticks >> 32); }
    uint32_t te = t + 0x20 + g_touch_index * 8;
    MEM16(te) = (uint16_t)(touch ? tx : 0); MEM16(te + 2) = (uint16_t)(touch ? ty : 0);
    MEM32(te + 4) = touch ? 1 : 0;
    MEM32(t + 0x10) = (uint32_t)g_touch_index;
    MEM16(t + 0x18) = MEM16(te); MEM16(t + 0x1A) = MEM16(te + 2); MEM32(t + 0x1C) = MEM32(te + 4);
}

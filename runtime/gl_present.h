#ifndef GL_PRESENT_H
#define GL_PRESENT_H
/* Set at window startup, before PICA starts. Other frontends use the CPU path. */
#include <stdatomic.h>
extern atomic_int pica_shared_present;
void pica_present_rate(int fps);
/* Swap scanout textures on the window context. The fence covers all previous
 * draws of the outgoing texture. It travels with that texture back to PICA. */
typedef void *(*PresentSwap)(int screen, unsigned texture, void *ready);
enum { PRESENT_NONE, PRESENT_HELD, PRESENT_REAL, PRESENT_MID, PRESENT_COMPOSITED_MID };
void pica_present_shown(int kind);
int pica_present_take(int screen, PresentSwap swap);
#endif

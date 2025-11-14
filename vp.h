#include <stdint.h>

typedef struct VectorPoint {
    int16_t x;
    int16_t y;
} vp;

vp new_vp(int16_t x, int16_t y);
vp new_vp_default();
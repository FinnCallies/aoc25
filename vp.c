#include "vp.h"

vp new_vp(int16_t x, int16_t y)
{
    vp ret = {
        .x = x,
        .y = y
    };

    return ret;
}

vp new_vp_default()
{
    vp ret = {
        .x = 0,
        .y = 0
    };

    return ret;
}
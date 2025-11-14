#include "map.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>

void free_map_idx(map *m, uint16_t idx)
{
    uint16_t limit = min(idx, (*m).size.y);
    for (uint16_t i = 0; i < limit; i++) {
        free((*m).data[i]);
        (*m).data[i] = NULL;
    }
    free((*m).data);
    (*m).data = NULL;
    (*m).size = new_vp_default();
}

void free_map(map *m)
{
    free_map_idx(m, (*m).size.y);
}

map new_map(vp size)
{
    map ret = {
        .size = {
            .x = size.x,
            .y = size.y
        },
        .data = NULL
    };

    ret.data = (int16_t **) calloc(size.y, sizeof(int16_t *));
    if (!ret.data) {
        printf("\nError: unable to allocate %d bytes\n", size.y * sizeof(int16_t *));
        ret.size = new_vp_default();
        return ret;
    }

    for (int i = 0; i < size.y; i++) {
        ret.data[i] = (int16_t *) calloc(size.x, sizeof(int16_t));
        if (!ret.data[i]) {
            printf("\nError: unable to allocate %d bytes\n", size.x * sizeof(int16_t *));
            free_map_idx(&ret, i);
            return ret;
        }
    }
    
    return ret;
}

int16_t map_set_vp(map *m, vp p, int16_t v)
{
    (*m).data[p.y][p.x] = v;
}

map new_map_set_all(vp size, int16_t v)
{
    map ret = new_map(size);
    for (size_t i = 0; i < size.y; i++) {
        for (size_t j = 0; j < size.x; j++) {
            map_set_vp(&ret, new_vp(j, i), v);
        }
    }
    return ret;
}

uint8_t oob(map m, vp p)
{
    if (p.x < 0 || p.y < 0 || p.x >= m.size.x || p.y >= m.size.y)
        return 1;
    return 0;
}

int16_t *map_get_vp(map m, vp p)
{
    if (oob(m, p))
        return NULL;

    return &(m.data[p.y][p.x]);
}

void print_map(map m)
{
    for (size_t y = 0; y < m.size.y; y++) {
        for (size_t x = 0; x < m.size.x; x++) {
            // this is a save call because x and y should always be in bounds
            printf("0x%02x, ", *(map_get_vp(m, new_vp(x, y))));
        }
        nl();
    }
}

int main(int argc, char *argv[])
{
    map m = new_map_set_all(new_vp(16, 16), 0xff);
    print_map(m);

    nl();

    for (size_t y = 0; y < m.size.y; y++) {
        for (size_t x = 0; x < m.size.x; x++) {
            map_set_vp(&m, new_vp(x, y), x + y * m.size.x);
        }
    }
    print_map(m);

    free_map(&m);
}
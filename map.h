#include <stdint.h>
#include "vp.h"

typedef struct Map {
    vp size;
    int16_t **data;
} map;

map new_map(vp size);
map new_map_set_all(vp size, int16_t v);
void free_map_idx(map *m, uint16_t idx);
void free_map(map *m);
int16_t map_set_vp(map *m, vp p, int16_t v);
int16_t *map_get_vp(map m, vp p);
void print_map(map m);
uint8_t oob(map m, vp p);

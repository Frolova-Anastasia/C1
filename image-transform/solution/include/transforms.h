#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include "image.h"

/* Отразить изображение по горизонтали (зеркало слева-направо) */
struct image flip_horizontal(const struct image* img);

/* Отразить изображение по вертикали (верх ↔ низ) */
struct image flip_vertical(const struct image* img);

/* Повернуть по часовой стрелке на 90° */
struct image rotate_cw90(const struct image* img);

/* Повернуть против часовой стрелки на 90° */
struct image rotate_ccw90(const struct image* img);

#endif

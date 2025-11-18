#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>
#include <stddef.h>

struct pixel {
    uint8_t b, g, r;
};

struct image {
    uint64_t width;
    uint64_t height;
    struct pixel* data;
};

/* Создаёт изображение указанного размера (память выделяется) */
struct image create_image(uint64_t width, uint64_t height);

/* Освобождает память картинки */
void free_image(struct image* img);

#endif

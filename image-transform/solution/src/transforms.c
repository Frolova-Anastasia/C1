#include "transforms.h"
#include <stdlib.h>

struct image flip_horizontal(const struct image* img) {
    struct image new_img = create_image(img->width, img->height);

    for (uint64_t y = 0; y < img->height; y++) {
        for (uint64_t x = 0; x < img->width; x++) {

            // new_x — зеркальная координата
            uint64_t new_x = img->width - 1 - x;

            new_img.data[y * img->width + new_x] =
                img->data[y * img->width + x];
        }
    }

    return new_img;
}

struct image flip_vertical(const struct image* img) {
    struct image new_img = create_image(img->width, img->height);

    for (uint64_t y = 0; y < img->height; y++) {
        uint64_t new_y = img->height - 1 - y;

        for (uint64_t x = 0; x < img->width; x++) {
            new_img.data[new_y * img->width + x] =
                img->data[y * img->width + x];
        }
    }

    return new_img;
}

struct image rotate_cw90(const struct image* img) {

    struct image new_img = create_image(img->height, img->width);

    for (uint64_t y = 0; y < img->height; y++) {
        for (uint64_t x = 0; x < img->width; x++) {

            uint64_t new_x = y;
            uint64_t new_y = img->width - 1 - x;

            new_img.data[new_y * new_img.width + new_x] =
                img->data[y * img->width + x];
        }
    }

    return new_img;
}

struct image rotate_ccw90(const struct image* img) {

    struct image new_img = create_image(img->height, img->width);

    for (uint64_t y = 0; y < img->height; y++) {
        for (uint64_t x = 0; x < img->width; x++) {

            uint64_t new_x = new_img.width - 1 - y;
            uint64_t new_y = x;

            new_img.data[new_y * new_img.width + new_x] =
                img->data[y * img->width + x];
        }
    }

    return new_img;
}


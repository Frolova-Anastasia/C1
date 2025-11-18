#include "bmp.h"
#include "image.h"
#include <stdlib.h>
#include <stdio.h>


static uint32_t calculate_padding(uint32_t width) {
    return (4 - (width * 3) % 4) % 4;
}

enum read_status from_bmp(FILE* f, struct image* img) {
    struct bmp_header header;

    // Читаем заголовок BMP
    if (fread(&header, sizeof(header), 1, f) != 1) {
        return READ_IO_ERROR;
    }

    // Проверяем сигнатуру "BM"
    if (header.bfType != 0x4D42) {
        return READ_INVALID_SIGNATURE;
    }

    // Проверяем, что формат 24-битный
    if (header.biBitCount != 24 || header.biCompression != 0) {
        return READ_INVALID_BITS;
    }

    uint64_t width = header.biWidth;
    uint64_t height = header.biHeight;

    //Создаём картинку
    *img = create_image(width, height);

    uint32_t padding = calculate_padding(width);

    // Считываем пиксели построчно (BMP хранит их снизу вверх)
    for (uint64_t y = 0; y < height; y++) {
        struct pixel* row = img->data + (height - 1 - y) * width;

        if (fread(row, sizeof(struct pixel), width, f) != width) {
            free_image(img);
            return READ_IO_ERROR;
        }

        // Пропускаем padding
        fseek(f, padding, SEEK_CUR);
    }

    return READ_OK;
}

enum write_status to_bmp(FILE* f, const struct image* img) {
    struct bmp_header header = {0};

    uint32_t width = img->width;
    uint32_t height = img->height;
    uint32_t padding = calculate_padding(width);

    const uint32_t row_size = width * 3 + padding;
    const uint32_t pixel_array_size = row_size * height;
    const uint32_t file_size = 54 + pixel_array_size;

    // Заполняем заголовок
    header.bfType = 0x4D42; // "BM"
    header.bfileSize = file_size;
    header.bfReserved = 0;
    header.bOffBits = 54;

    header.biSize = 40;
    header.biWidth = width;
    header.biHeight = height;
    header.biPlanes = 1;
    header.biBitCount = 24;
    header.biCompression = 0;
    header.biSizeImage = pixel_array_size;
    header.biXPelsPerMeter = 0;
    header.biYPelsPerMeter = 0;
    header.biClrUsed = 0;
    header.biClrImportant = 0;

    // Записываем заголовок в файл
    if (fwrite(&header, sizeof(header), 1, f) != 1)
        return WRITE_IO_ERROR;

    // Подготовим padding
    uint8_t pad[3] = {0, 0, 0};

    // Записываем пиксели (BMP хранит снизу вверх)
    for (uint32_t y = 0; y < height; y++) {

        // Берём строку снизу
        const struct pixel* row = img->data + (height - 1 - y) * width;

        if (fwrite(row, sizeof(struct pixel), width, f) != width)
            return WRITE_IO_ERROR;

        // Добавляем padding
        if (padding > 0) {
            if (fwrite(pad, 1, padding, f) != padding)
                return WRITE_IO_ERROR;
        }
    }

    return WRITE_OK;
}


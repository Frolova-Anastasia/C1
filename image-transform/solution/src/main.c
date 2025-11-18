#include <stdio.h>
#include <string.h>
#include <errno.h>

#include "bmp.h"
#include "image.h"
#include "transforms.h"

// Выбор трансформации по строке
struct image apply_transformation(const struct image* img, const char* name) {

    if (strcmp(name, "none") == 0) {
        struct image copy = create_image(img->width, img->height);
        memcpy(copy.data, img->data, img->width * img->height * sizeof(struct pixel));
        return copy;
    }
    if (strcmp(name, "fliph") == 0) return flip_horizontal(img);
    if (strcmp(name, "flipv") == 0) return flip_vertical(img);
    if (strcmp(name, "cw90") == 0)  return rotate_cw90(img);
    if (strcmp(name, "ccw90") == 0) return rotate_ccw90(img);

    //неизвестная трансформация
    struct image empty = {0,0,NULL};
    return empty;
}

int main(int argc, char** argv) {

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp> <transformation>\n", argv[0]);
        return EINVAL;  // неверный аргумент
    }

    const char* in_name = argv[1];
    const char* out_name = argv[2];
    const char* command = argv[3];

    // Открываем входной файл
    FILE* in = fopen(in_name, "rb");
    if (!in) {
        perror("Cannot open input file");
        return ENOENT; // нет файла
    }

    struct image img;

    // Читаем BMP
    enum read_status rs = from_bmp(in, &img);
    fclose(in);

    if (rs != READ_OK) {
        fprintf(stderr, "Error: cannot read BMP (%d)\n", rs);
        return EINVAL;
    }

    //Применяем трансформацию
    struct image transformed = apply_transformation(&img, command);

    if (transformed.data == NULL) {
        fprintf(stderr, "Unknown transformation: %s\n", command);
        free_image(&img);
        return EINVAL;
    }

    //Открываем выходной файл
    FILE* out = fopen(out_name, "wb");
    if (!out) {
        perror("Cannot open output file");
        free_image(&img);
        free_image(&transformed);
        return EACCES; //  ошибка доступа
    }

    // --- Записываем BMP ---
    enum write_status ws = to_bmp(out, &transformed);
    fclose(out);

    if (ws != WRITE_OK) {
        fprintf(stderr, "Error writing BMP (%d)\n", ws);
        free_image(&img);
        free_image(&transformed);
        return EIO; // ошибка ввода-вывода
    }

    // Освобождаем память
    free_image(&img);
    free_image(&transformed);

    return 0;
}


#include <stdio.h>
#include <stdint.h>

void draw_circle(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color);

void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color);

void draw_line(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color);

void color_fill(uint32_t *pixels, int height, int width, uint32_t color);

void conv_to_ppm(uint32_t *pixels, size_t height, size_t width, const char *file_path);


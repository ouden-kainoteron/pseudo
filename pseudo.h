#include <stdio.h>
#include <stdint.h>

void draw_circle_hollow(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color);

void draw_circle_hollow_with_lines(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color, int frequency);

void draw_circle_fill(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color);

void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color);

void draw_line(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color);

void color_fill(uint32_t *pixels, int height, int width, uint32_t color);

void conv_to_ppm(uint32_t *pixels, size_t height, size_t width, const char *file_path);

void draw_rectangle_fill(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color);

void draw_rectangle_hollow(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color);

void swap_int(int *a, int *b);

int gcd(int a, int b);

void draw_ellipse_hollow(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color);

void draw_ellipse_fill(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color);

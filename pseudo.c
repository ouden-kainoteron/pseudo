#include <stdio.h>
#include <stdint.h>
#include "pseudo.h"

void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color);

#define set_color_in_bound(octant) if (octant >= 0 && octant < size) {pixels[octant] = color;}

#define line_within_circle(x1, y1, x2, y2) bresenham(pixels, height, width, x1, y1, x2, y2, color);

// problem with circle when it transfers part of circle to right when it is close to left and vice versa

void draw_circle_hollow(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    int size = width * height;

//    int counter_delete = 0;

    while (dy >= dx) {
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        set_color_in_bound(hen)
        set_color_in_bound(duo)
        set_color_in_bound(trito)
        set_color_in_bound(tetart)
        set_color_in_bound(pente)
        set_color_in_bound(hex)
        set_color_in_bound(hepta)
        set_color_in_bound(okto)

        /*        if (counter_delete % 20 == 0) {
                    line_within_circle(x + dy, y - dx, x - dy, y + dx)
                    line_within_circle(x + dx, y - dy, x - dx, y + dy)
                    line_within_circle(x - dx, y - dy, x + dx, y + dy)
                    line_within_circle(x - dy, y - dx, x + dy, y + dx)
                }
        	++counter_delete; */

        if (decision < 0) { // outside positive
            decision += incr_s;
            incr_s += 2;
            incr_se += 2;
        } else {
            decision += incr_se;
            incr_s += 2;
            incr_se += 4;
            --dy;
        }
        ++dx;
    }
}

// Needs fix when the y1 is = height, for some reason seg faults.

void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color)
{
    if (x1 == x2) {
        if (y1 > y2) {
            int temp = y2;
            y2 = y1;
            y1 = temp;
        }
        while (y2 >= y1 && height > y1) {
            pixels[width * y1 + x1] = color;
            ++y1;
        }
        return;
    } else if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
        temp = y1;
        y1 = y2;
        y2 = temp;
    }

    int dx = x2 - x1;
    int dy = y2 - y1;

    y1 = (y1 == height) ? y1 - 1 : y1; // problem, additional check in while loops therefore

    // decision variable which is important by virtue of its sign, not value
    int odecision = 2 * dy - dx; // initial decision for first octant
    int sodecision = dy - 2 * dx; // initial decision second octant
    int eodecision = 2 * dy + dx; // initial decision eighth octant
    int hodecision = dy + 2 * dx; // 7th octant [hepta]

    int incr_e = dy; // East point
    int incr_se = dy - dx; // South east point, as origin at left-top
    int incr_s = -dx;
    int incr_ne = dy + dx; // North east point
    int incr_n = dx;

    float slope = (float) (y2 - y1) / (float) (x2 - x1);

    if (slope < 0 && slope >= -1) {
        while (x2 >= x1 && y1 < height) {
            pixels[width * y1 + x1] = color;
            if (eodecision > 0) { // up of line
                eodecision += incr_e;
            } else {
                eodecision += incr_ne;
                --y1;
            }
            ++x1;
        }
    }

    else if (slope < -1) {
        while (y1 > y2 && y1 < height) {
            pixels[width * y1 + x1] = color;
            if (hodecision > 0) { // up of line
                hodecision += incr_ne;
                ++x1;
            } else {
                hodecision += incr_n;
            }
            --y1;
        }
    }

    else if (slope >= 0 && slope <= 1) {
        while (x2 >= x1 && y1 < height) {
            pixels[width * y1 + x1] = color;
            if (odecision > 0) { // up of line
                odecision += incr_se;
                ++y1;
            } else {
                odecision += incr_e;
            }
            ++x1;
        }
    }

    // else if (slope > 1)
    else if (slope > 1) {
        while (y2 > y1 && y1 < height) {
            pixels[width * y1 + x1] = color;
            if (sodecision >= 0) { // x doesn't change
                sodecision += incr_s;
            } else {
                sodecision += incr_se;
                ++x1;
            }
            ++y1;
        }
    }
}

// DDA Digital Differential Analyzer
void draw_line(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color)
{
    if (x1 == x2) {
        if (y1 > y2) {
            int temp = y2;
            y2 = y1;
            y1 = temp;
        }
        while (y2 >= y1) {
            pixels[width * y1 + x1] = color;
            ++y1;
        }
        return;
    } else if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
        temp = y1;
        y1 = y2;
        y2 = temp;
    }

    float m = (float) (y2 - y1) / (float) (x2 - x1);
    float dy = (float) y1;
    float dx = (float) x1;

    if (m >= 0 && m <= 1) {
        while (x2 >= x1) {
            pixels[width * (int) (dy + 0.5) + x1] = color;
            dy += m;
            ++x1;
        }
        return;
    }

    while (y2 >= y1) {
        pixels[width * y1 + (int) (dx + 0.5)] = color;
        dx += 1/m;
        ++y1;
    }
}

void color_fill(uint32_t *pixels, int height, int width, uint32_t color)
{
    for (int i = 0; i < height * width; ++i) {
        pixels[i] = color;
    }
}

void conv_to_ppm(uint32_t *pixels, size_t height, size_t width, const char *file_path)
{
    FILE *file;
    file = fopen(file_path, "wb");

    if (file == NULL) {
        printf("Error occured when processing\n");
    }

    fprintf(file, "P6 %zu %zu 255\n", width, height);

    if (ferror(file) != 0) {
        printf("Error occured when processing\n");
    }

    for (int i = 0; i < (int) (width * height); ++i) {
        uint32_t pixel = pixels[i];
        uint8_t bytes[3] = {
            pixel&0xFF,
            (pixel>>8)&0xFF,
            (pixel>>16)&0xFF,
        };
        fwrite(bytes, sizeof(bytes), 1, file);
    }

    if (ferror(file) != 0) {
        printf("Error occured when processing\n");
    }

    fclose(file);
}

void draw_rectangle_fill(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color)
{
    for (int i = 0; i < width; ++i) {
        bresenham(pixels, piheight, piwidth, x + i, y, x + i, y + height, color);
    }
}

void draw_rectangle_hollow(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color)
{
    bresenham(pixels, piheight, piwidth, x, y, x + width, y, color);
    bresenham(pixels, piheight, piwidth, x + width, y, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y + height, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y, x, y + height, color);
}

void draw_circle_fill(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    int size = width * height;

//    int counter_delete = 0;

    while (dy >= dx) {
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        bresenham(pixels, height, width, x + dy, y - dx, x + dy, y + dx, color);
        bresenham(pixels, height, width, x + dx, y - dy, x + dx, y + dy, color);
        bresenham(pixels, height, width, x - dx, y - dy, x - dx, y + dy, color);
        bresenham(pixels, height, width, x - dy, y - dx, x - dy, y + dx, color);

        /*        set_color_in_bound(hen)
                set_color_in_bound(duo)
                set_color_in_bound(trito)
                set_color_in_bound(tetart)
                set_color_in_bound(pente)
                set_color_in_bound(hex)
                set_color_in_bound(hepta)
                set_color_in_bound(okto)
        */
        /*        if (counter_delete % 20 == 0) {
                    line_within_circle(x + dy, y - dx, x - dy, y + dx)
                    line_within_circle(x + dx, y - dy, x - dx, y + dy)
                    line_within_circle(x - dx, y - dy, x + dx, y + dy)
                    line_within_circle(x - dy, y - dx, x + dy, y + dx)
                }
        	++counter_delete; */

        if (decision < 0) { // outside positive
            decision += incr_s;
            incr_s += 2;
            incr_se += 2;
        } else {
            decision += incr_se;
            incr_s += 2;
            incr_se += 4;
            --dy;
        }
        ++dx;
    }
}

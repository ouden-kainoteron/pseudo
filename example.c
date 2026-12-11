#include "pseudo.h"

#define BACKGROUND 0xFF202020
#define RED 0xFF0000FF

void grid(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "grid.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int square_side = 50;

    int counter = 0;
    for (int i = 0; i < (int) height; i += square_side, ++counter) {
        int j;
        if (counter % 2 != 0) j = square_side;
        else j = 0;
        for (; j < (int) width; j += 2 * square_side) {
            draw_rectangle_fill(pixels, height, width, j, i, square_side, square_side, RED);
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void smallest_grid(void)
{
    size_t height = 1000;
    size_t width = 1250;

    const char *path_file = "smallest_grid.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int square_side = gcd(height, width);

    int counter = 0;
    for (int i = 0; i < (int) height; i += square_side, ++counter) {
        int j;
        if (counter % 2 != 0) j = square_side;
        else j = 0;
        for (; j < (int) width; j += 2 * square_side) {
            draw_rectangle_fill(pixels, height, width, j, i, square_side, square_side, RED);
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void circle_grid(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "circle_grid.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int radius = 25;

    int counter = 0;
    for (int i = radius; i < (int) height; i += radius * 2, ++counter) {
        int j;
        if (counter % 2 != 0) j = radius * 3;
        else j = radius;
        for (; j < (int) width; j += radius * 4) {
            draw_circle_fill(pixels, height, width, j, i, radius, RED);
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}


// weird example, but whatever. 
void hollow_circles(void)
{
    size_t height = 1000;
    size_t width = 1500;    

    const char *path_file = "hollow_circle.ppm";
    
    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);
    
    int cy = 400;
    int radius = 40;
    
    uint32_t color = 0xFFDBFEAC;
    int shift = 40;
    uint32_t color_shift = 0xFF00ABDC;
    
    for (int i = 0; i < (int) width; i += shift) {

	draw_circle_hollow_with_lines(pixels, height, width, i, cy, radius, color, 69);
	radius += shift;
	color -= color_shift;
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void ellipse(void)
{
    size_t height = 1000;
    size_t width = 1500;    

    const char *path_file = "ellipse.ppm";
    
    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);
    
    int cx = 0;
    int cy = 0;
    int a = 400;
    int b = 200;
    
    uint32_t color = 0xFFDBFEAC;
    
    draw_ellipse_fill(pixels, height, width, cx, cy, a, b, color);

    conv_to_ppm(pixels, height, width, path_file);
}

int main()
{
    grid();
    smallest_grid();
    circle_grid();
    hollow_circles();
    ellipse();
    return 0;
}

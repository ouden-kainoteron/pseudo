/*
Implementations of circle, line, ... are done by the algorithms
provided in "Computer Graphics: Principles and practice" 2nd edition, 1990.
Authors: Foley, van Dam, Feiner, Hughes
Relevant page numbers: Starting from page 73, section 3.2.1 The Basic Incremental Algorithm, and
so on.
*/

#include <stdio.h>
#include <stdint.h>
#include "pseudo.h"

void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/*
dv - dvariable[axis]; this and x are added because without them the width * dy will not account the
x +/- dv and will simply draw the lacking part of circle to other side, because it is higher
than the latter. Therefore the transfer of part happens only horizontally without them.
*/

#define set_color_in_bound(octant, x, dv) \
if (octant >= 0 && octant < size && x + (dv) >= 0 && x + (dv) < width) {pixels[octant] = color;}

void draw_circle_hollow(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    int dx = 0;
    int dy = radius;
    int incr_s = 3; // south, incr = increment [generally 2x + 3, we took x = 0]
    int incr_se = -2 * radius + 5; // south-east [generally 2x - 2y + 5 ^^^^]
    int decision = 1 - radius;

    int size = width * height;

    while (dy >= dx) {
        /*
        if we know the coordinates of one point on the circle,
        we can find other 7 points by symmetry, so only one octant [half of quadrant] suffices,
        in our case 7th octant is taken for finding points. Numerals are given in greek,
        and they are ordered [1,2..8]. They identify the index of point in the corresponding octant.
        */
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        set_color_in_bound(hen, x, dy)
        set_color_in_bound(duo, x, dx)
        set_color_in_bound(trito, x, -dx)
        set_color_in_bound(tetart, x, -dy)
        set_color_in_bound(pente, x, -dy)
        set_color_in_bound(hex, x, -dx)
        set_color_in_bound(hepta, x, dx)
        set_color_in_bound(okto, x, dy)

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


// bresenham[_line_algorithm]
void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color)
{
    if ((x1 > width && x2 > width) || (x1 < 0 && x2 < 0) ||
            (y1 > height && y2 > height) || (y1 < 0 && y2 < 0)) {
        return;
    }
    if (x1 == x2) {
        if (y1 > y2) {
            swap_int(&y1, &y2);
        }

        if (y2 > height) y2 = height;
        if (y1 < 0) y1 = 0;

        while (y2 > y1) {
            pixels[width * y1 + x1] = color;
            ++y1;
        }
        return;
    }
    if (y1 == y2) {
        if (x1 > x2) {
            swap_int(&x1, &x2);
        }

        if (x2 > width) x2 = width;
        if (x1 < 0) x1 = 0;

        int row = width * y1;
        while (x2 > x1) {
            pixels[row + x1] = color;
            ++x1;
        }
        return;
    }
    if (x1 > x2) {
        swap_int(&x1, &x2);
        swap_int(&y1, &y2);
    }

    int dx = x2 - x1;
    int dy = y2 - y1;

    // decision variable which is important by virtue of its sign, not value
    int odecision = 2 * dy - dx; // initial decision for first octant, [f]o - [first] octant
    int sodecision = dy - 2 * dx; // initial decision second octant
    int eodecision = 2 * dy + dx; // initial decision eighth octant
    int hodecision = dy + 2 * dx; // 7th octant [hepta] (s is not free)

    int incr_e = dy; // East point
    int incr_se = dy - dx; // South east point, as origin at left-top
    int incr_s = -dx; // south
    int incr_ne = dy + dx; // North east point
    int incr_n = dx; // north

    int size = width * height;

    float slope = (float) (y2 - y1) / (float) (x2 - x1);

    if (slope < 0 && slope >= -1) {
        while (x2 >= x1 && y1 < height) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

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
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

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
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

            if (odecision > 0) { // up of line
                odecision += incr_se;
                ++y1;
            } else {
                odecision += incr_e;
            }
            ++x1;
        }
    }

    else if (slope > 1) {
        while (y2 > y1 && y1 < height) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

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

// DDA Digital Differential Analyzer, probably not will be used ever
// Though it needs implementation for negative slopes

void draw_line(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color)
{
    (void) height;
    if (x1 == x2) {
        if (y1 > y2) {
            swap_int(&y1, &y2);
        }
        while (y2 >= y1) {
            pixels[width * y1 + x1] = color;
            ++y1;
        }
        return;
    } else if (x1 > x2) {
        swap_int(&x1, &x2);
        swap_int(&y1, &y2);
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
    // The logic is simple, take point on upside and its corresponding downside point and draw line,
    // thus filling the rectangle, bresenham() considers x1 = x2 case almost in the beginning.
    // Though I think about 'optimizing' (I don't know will it optimize the code) via drawing lines
    // horizontally, not vertically, because when width * y + x is calculated, multiplication is
    // involved, and when we draw lines horizontally width * y will be constant.
    // So I changed the logic here, in circle and ellipse filling functions.
    for (int i = 0; i < height; ++i) {
        bresenham(pixels, piheight, piwidth, x, y + i, x + width, y + i, color);
    }
}

void draw_rectangle_hollow(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color)
{
    // straightforward
    bresenham(pixels, piheight, piwidth, x, y, x + width, y, color);
    bresenham(pixels, piheight, piwidth, x + width, y, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y + height, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y, x, y + height, color);
}

void draw_circle_fill(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    // logic here the same as in rectangle_fill. take symmetrical octants' points and fill the circle
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    while (dy >= dx) {
	// 1 - 4; 2 - 3; 5 - 8; 6 - 7; 
        bresenham(pixels, height, width, x + dy, y - dx, x - dy, y - dx, color);
        bresenham(pixels, height, width, x + dx, y - dy, x - dx, y - dy, color);
        bresenham(pixels, height, width, x - dy, y + dx, x + dy, y + dx, color);
        bresenham(pixels, height, width, x - dx, y + dy, x + dx, y + dy, color);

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


#define line_within_circle(x1, y1, x2, y2) bresenham(pixels, height, width, x1, y1, x2, y2, color);

void draw_circle_hollow_with_lines(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color, int frequency)
{
    // take reverse symmetrical octants' points and draw lines with given frequency
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    int size = width * height;

    int counter = 0;

    // The 45, .. angles are not covered with lines due to smth.
    // That is the reason why this is added, P.S. unclear behaviour

    /*    float diag_incr = radius / 1.41;
        line_within_circle(x + diag_incr, y - diag_incr, x - diag_incr, y + diag_incr)
        line_within_circle(x - diag_incr, y - diag_incr, x + diag_incr, y + diag_incr) */

    while (dy >= dx) {
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        set_color_in_bound(hen, x, dy)
        set_color_in_bound(duo, x, dx)
        set_color_in_bound(trito, x, -dx)
        set_color_in_bound(tetart, x, -dy)
        set_color_in_bound(pente, x, -dy)
        set_color_in_bound(hex, x, -dx)
        set_color_in_bound(hepta, x, dx)
        set_color_in_bound(okto, x, dy)

        if (counter % frequency == 0) {
            line_within_circle(x + dy, y - dx, x - dy, y + dx)
            line_within_circle(x + dx, y - dy, x - dx, y + dy)
            line_within_circle(x - dx, y - dy, x + dx, y + dy)
            line_within_circle(x - dy, y - dx, x + dy, y + dx)
        }
        ++counter;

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


/*
[Page 88. 3.4. Scan converting ellipses] As circle is a special case of ellipse, the point at
which curve has a slope -1 (P) is simply when dy = dx; In ellipse, however, finding that point is
more complex. The vector that is perpendicular to the tangent to the curve at point P is called
the gradient. Eq. of ellipse is y^2 / b^2 + x^2 / a^2 = 1; Transforming it, we obtain:
F(x, y) = (xb)^2 + (ya)^2 - (ab)^2 = 0; Implicit differentiation gives us:
F'(x, y) = 2xb^2 + 2ya^2; Gradient is defined as:
grad F(x, y) = 2xb^2 * i + 2ya^2 * j [i and j are unit vectors (with hat)]
when the i [x] and j [y] components' magnitudes are equal, we obtain P.
Which is the point when we change regions, hence change the way how we draw (simply change
the roles of x and y). Change happens when a^2 * (y - 1/2) <= b^2 * (x + 1/2), provided that
a > b;

In our case we calculate points from 4th quadrant.
Implementation of Da Silva's algorithm.
*/

void draw_ellipse_hollow(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color)
{
    int size = width * height;
    if (a > b) {
        int dx = 0;
        int dy = b;
        int da = a * a; // double a, a is bigger than b
        int db = b * b; // double b
        // We first inspect 1st Region where slope is higher than -1 [remember sign]
        int decision = 4 * db - 4 * b * da + da; // generally (2x + 1)*b^2 + (-y + 1/4)*a^2

        int incr_e = 3 * db; // generally (2x + 3) * b^2 ; east
        int incr_se = 3 * db - 2 * b * da + 2 * da; // generally (2x + 3) * b^2 + (-2y + 2) * a^2 ; south-east

        while (db * (2 * dx + 2) < da * (2 * dy - 1)) {
            int hen = width * (cy - dy) + cx + dx;
            int duo = width * (cy - dy) + cx - dx;
            int trito = width * (cy + dy) + cx - dx;
            int tetart = width * (cy + dy) + cx + dx;

            set_color_in_bound(hen, cx, dx)
            set_color_in_bound(duo, cx, -dx)
            set_color_in_bound(trito, cx, -dx)
            set_color_in_bound(tetart, cx, dx)

            if (decision <= 0) { // outside positive
                decision += incr_e;
                incr_e += 2 * db;
                incr_se += 2 * db;
            } else {
                decision += incr_se;
                incr_e += 2 * db;
                incr_se += 2 * db + 2 * da;
                --dy;
            }
            ++dx;
        }

        decision = 4 * dx * db + db - 8 * dy * da + 4 * da;
        int incr_s = (-2 * dy + 3) * da; // south; generally (-2*y + 3) * a^2
        incr_se = (2 * dx + 2) * db + incr_s; // re-def: generally (2x + 2) * b^2 + south
        // Second region
        while (dy >= 0) {
            int hen = width * (cy - dy) + cx + dx;
            int duo = width * (cy - dy) + cx - dx;
            int trito = width * (cy + dy) + cx - dx;
            int tetart = width * (cy + dy) + cx + dx;

            set_color_in_bound(hen, cx, dx)
            set_color_in_bound(duo, cx, -dx)
            set_color_in_bound(trito, cx, -dx)
            set_color_in_bound(tetart, cx, dx)

            if (decision <= 0) {
                decision += incr_se;
                incr_se += 2 * da + 2 * db;
                incr_s += 2 * da;
                ++dx;
            } else {
                decision += incr_s;
                incr_se += 2 * da;
                incr_s += 2 * da;
            }
            --dy;
        }
    }
}


void draw_ellipse_fill(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color)
{
    // logic is as in rectangle and circle fill fn();
    if (a > b) {
        int dx = 0;
        int dy = b;
        int da = a * a; // double a, a is bigger than b
        int db = b * b; // double b
        // We first inspect 1st Region where slope is higher than -1 [remember sign]
        int decision = 4 * db - 4 * b * da + da; // generally (2x + 1)*b^2 + (-y + 1/4)*a^2

        int incr_e = 3 * db; // generally (2x + 3) * b^2 ; east
        int incr_se = 3 * db - 2 * b * da + 2 * da; // generally (2x + 3) * b^2 + (-2y + 2) * a^2 ; south-east

        while (db * (2 * dx + 2) < da * (2 * dy - 1)) {
            bresenham(pixels, height, width, cx + dx, cy - dy, cx - dx, cy - dy, color);
            bresenham(pixels, height, width, cx + dx, cy + dy, cx - dx, cy + dy, color);

            if (decision <= 0) { // outside positive
                decision += incr_e;
                incr_e += 2 * db;
                incr_se += 2 * db;
            } else {
                decision += incr_se;
                incr_e += 2 * db;
                incr_se += 2 * db + 2 * da;
                --dy;
            }
            ++dx;
        }

        decision = 4 * dx * db + db - 8 * dy * da + 4 * da;
        int incr_s = (-2 * dy + 3) * da; // south; generally (-2*y + 3) * a^2
        incr_se = (2 * dx + 2) * db + incr_s; // re-def: generally (2x + 2) * b^2 + south
        // Second region
        while (dy >= 0) {
            bresenham(pixels, height, width, cx + dx, cy - dy, cx - dx, cy - dy, color);
            bresenham(pixels, height, width, cx + dx, cy + dy, cx - dx, cy + dy, color);
            if (decision <= 0) {
                decision += incr_se;
                incr_se += 2 * da + 2 * db;
                incr_s += 2 * da;
                ++dx;
            } else {
                decision += incr_s;
                incr_se += 2 * da;
                incr_s += 2 * da;
            }
            --dy;
        }
    }
}

// greatest/highest common divisor/factor
int gcd(int a, int b)
{
    if (a == 0 && b == 0) return 0;
    if (a == b) return a;

    if (b > a) swap_int(&a, &b);

    while (a != 0 && b != 0) {
        int remainder=  a % b;
        a = b;
        b = remainder;
    }
    if (a != 0) return a;
    return b;
}

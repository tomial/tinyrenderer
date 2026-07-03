#include <cmath>
#include <type_traits>

#include "model.h"
#include "tgaimage.h"

constexpr TGAColor white = {255, 255, 255, 255};  // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

void line(int ax, int ay, int bx, int by, TGAImage& framebuffer,
          TGAColor color) {
    bool steep = std::abs(bx - ax) < std::abs(by - ay);
    if (steep) {
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax > bx) {
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    for (int x = ax; x <= bx; x++) {
        float t = (x - ax) / static_cast<float>(bx - ax);
        int y = std::round((by - ay) * t + ay);
        if (steep) {
            framebuffer.set(y, x, color);
        } else {
            framebuffer.set(x, y, color);
        }
    }
}

double signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

void triangle(int ax, int ay, int az, int bx, int by, int bz, int cx, int cy,
              int cz, TGAImage& framebuffer, TGAColor color) {
    int bbminx = std::min(std::min(ax, bx), cx);
    int bbminy = std::min(std::min(ay, by), cy);
    int bbmaxx = std::max(std::max(ax, bx), cx);
    int bbmaxy = std::max(std::max(ay, by), cy);
    double abc = signed_triangle_area(ax, ay, bx, by, cx, cy);
    // if (abc < 1) return;

#pragma omp parallel for
    for (int i = bbminx; i <= bbmaxx; i++) {
        for (int j = bbminy; j <= bbmaxy; j++) {
            double alpha = signed_triangle_area(i, j, bx, by, cx, cy) / abc;
            double beta = signed_triangle_area(i, j, cx, cy, ax, ay) / abc;
            double gamma = signed_triangle_area(i, j, ax, ay, bx, by) / abc;
            if (alpha < 0 || beta < 0 || gamma < 0) continue;
            if (alpha < 0.1 || beta < 0.1 || gamma < 0.1) {
                color[0] = alpha * az;
                color[1] = beta * bz;
                color[2] = gamma * cz;
                framebuffer.set(i, j, color);
            }
        }
    }
}

constexpr int width = 600;
constexpr int height = 600;
constexpr int half = width / 2;

// int map(double cord) {
//     return std::round(cord*half+half);
// }

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);

    int ax = 17, ay = 4, az = 255;
    int bx = 550, by = 390, bz = 255;
    int cx = 230, cy = 590, cz = 255;
    triangle(ax, ay, az, bx, by, bz, cx, cy, cz, framebuffer, white);

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}

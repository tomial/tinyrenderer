#include <cmath>
#include "tgaimage.h"
#include "model.h"

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

void line(int ax, int ay, int bx, int by, TGAImage &framebuffer, TGAColor color) {
    bool steep = std::abs(bx-ax) < std::abs(by-ay);
    if (steep) {
        std::swap(ax, ay);
        std::swap(bx, by);
    }
    if (ax>bx) {
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    for (int x=ax; x<=bx; x++) {
        float t = (x-ax) / static_cast<float>(bx-ax);
        int y = std::round((by-ay)*t + ay);
        if (steep) {
            framebuffer.set(y, x, color);
        } else {
            framebuffer.set(x, y, color);
        }
    }
}

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
    // ab: green
    // bc: blue
    // ca: red
    if (ay > by) { std::swap(ax, bx); std::swap(ay, by); }
    if (ay > cy) { std::swap(ax, cx); std::swap(ay, cy); }
    if (by > cy) { std::swap(bx, cx); std::swap(by, cy); }

    int segment_width = bx - ax;
    int total_width = cx - ax;

    for (int i = ay + 1; i < by; i++) {
        int x1 = std::round(ax + static_cast<double>(i - ay) / (by - ay) * segment_width);
        int x2 = std::round(ax + static_cast<double>(i - ay) / (cy - ay) * total_width);
        // framebuffer.set(x1, i, yellow);
        // framebuffer.set(x2, i, yellow);
        line(x1, i, x2, i, framebuffer, color);
    }

    segment_width = cx - ax;
    total_width = cx - bx;

    for (int i = by; i < cy; i++) {
        int x1 = std::round(ax + static_cast<double>(i - ay) / (cy - ay) * segment_width);
        int x2 = std::round(bx + static_cast<double>(i - by) / (cy - by) * total_width);
        // framebuffer.set(x1, i, yellow);
        // framebuffer.set(x2, i, yellow);
        line(x1, i, x2, i, framebuffer, color);
    }
}

constexpr int width  = 200;
constexpr int height = 200;
constexpr int half = width / 2;

// int map(double cord) {
//     return std::round(cord*half+half);
// }

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);
    triangle(  7, 45, 35, 100, 45,  60, framebuffer, red);
    triangle(120, 35, 90,   5, 45, 110, framebuffer, white);
    triangle(115, 83, 80,  90, 85, 120, framebuffer, green);
    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}


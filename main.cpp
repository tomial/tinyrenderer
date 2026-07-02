#include <cmath>
#include <type_traits>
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

double signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    return (bx-ax)*(cy-ay) - (by-ay)*(cx-ax);
}

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
    int bbminx = std::min(std::min(ax, bx), cx);
    int bbminy = std::min(std::min(ay, by), cy);
    int bbmaxx = std::max(std::max(ax, bx), cx);
    int bbmaxy = std::max(std::max(ay, by), cy);
    double abc = signed_triangle_area(ax, ay, bx, by, cx, cy);
    if (abc < 1) return;

    #pragma omp parallel for
    for(int i = bbminx; i <= bbmaxx; i++) {
        for (int j = bbminy; j <= bbmaxy; j++) {
            double alpha = signed_triangle_area(i, j, bx, by, cx, cy) / abc;
            double beta = signed_triangle_area(i, j, cx, cy, ax, ay) / abc;
            double gamma = signed_triangle_area(i, j, ax, ay, bx, by) / abc;
            if (alpha < 0 || beta < 0 || gamma < 0) continue;
            framebuffer.set(i, j, color);
        }
    }
}

constexpr int width  = 600;
constexpr int height = 600;
constexpr int half = width / 2;

int map(double cord) {
    return std::round(cord*half+half);
}

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);
    Model m{};
    read_model(m, "./obj/diablo3_pose/diablo3_pose.obj");

    for (size_t i = 0; i < m.f.size(); i += 3) {
      int i0 = m.f[i] - 1;
      int i1 = m.f[i+1] - 1;
      int i2 = m.f[i+2] - 1;
      TGAColor rnd;
      for (int c=0; c<3; c++) rnd[c] = std::rand()%255;
      triangle(map(m.v[i0].x), map(m.v[i0].y), map(m.v[i1].x), map(m.v[i1].y), map(m.v[i2].x), map(m.v[i2].y), framebuffer, rnd);
    }

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}

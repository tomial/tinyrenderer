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

constexpr int width  = 1000;
constexpr int height = 1000;
constexpr int half = width / 2;

int map(double cord) {
  return std::round(cord*half+half);
}

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);

    Model m {};
    read_model(m, "./obj/diablo3_pose/diablo3_pose.obj");

    for (const vec3 &v : m.v) {
      // std::cout << std::round(v.x*half+half) << ", " << std::round(v.y*half+half) << std::endl;
      framebuffer.set(map(v.x), map(v.y), red);
    }

    for (size_t i = 0; i < m.f.size(); i += 3) {
      int i0 = m.f[i] - 1;
      int i1 = m.f[i+1] - 1;
      int i2 = m.f[i+2] - 1;
      line(map(m.v[i0].x), map(m.v[i0].y), map(m.v[i1].x), map(m.v[i1].y), framebuffer, white);
      line(map(m.v[i1].x), map(m.v[i1].y), map(m.v[i2].x), map(m.v[i2].y), framebuffer, white);
      line(map(m.v[i2].x), map(m.v[i2].y), map(m.v[i0].x), map(m.v[i0].y), framebuffer, white);
    }
    
    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}


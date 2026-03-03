#include <string>
#include <vector>
#include "geometry.h"

using std::string;

struct Model {
  std::vector<vec3>v = {};
  std::vector<int>f = {};
};

struct dot {
  int x, y, z;
};

int read_model(Model &model, string path);


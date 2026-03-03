#include "model.h"
#include <fstream>

int read_model(Model &model, string path) {
  std::ifstream file(path);
  if (!file.is_open()) {
    std::cerr << "failed to open model with path " << path << std::endl;
    return 1;
  }

  std::string line;
  int a, b, c;
  int ignore;

  while(std::getline(file, line)) {
    if (line.empty()) continue;
    switch (line.at(0)) {
      case 'v': {
        if (line.at(1) == ' ') {
          vec3 tmp;
          sscanf(line.c_str(), "v %lf %lf %lf", &tmp.x, &tmp.y, &tmp.z);
          model.v.push_back(tmp);
        }
        break;
      }
      case 'f': {
        sscanf(line.c_str(), "f %d/%d/%d %d/%d/%d %d/%d/%d", &a, &ignore, &ignore, &b, &ignore, &ignore, &c, &ignore, &ignore);
        model.f.push_back(a);
        model.f.push_back(b);
        model.f.push_back(c);
        break;
      }
      default:
        break;
    }
  }

  return 0;
}

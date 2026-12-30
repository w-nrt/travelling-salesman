#include "tsp_solver.h"

float dist_euclidienne(float a, float b, float c, float d)
{
  return sqrt(pow((a - c), 2) + pow((b - d), 2));
}

#include "tsp_solver.h"

float dist_euclidienne_arrondie(float a, float b, float c, float d)
{
  return round(sqrt(pow((a - c), 2) + pow((b - d), 2)));
}

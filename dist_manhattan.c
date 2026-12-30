#include "tsp_solver.h"

float dist_manhattan(float a, float b, float c, float d)
{
  return fabsf(a - b) + fabsf(c - d); // fabsf est utilisé pour faire un abs sur un flottant.
}

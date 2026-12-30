#include "tsp_solver.h"

float calc_dist_tot(float tab[][2], int nb_coord, float (*predicat)(float, float, float, float))
{
    float dist = 0; 
    for (int i = 1; i < nb_coord; i++)
    {
        dist += predicat(tab[i - 1][0], tab[i - 1][1], tab[i][0], tab[i][1]);
    }
    return dist;
}

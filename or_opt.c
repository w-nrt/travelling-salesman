#include "tsp_solver.h"

void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float))
{
    float dist, optimal_dist = 0, tableau_optimal[nb_coord][2];
    int position_pair = 1; // 1 car on ne touche jamais au point de départ
    int pos_a, pos_b;      // Les deux positions qui remplacent current_pair

    dist = calc_dist_tot(tableau, nb_coord, predicat);
    optimal_dist = dist;

    // Le tableau optimal est le tableau par défaut au début
    for (int i = 0; i < nb_coord; i++)
    {
        tableau_optimal[i][0] = tableau[i][0];
        tableau_optimal[i][1] = tableau[i][1]; 
    }

    // on procède aux insertions des paires de la façon suivante:
     
    for (int i = 0; i < nb_coord / 2; i++)
    {
        //on utilise les indices de la pair
        pos_a = position_pair;
        pos_b = position_pair + 1;

        for (int j = 0; j < nb_coord - 2; j++)
        {
           
            inserer_oropt(pos_a, pos_b, j, nb_coord, tableau);

            if ((dist = calc_dist_tot(tableau, nb_coord, predicat)) < optimal_dist)
            {
                optimal_dist = dist;
            
        }
// Le tableau principal devient le tableau optimal a chaque fin d'étape pour trouver la prochaine position la plus optimale

for (int i = 0; i < nb_coord; i++)
    {
        tableau[i][0] = tableau_optimal[i][0];
        tableau[i][1] = tableau_optimal[i][1]; 
    }
        position_pair++;
    }

printf("La distance optimale est de: %lf\n",  optimal_dist);

}

}
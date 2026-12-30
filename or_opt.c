#include "tsp_solver.h"

void or_opt(float tableau[][2], int nb_coord, float (*predicat)(float, float, float, float))
{
    float dist, optimal_dist;
    float tableau_optimal[nb_coord][2];
    int position_pair = 1; // 1 car on ne touche jamais au point de départ (indice 0)
    int pos_a, pos_b;

    dist = calc_dist_tot(tableau, nb_coord, predicat);
    optimal_dist = dist;

    printf("Distance initiale : %f\n", dist);

    // Le tableau optimal est le tableau par défaut au début
    for (int k = 0; k < nb_coord; k++)
    {
        tableau_optimal[k][0] = tableau[k][0];
        tableau_optimal[k][1] = tableau[k][1];
    }


    // On teste chaque paire consécutive (de l'indice 1 jusqu'à nb_coord - 2)
    while (position_pair < nb_coord - 1)
    {
        // On teste chaque position d'insertion j (en commençant à 1 pour préserver l'indice 0)
        for (int j = 1; j < nb_coord - 1; j++)
        {
            // On part toujours du meilleur tableau connu avant de tester un nouveau mouvement
            for (int k = 0; k < nb_coord; k++)
            {
                tableau[k][0] = tableau_optimal[k][0];
                tableau[k][1] = tableau_optimal[k][1];
            }

            pos_a = position_pair;
            pos_b = position_pair + 1;

            inserer_oropt(&pos_a, &pos_b, j, nb_coord, tableau);

            dist = calc_dist_tot(tableau, nb_coord, predicat);
            if (dist < optimal_dist)
            {
                optimal_dist = dist;

                // NE PAS OUBLIER : sauvegarder le nouveau meilleur tableau !
                for (int k = 0; k < nb_coord; k++)
                {
                    tableau_optimal[k][0] = tableau[k][0];
                    tableau_optimal[k][1] = tableau[k][1];
                }
            }
        }
        position_pair++;
    }



    // On remet le meilleur résultat final dans tableau pour que le main puisse l'utiliser
    for (int k = 0; k < nb_coord; k++)
    {
        tableau[k][0] = tableau_optimal[k][0];
        tableau[k][1] = tableau_optimal[k][1];
    }

    printf("La distance optimale est de : %f\n", optimal_dist);
}
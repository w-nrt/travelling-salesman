#include "tsp_solver.h"


void inserer_oropt(int *pos_a, int *pos_b, int n, int nb_coord, float tab[][2]) 
{
    int a = *pos_a;
    int b = *pos_b;

    // Sécurités : indices valides et on ne dépasse pas avec n+1
    if (a < 0 || b >= nb_coord || b != a + 1 || n < 0 || n >= nb_coord - 1 || a == n) {
        return;
    }

    // 1. Sauvegarder la paire (les 2 coordonnées X et Y !)
    float pa[2] = { tab[a][0], tab[a][1] };
    float pb[2] = { tab[b][0], tab[b][1] };

    if (n < a) {
        // On déplace la paire vers la GAUCHE : on décale tout ce qui est entre n et a-1 de +2 vers la droite
        for (int i = a - 1; i >= n; i--) {
            tab[i + 2][0] = tab[i][0];
            tab[i + 2][1] = tab[i][1];
        }
    } else {
        // On déplace la paire vers la DROITE (n > a) : on décale tout ce qui est entre b+1 et n+1 de -2 vers la gauche
        for (int i = b + 1; i <= n + 1; i++) {
            tab[i - 2][0] = tab[i][0];
            tab[i - 2][1] = tab[i][1];
        }
    }

    // 3. Insérer la paire à sa nouvelle place
    tab[n][0] = pa[0];
    tab[n][1] = pa[1];
    tab[n + 1][0] = pb[0];
    tab[n + 1][1] = pb[1];

    // Mettre à jour les positions
    *pos_a = n;
    *pos_b = n + 1;

    printf("Insertion effectuée : (%f, %f) et (%f, %f) insérés à la position %d\n", pa[0], pa[1], pb[0], pb[1], n);
}
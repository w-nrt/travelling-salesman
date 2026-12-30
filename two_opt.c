#include "tsp_solver.h"

void two_opt(float tableau[][2], float tab_dist[], int nb_coord, float (*predicat)(float, float, float, float))
{
  float temp = 0;
  float a, b, c, d = 0; // Ici on va sauvegarder les distances.
  int x, y = 0;
  int k, l = 0;
  int verif1 = 0;
  int verif2 = 1;
  while (verif1 || verif2)
  {
    verif2 = 0;
    for (int i = 0; i <= nb_coord - 1; i++)
    { // Au départ, on a: a = tab[0] et b = tab[1].
      if (i == nb_coord - 1)
      {        // Si on est à la fin du tableau, alors a n'aura aucun problème mais b devra être égal à tab[0], pareil pour c et d.
        x = 0; // On sauvegarde déjà une valeur de x pour le swap plus tard, sinon on devrait refaire des conditions if similaire ce qui est inutile.
      }
      else
      {
        x = i + 1;
      }

      for (int j = 0; j <= nb_coord - 1; j++)
      {
        while ((j >= i - 1) && (j <= i + 1))
        { // Tant que j est au alentours de i, on l'augmente car on veut éviter d'avoir les même valeurs de i et de j.
          j++;
        }
        if (j == nb_coord - 1)
        {
          y = 0;
        }
        else
        {
          y = j + 1;
        }
        a = tab_dist[i];                                                          // Distance entre a et b.
        b = predicat(tableau[i][0], tableau[i][1], tableau[j][0], tableau[j][1]); // Distance entre a et c.
        c = tab_dist[j];                                                          // Distance entre c et d.
        d = predicat(tableau[x][0], tableau[x][1], tableau[y][0], tableau[y][1]); // Distance entre b et d.

        if ((b + d) < (a + c))
        { // Si on remplie bel et bien la condition du two-opt
          // printf("b+d:%f\n", b+d);
          // printf("a+c:%f\n", a+c);
          temp = tableau[x][0]; // Dans le tableau, on swap b et c
          tableau[x][0] = tableau[j][0];
          tableau[j][0] = temp;

          temp = tableau[x][1];
          tableau[x][1] = tableau[j][1];
          tableau[j][1] = temp;

          tab_dist[i] = b; // On oublie pas d'aussi changer les valeurs de distance.
          tab_dist[j] = d;

          if (!(i + 2 == j || ((i == nb_coord - 1) && (j == 1)) || ((i == nb_coord - 2) && (j == 0))))
          { // S'il existe bel et bien des valeurs entre c et b, on fait attention à ce qu'il y a bien des valeurs quand i est à la limite du tableau.
            if (i == nb_coord - 2)
              (k = 0); // k doit commencer à i+2, c'est-à-dire la première valeur entre c et b, mais si on est à la fin du tab, il faut faire attention à ne pas dépasser.
            else
            {
              if (i == nb_coord - 1)
                (k = 1);
              else
              {
                k = i + 2; // Sinon tout est ok.
              }
            }

            if (j == 0)
              (l = nb_coord - 1); // Même chose inversée pour l, il commence à j-1, la dernière valeur entre c et b.
            else
            {
              l = j - 1;
            }
            while ((k != l) && (k + 1 != l) && (k - 1 != l) && ((k == nb_coord - 1) && (l == 0)) && ((k == 0) && (l == nb_coord - 1)))
            { // On swap toutes les valeurs entre b et c, on s'arrête quand k et l sont adjascents ou égaux (Dans ce cas le swap est fini).
              printf("Valeur de k: %d\n, Valeur de l: %d\n", k, l);
              temp = tableau[k][0];
              tableau[k][0] = tableau[l][0];
              tableau[l][0] = temp;

              temp = tableau[k][1];
              tableau[k][1] = tableau[l][1];
              tableau[l][1] = temp;

              temp = tab_dist[k];
              tab_dist[k] = tab_dist[l];
              tab_dist[l] = temp;
              if (k == nb_coord - 1)
                (k = 0);
              else
              {
                k++;
              }
              if (l == 0)
                (l = nb_coord - 1);
              else
              {
                l--; // Note: On aurait pu remplacer l par j-1 mais le problème c'est qu'en baissant j on cause des problèmes sur la deuxième boucle for plus haut.
              }
            }
          }
          verif1 = 1;
          dist_totale_printer(tab_dist, nb_coord);
        }
        else
        {
          (verif1 = 0);
          // printf("Aucune solution two-opt trouvée pour cette boucle.\n");
        }
      }
    }
  }
}

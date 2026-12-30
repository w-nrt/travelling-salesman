#include "tsp_solver.h"

void lire_ligne(char *fgetsortie, char *sortie)
{
  if (fgetsortie == NULL || sortie == NULL)
  {
    printf("Erreur: fgetsortie ou sortie NULL\n");
    return;
  }
  int i = 0;
  int j = 0;
  while (fgetsortie[i] != ':')
  { // Tant qu'on a pas de :, on continue d'aller plus loin
    i++;
  }
  i++; // Sinon on récupére le :
  i++; // Sinon on récupére l'espace
  while (fgetsortie[i] != '\n' && fgetsortie[i] != '\0')
  { // Tant qu'on n'a pas un retour à la ligne et on a pas un vide, on insert le contenu de c dans instance->truc.
    sortie[j++] = fgetsortie[i];
    i++;
  }
  sortie[j] = '\0'; // A la fin de instance->truc, on rajoute un bout vide sinon il peut déconner avec le reste du tableau pas utilisé dans instance->truc.
}

#include "tsp_solver.h"

int compter_nombre_de_fichiers(const char *repertoire)
{
  DIR *dir = opendir(repertoire);
  if (dir == NULL)
  {
    perror("Erreur d'ouverture du répertoire\n");
    return -1;
  }

  int count = 0;
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL)
  {
    const char *dot = strrchr(entry->d_name, '.'); // si finis pas avec tsp
    if (dot && strcmp(dot, ".tsp") == 0)
    {
      count++;
    }
  }

  closedir(dir);
  return count;
}

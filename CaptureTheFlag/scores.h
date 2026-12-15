#ifndef SCORES_H
#define SCORES_H
#include "type.h"
#include "constantes.h"
#include <vector>
std::vector<score> chargerScores (const std::string & nomFichier);
void ajouterScore (std::vector<score> & listeScores, const score & nouveauScore);
bool comparer(const score & a, const score &b);
bool sauvegarderScores (const std::string & nomFichier, const std::vector<score> & listeScores);

#endif // SCORES_H

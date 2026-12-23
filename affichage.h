#include "type.h"
#include <vector>

#ifndef AFFICHAGE_H
#define AFFICHAGE_H

void afficheMatrice2D (const matrice2D & mat);

void afficheMatrice2DJour (const matrice2D & mat, unsigned & vision);

void couleur (const unsigned & coul);

void clearScreen ();

void afficherTop10 (const std::vector<score> & listeScores);
#endif // AFFICHAGE_H

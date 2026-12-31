#include "alleretour.h"
#include "modejeu.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"

void ppalAlleRetour() {
    position pos;
    matrice2D mat;
    genererLabyrinthe(mat, 15, 15);
    ushort nbCoup = 0;

    pos = {1, 0};
    while (pos.ordonnee < mat.size() - 1) {
        clearScreen();
        afficheMatrice2D(mat);
        bougeJeton(mat, pos, nbCoup);
    }
    while(pos.ordonnee > 0){
        clearScreen();
        afficheMatrice2D(mat);
        bougeJeton(mat, pos, nbCoup);
    }

    clearScreen();
    afficheMatrice2D(mat);
    std::cout << "Bravo ! Sortie atteinte en " << nbCoup << " coups." << std::endl;
}

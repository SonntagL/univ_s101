#include "versus.h"
#include "modejeu.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"
void ppalModeVersus(){
    position pos1;
    position pos2;
    matrice2D labyrinthe;
    genererLabyrinthe2J(labyrinthe, 31, 31);
    ushort nbCoup1 = 0;
    ushort nbCoup2 = 0;

    pos1 = {1,0};
    pos2 = {3,0};
    while (pos1.ordonnee < labyrinthe.size() - 1 && pos2.ordonnee < labyrinthe.size() -1) {
        clearScreen();
        afficheMatrice2D(labyrinthe);
        bougeJetonModeVersus(labyrinthe,pos1,pos2,nbCoup1,nbCoup2);

    }
    clearScreen();
    afficheMatrice2D(labyrinthe);
    std::cout << "Bravo ! Le joueur1 est sortie le premier " << nbCoup1 << " coups." << std::endl;
}

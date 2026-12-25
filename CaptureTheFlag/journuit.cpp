#include "journuit.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"

void ppalJourNuit() {
    position pos;
    pos = {1,1};
    unsigned nbLignes = 0;
    unsigned nbColonnes = 0;
    unsigned vision  = 5;

    std::cout << "Entrez le nombre de lignes (minimum 5) : ";
    std::cin >> nbLignes;

    std::cout << "Entrez le nombre de colonnes (minimum 5) : ";
    std::cin >> nbColonnes;

    if (nbLignes < 5) nbLignes = 5;
    if (nbColonnes < 5) nbColonnes = 5;

    if (nbLignes % 2 == 0) {
        ++nbLignes;
        std::cout << "(Ajustement a " << nbLignes << " lignes pour un cadre regulier)\n";
    }
    if (nbColonnes % 2 == 0) {
        ++nbColonnes;
        std::cout << "(Ajustement a " << nbColonnes << " colonnes pour un cadre regulier)\n";
    }

    matrice2D labyrinthe;
    genererLabyrinthe(labyrinthe, nbLignes, nbColonnes);
    ushort nbCoup = 0;

    pos = {1, 0};
    while (pos.ordonnee < labyrinthe.size() - 1) {
        clearScreen();
        afficheMatrice2DJour(labyrinthe,vision);
        bougeJeton(labyrinthe, pos, nbCoup);
    }

    clearScreen();
    afficheMatrice2D(labyrinthe);
    std::cout << "Bravo ! Sortie atteinte en " << nbCoup << " coups." << std::endl;
}
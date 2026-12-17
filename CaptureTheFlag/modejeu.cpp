#include "modejeu.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"

void ppal(matrice2D & mat, position & pos) {
    ushort nbCoup = 0;

    pos = {1, 0};
    while (pos.ordonnee < mat.size() - 1) {
        clearScreen();
        afficheMatrice2D(mat);
        bougeJeton(mat, pos, nbCoup);
    }

    clearScreen();
    afficheMatrice2D(mat);
    std::cout << "Bravo ! Sortie atteinte en " << nbCoup << " coups." << std::endl;
}


void ppalAlleRetour(matrice2D & mat, position & pos) {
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


void modeAlleRetour(){
    position pos;
    pos = {1,1};
    matrice2D labyrinthe;
    genererLabyrinthe(labyrinthe, 15, 15);
    afficheMatrice2D(labyrinthe);
    ppalAlleRetour(labyrinthe,pos);
}
void modeAleatoire(){
    position pos;
    pos = {1,1};
    unsigned nbLignes = 0;
    unsigned nbColonnes = 0;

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
    afficheMatrice2D(labyrinthe);
    ppal(labyrinthe,pos);
}


void choixMode(){
    unsigned choix;
    couleur(kRouge);
    std::cout << "Modes de jeu disponible : "<< std::endl;
    couleur(kReset);
    std::cout << "1 : Aleatoire : choisissez le nombre de ligne et colonnes pour générer un labyrinthe aléatoire" << std::endl;
    std::cout << "2 : Allé-Retour : le joueur doit atteindre le drapeau et revenir à sa position inititiale dans un labyrinthe 15 par 15" << std::endl;
    std::cout <<std::endl;
    std::cin >> choix;
    clearScreen();
    switch(choix){
    case 1:
        modeAleatoire();
    case 2:
        modeAlleRetour();
    default:
        std::cout << "Ceci n'est pas un choix valide.";
    }

    /*if (choix == 1){      //échangé pour un switch-case
        modeAleatoire();
    }
    else if(choix == 2){
        modeAlleRetour();
    }*/

}
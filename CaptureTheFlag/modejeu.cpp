#include "modejeu.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"
#include "aleatoire.h"
#include "versus.h"
#include "alleretour.h"
#include "journuit.h"
#include "campagne.h"


void choixMode(){
    unsigned choix;
    couleur(kRouge);
    std::cout << "Modes de jeu disponible: "<< std::endl;
    couleur(kReset);
    std::cout << "1 : Aleatoire : choisissez le nombre de ligne et colonnes pour générer un labyrinthe aléatoire" << std::endl;
    std::cout << "2 : Allé-Retour : le joueur doit atteindre le drapeau et revenir à sa position inititiale dans un labyrinthe 15 par 15" << std::endl;
    std::cout << "3 : Versus : deux joueurs dans le même labyrinthe, le premier à trouver la sortie est le gagnant"<< std::endl;
    std::cout << "4 : JourNuit : Visilbité restreinte"<< std::endl;
    std::cout << "5 : Campagne : Jouer aux niveaux 1 à 7" << std::endl;
    std::cout <<std::endl;
    std::cin >> choix;
    clearScreen();
    if (choix == 1){
        ppal();
    }
    else if(choix == 2){
        ppalAlleRetour();
    }
   else if (choix == 3){
        ppalModeVersus();
    }
    else if(choix == 4){
        ppalJourNuit();
    }
    else if(choix == 5){
        ppalModeCampagne();
    }
 }
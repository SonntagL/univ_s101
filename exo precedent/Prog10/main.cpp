#include <iostream>
#include <istream>
#include <fstream>
#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
#include <string>
#include <cctype>
#include <map>

#include <constantes.h>
#include <type.h>
#include <affichage.cpp>
#include <jeu.cpp>
#include <labyrinthe.cpp>

/*!
 * \file main.cpp
 * \author Sonntag Lukas
 * \date jj/mm/aaaa
 * \brief description
 * \version 1.0
 * \bug ...
 */

using namespace std;


//========= BOUCLE PRINCIPALE ============
void ppal(position &posJoueur, position &posDrapeau, matrice2D &map, ushort &nbCoups, unsigned &hauteur, unsigned &largeur, string & pathNiveau){

    //genererLabyrinthe(map,hauteur,largeur,posJoueur,posDrapeau);

    while (posJoueur != posDrapeau){

        afficheMatrice2D(map, paramCustom);

        char entreeJoueur;
        entreeJoueur = getch();

        bougeJeton(map,entreeJoueur,posJoueur, nbCoups, paramCustom);

        clearScreen();
    }
}

//============ MAIN ======================
int main(){
    srand(time(NULL));
    srand(time({}));
    matrice2D carteJeu;
    position posJoueur;
    position posDrapeau;
    ushort nombreDeCoups=0;
    string pathConfig="Config.yaml";
    unsigned menuSelect=2;
    unsigned larg=12;
    unsigned haut=6;
    string pathNiveau="niveau1.yaml";

    cout << "Fichier de config '.yaml' : " ;
    //cin >> pathConfig;
    chargerConfigYAML(pathConfig);

    cout << "1. Labyrinthe aléatoire" << endl << "2. Charger un niveau YAML" << endl << "> ";
    cin >> menuSelect;

    switch(menuSelect){
    case 1:
        larg=(rand()%10)+5;
        haut=(rand()%10)+5;
        genererLabyrinthe(carteJeu,haut,larg,posJoueur,posDrapeau);
        break;
    case 2:
        cout << "entrer nom du fichier '.yaml' : " ;
        //cin >> pathNiveau;
        initJeuFichier(pathNiveau, posJoueur, posDrapeau, carteJeu, haut, larg);
        break;
    }
    ppal(posJoueur, posDrapeau, carteJeu, nombreDeCoups, haut, larg, pathNiveau);







    cout << "Félicitation !" << endl;
    cout << "Vous avez atteint le drapeau en " << nombreDeCoups << " coups !" << endl << endl;


    return 0;
}
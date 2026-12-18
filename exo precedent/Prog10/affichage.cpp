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

using namespace std;

void couleur (const unsigned & coul, char selection) {
    switch(selection){
    case 'b':
        cout << "\033[" << coul+10 <<"m";
        break;
    default:
        cout << "\033[" << coul <<"m";
        break;
    }
}

void clearScreen () {
    cout << "\033[H\033[2J";
}

void afficheMatrice2D (const matrice2D & mat, parametres parametresCustom){
    //cette fonction encadre la grille avec des - et des |, et affiche le joueur en rouge (KRouge) et le drapeau en bleu (KBleu).
    //Observez le rendu sur une grille rectangulaire : les bordures horizontales ont-elles la bonne longueur ? Corrigez le bug.

    for(unsigned i=4; i<mat[i].size(); ++i)
        cout << '-';
    cout << endl;

    for(unsigned i=0; i<mat.size(); ++i){
        cout << '|';

        for(unsigned j=0; j<mat[i].size(); ++j){
            if(mat[i][j]==parametresCustom.symboleJoueur1)
                couleur(parametresCustom.couleurJoueur, 0);
            if(mat[i][j]==parametresCustom.symboleDrapeau)
                couleur(parametresCustom.couleurDrapeau, 0);
            if(mat[i][j]==parametresCustom.symboleMur)
                couleur(parametresCustom.couleurMur, 0);

            cout << mat[i][j];

            couleur(kNoir, 0);
        }


        cout << '|' << endl;
    }

    for(unsigned i=4; i<mat[i].size(); ++i)
        cout << '-';
    cout << endl;
}

void afficherLabyrinthe(const matrice2D& labyrinthe) {
    for (const ligne& uneLigne : labyrinthe) {
        for (char cellule : uneLigne) {
            cout << cellule;
        }
        cout << '\n';
    }
}

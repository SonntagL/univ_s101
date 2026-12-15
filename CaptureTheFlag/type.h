#ifndef TYPE_H
#define TYPE_H
#include <iostream>
#include <vector>
#include <termios.h>
#include <unistd.h>
#include <stack>
#include <random>
#include <algorithm>

struct parametres {
    char kToucheHautDefaut   = 'z';   // ex: 'z'
    char kToucheBasDefaut    = 's';    // ex: 's'
    char kToucheGaucheDefaut = 'a'; // ex: 'a'
    char kToucheDroiteDefaut = 'e'; // ex: 'e'
};
const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'Y';
constexpr char kMur    = '#';
constexpr char kVide = ' ';
constexpr char kSymboleArrive = 'O';
typedef std::vector<char> ligne;        // un type représentant une ligne de la grille
typedef std::vector<ligne> matrice2D;   // un type représentant la grille

struct position {
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille

struct score {std::string pseudo;unsigned nbCoups;std::string niveau; // ex: "niveau1.yaml" ou "Aleatoire 11x11"
};


#endif // TYPE_H

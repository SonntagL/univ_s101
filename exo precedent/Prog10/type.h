#ifndef TYPE_H
#define TYPE_H

#include <string>
#include <vector>

typedef std::vector <char> ligne; // un type représentant une ligne de la grille
typedef std::vector <ligne> matrice2D; // un type représentant la grille

struct position {
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille



/*struct parametres {
    char toucheHaut   = kToucheHautDefaut;
    char toucheBas    = kToucheBasDefaut;
    char toucheGauche = kToucheGaucheDefaut;
    char toucheDroite = kToucheDroiteDefaut;

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kVide;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
};*/


#endif // TYPE_H


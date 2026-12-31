#include <map>
#include <string>
#include "type.h"
#ifndef CONSTANTES_H
#define CONSTANTES_H
const parametres kParametresDefaut;
const std::map<std::string, char> kConfigDefaut = {
    {"toucheHaut",     kParametresDefaut.kToucheHautDefaut},
    {"toucheBas",      kParametresDefaut.kToucheBasDefaut},
    {"toucheGauche",   kParametresDefaut.kToucheGaucheDefaut},
    {"toucheDroite",   kParametresDefaut.kToucheDroiteDefaut},
    {"symboleJoueur",  kSymboleJoueur1},
    {"symboleDrapeau", kMur}
};


const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);


const char symboleJoueur1  = kSymboleJoueur1;
const char symboleJoueur2 = kSymboleJoueur2;
const char symboleDrapeau = kSymboleArrive;
const char symboleMur     = kMur;
const char symboleVide    = kVide;

const unsigned couleurJoueur  = kRouge;
const unsigned couleurDrapeau = kBleu;
const unsigned couleurMur     = kMagenta;


bool operator ==(const position &pos1,
                const position &pos2){
    return (pos1.abscisse == pos2.abscisse &&
            pos1.ordonnee == pos2.ordonnee);
}
bool operator !=(const position &pos1,
                const position &pos2){
    return (pos1.abscisse != pos2.abscisse ||
            pos1.ordonnee != pos2.ordonnee);
}
#endif // CONSTANTES_H
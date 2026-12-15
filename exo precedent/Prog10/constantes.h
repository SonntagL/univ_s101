#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <type.h>
#include <string>
#include <map>

const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';

const char kToucheHautDefaut = 'z';
const char kToucheBasDefaut = 's';
const char kToucheGaucheDefaut = 'q';
const char kToucheDroiteDefaut = 'd';


std::map<std::string, char> paramParDefaut{
    {"toucheHaut",kToucheHautDefaut},
    {"toucheBas",kToucheBasDefaut},
    {"toucheDroite",kToucheDroiteDefaut},
    {"toucheGauche",kToucheGaucheDefaut},
    {"symboleJoueur1",kSymboleJoueur1},
    {"symboleArrivee",kSymboleArrivee},
    {"symboleMur",kMur},
    {"symboleChemin",kVide},
    {"couleurJoueur",kRouge},
    {"couleurDrapeau",kBleu},
    {"couleurMur",kMagenta}
};

std::map<std::string, char> paramCustom{};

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
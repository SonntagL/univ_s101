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

map<string, char> chargerConfigYAML(const string & nomFichier,
                                    const map<string, char> & configDefaut){
    ifstream ifs (nomFichier);

    if (!ifs.is_open()) return configDefaut;
    map<string, char> config = configDefaut;

    while(ifs.is_open()){
        string ligne;
        getline(ifs, ligne);

        if(ifs.eof()) break;

        //cout << ligne << endl;

        unsigned tmp=ligne.find(':');

        string cle = ligne.substr(0, tmp);
        char touche = ligne.substr(tmp+1, tmp+1)[0];

        config[cle] = touche;
    }
    return config;
}



// Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}

void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & positionDrapeau) {
    mat.clear();
    mat.resize(nbligne, ligne(nbColumn));

    positionJoueur={0,0};
    positionDrapeau={nbColumn-1,nbligne-1};

    for(unsigned i=0; i<mat.size(); ++i){
        for(unsigned j=0; j<mat[i].size(); ++j){
            mat[i][j]=kVide;
        }
    }
    mat[positionJoueur.ordonnee][positionJoueur.abscisse]=kSymboleJoueur1;
    mat[positionDrapeau.ordonnee][positionDrapeau.abscisse]=kSymboleArrivee;
}


void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup, map<string,char> &paramCustom){
    //Que se passe-t-il si le joueur tente de sortir des limites de la grille (par exemple aller à droite alors qu’il est déjà sur la dernière colonne, ou monter depuis la ligne 0) ? Corrigez la fonction pour empêcher toute sortie de grille.
    //Vérifiez également la gestion des majuscules et le comptage du nombre de coups (nbCoup).

    position oldPos = pos;
    deplacement=tolower(deplacement);
    mat[pos.ordonnee][pos.abscisse]=kVide;

    if (deplacement==paramCustom["toucheGauche"] &&
        (pos.abscisse>0 && (mat[pos.ordonnee][pos.abscisse-1]!=kMur))){
        --pos.abscisse;
    }
    else if (deplacement==paramCustom["toucheDroite"] &&
               (pos.abscisse>0 && (mat[pos.ordonnee][pos.abscisse+1]!=kMur))){
        ++pos.abscisse;
    }
    else if (deplacement==paramCustom["toucheHaut"] &&
             (pos.abscisse>0 && (mat[pos.ordonnee-1][pos.abscisse]!=kMur))){
        --pos.ordonnee;
    }
    else if (deplacement==paramCustom["toucheBas"] &&
             (pos.abscisse>0 && (mat[pos.ordonnee+1][pos.abscisse]!=kMur))){
        ++pos.ordonnee;
    }

    if(oldPos!=pos)
        ++nbCoup;

    mat[pos.ordonnee][pos.abscisse]=kSymboleJoueur1;
    //afficheMatrice2D(mat);
}

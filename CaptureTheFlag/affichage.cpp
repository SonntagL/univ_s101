#include "type.h"
#include "constantes.h"
#include "affichage.h"
#include <vector>

void afficheMatrice2D (const matrice2D & mat){
    couleur(kMagenta);
    for(size_t i = 0; i< mat.size();++i){
        std::cout  << std::endl;
        for(size_t j = 0 ; j < mat[i].size();++j){
            if (mat[i][j] == kSymboleJoueur1) {
                couleur(kRouge);
                std::cout << mat[i][j];
                couleur(kReset);
                std::cout << '|';
            }
            else if (mat[i][j] == kMur){
                couleur(kMagenta);
                std::cout << "#";
                couleur(kNoir);
                std::cout << '|';
            }
            else if(mat[i][j] == symboleJoueur2) {
                couleur(kCyan);
                std::cout << mat[i][j];
                couleur(kReset);
                std::cout << '|';
            }


            else if (mat[i][j] == kSymboleArrive){
                couleur(kReset);
                couleur(kBleu);
                std::cout << 'S';
                couleur(kMagenta);
                couleur(kReset);
                std::cout<< '|';

            }
            else {
                std::cout << kVide ;
                couleur(kNoir);
                std::cout << '|';
            }
        }
    }


    std::cout << std::endl;
}

void afficheMatrice2DJour (const matrice2D & mat, unsigned & vision) {
    position posJoueur;
    position posJoueurDeb;
    position posJoueurFin;


    for (size_t i {0} ; i < mat.size() ; i++) {
        for (size_t j {0} ; j < mat[0].size() ; j++) {
            if (mat[i][j] == kSymboleJoueur1) {
                posJoueur.ordonnee = i;
                posJoueur.abscisse = j;
            }
        }
    }
    if (posJoueur.abscisse < vision)
        posJoueurDeb.abscisse = 0;
    else
        posJoueurDeb.abscisse = posJoueur.abscisse - 5;
    if (posJoueur.abscisse > mat[0].size()-5)
        posJoueurFin.abscisse = mat[0].size()-1;
    else
        posJoueurFin.abscisse = posJoueur.abscisse + 5;

    if (posJoueur.ordonnee < vision)
        posJoueurDeb.ordonnee = 0;
    else
        posJoueurDeb.ordonnee = posJoueur.ordonnee - 5;
    if (posJoueur.ordonnee > mat.size()-6)
        posJoueurFin.ordonnee = mat.size()-1;
    else
        posJoueurFin.ordonnee = posJoueur.ordonnee + 5;

    clearScreen();
    for (size_t e {0} ; e < posJoueurDeb.ordonnee ; e++) {
        std::cout << kVide << std::endl;
    }
    for (size_t i {posJoueurDeb.ordonnee} ; i < posJoueurFin.ordonnee+1 ; i++) {
        for (size_t e {0} ; e < posJoueurDeb.abscisse ; e++) {
            std::cout << kVide;
        }

        for (size_t j {posJoueurDeb.abscisse} ; j < posJoueurFin.abscisse+1 ; j++) {

            if (mat[i][j] == kSymboleJoueur1) {
                couleur(kRouge);
                std::cout << mat[i][j];
                couleur(kReset);
                std::cout << '|';
            }else if (mat[i][j] == kSymboleArrive) {
                couleur(kBleu);
                std::cout << mat[i][j];
                couleur(kReset);
                std::cout << '|';
            }else if (mat[i][j] == kMur) {
                couleur(kReset);
                std::cout << mat[i][j];
                couleur(kReset);
                std::cout << '|';
            }else {
                std::cout << mat[i][j];
                std::cout << '|';
            }
        }
        std::cout << std::endl;
    }
    for (size_t e {posJoueurFin.ordonnee} ; e < mat.size() ; e++) {
        std::cout << std::endl;
    }

}
void couleur (const unsigned & coul) {
    std::cout << "\033[" << coul <<"m";
}
void clearScreen () {
    std::cout << "\033[H\033[2J";
}

void afficherTop10 (const std::vector<score> & listeScores){}
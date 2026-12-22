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

void couleur (const unsigned & coul) {
    std::cout << "\033[" << coul <<"m";
}
void clearScreen () {
    std::cout << "\033[H\033[2J";
}

void afficherTop10 (const std::vector<score> & listeScores){}
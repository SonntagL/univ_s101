#include "type.h"
#include "constantes.h"
#include "chemin.h"
#include "affichage.h"

void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau){
    positionJoueur = {nbColumn-2, 1};
    posDrapeau = {1, nbligne-2};
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = kSymboleArrive;
}
void bougeJeton (matrice2D & mat, position & pos, ushort & nbCoup){
    char deplacement = getch();
    if ((deplacement == 'q' || deplacement == 'Q') && (pos.abscisse!=0 && mat[pos.ordonnee][pos.abscisse-1] != kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.abscisse -=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == 's' || deplacement == 'S') && (pos.ordonnee < mat.size()-1 && mat[pos.ordonnee+1][pos.abscisse]!=kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.ordonnee +=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == 'd' || deplacement == 'D') && (pos.abscisse < mat[0].size()-1 && mat[pos.ordonnee][pos.abscisse+1]!= kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.abscisse +=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == 'z' || deplacement ==toupper('z')) && (pos.ordonnee !=0 && mat[pos.ordonnee-1][pos.abscisse]!= kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.ordonnee -=1;

        mat[pos.ordonnee ][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else {
        std::cout << "entree non valide";
    }
    afficheMatrice2D(mat);
}

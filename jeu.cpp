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
    parametres entree;
    char deplacement = getch();
    if ((deplacement == entree.kToucheGaucheDefaut || deplacement == toupper(entree.kToucheGaucheDefaut)) && (pos.abscisse!=0 && mat[pos.ordonnee][pos.abscisse-1] != kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.abscisse -=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == entree.kToucheBasDefaut || deplacement == toupper(entree.kToucheBasDefaut)) && (pos.ordonnee < mat.size()-1 && mat[pos.ordonnee+1][pos.abscisse]!=kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.ordonnee +=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == entree.kToucheDroiteDefaut || deplacement == toupper(entree.kToucheDroiteDefaut)) && (pos.abscisse < mat[0].size()-1 && mat[pos.ordonnee][pos.abscisse+1]!= kMur)){
        mat[pos.ordonnee][pos.abscisse] = kVide;
        pos.abscisse +=1;
        mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1;
        ++nbCoup;
    }
    else if ((deplacement == entree.kToucheHautDefaut || deplacement ==toupper(entree.kToucheHautDefaut)) && (pos.ordonnee !=0 && mat[pos.ordonnee-1][pos.abscisse]!= kMur)){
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

void bougeJetonModeVersus (matrice2D & mat, position & pos1,position & pos2, ushort & nbCoup1,ushort nbCoup2){
    parametres entree ;
    char deplacement = getch();
    if ((deplacement == entree.kToucheGaucheDefaut2|| deplacement == toupper(entree.kToucheGaucheDefaut2)) && (pos2.abscisse!=0 && mat[pos2.ordonnee][pos2.abscisse-1] != kMur)){
        mat[pos2.ordonnee][pos2.abscisse] = kVide;
        pos2.abscisse -=1;
        mat[pos2.ordonnee][pos2.abscisse] = symboleJoueur2;
        ++nbCoup2;
    }
    else if ((deplacement == entree.kToucheBasDefaut2 || deplacement == toupper(entree.kToucheBasDefaut2)) && (pos2.ordonnee < mat.size()-1 && mat[pos2.ordonnee+1][pos2.abscisse]!=kMur)){
        mat[pos2.ordonnee][pos2.abscisse] = kVide;
        pos2.ordonnee +=1;
        mat[pos2.ordonnee][pos2.abscisse] = symboleJoueur2;
        ++nbCoup2;
    }
    else if ((deplacement == entree.kToucheDroiteDefaut2 || deplacement == toupper(entree.kToucheDroiteDefaut2)) && (pos2.abscisse < mat[0].size()-1 && mat[pos2.ordonnee][pos2.abscisse+1]!= kMur)){
        mat[pos2.ordonnee][pos2.abscisse] = kVide;
        pos2.abscisse +=1;
        mat[pos2.ordonnee][pos2.abscisse] = symboleJoueur2;
        ++nbCoup2;
    }
    else if ((deplacement == entree.kToucheHautDefaut2 || deplacement ==toupper(entree.kToucheHautDefaut2)) && (pos2.ordonnee !=0 && mat[pos2.ordonnee-1][pos2.abscisse]!= kMur)){
        mat[pos2.ordonnee][pos2.abscisse] = kVide;
        pos2.ordonnee -=1;

        mat[pos2.ordonnee ][pos2.abscisse] = symboleJoueur2;
        ++nbCoup2;
    }
    else if ((deplacement == entree.kToucheGaucheDefaut || deplacement == toupper(entree.kToucheGaucheDefaut)) && (pos1.abscisse!=0 && mat[pos1.ordonnee][pos1.abscisse-1] != kMur)){
        mat[pos1.ordonnee][pos1.abscisse] = kVide;
        pos1.abscisse -=1;
        mat[pos1.ordonnee][pos1.abscisse] = symboleJoueur1;
        ++nbCoup1;
    }
    else if ((deplacement == entree.kToucheBasDefaut || deplacement == toupper(entree.kToucheBasDefaut)) && (pos1.ordonnee < mat.size()-1 && mat[pos1.ordonnee+1][pos1.abscisse]!=kMur)){
        mat[pos1.ordonnee][pos1.abscisse] = kVide;
        pos1.ordonnee +=1;
        mat[pos1.ordonnee][pos1.abscisse] = symboleJoueur1;
        ++nbCoup1;
    }
    else if ((deplacement == entree.kToucheDroiteDefaut || deplacement == toupper(entree.kToucheDroiteDefaut)) && (pos1.abscisse < mat[0].size()-1 && mat[pos1.ordonnee][pos1.abscisse+1]!= kMur)){
        mat[pos1.ordonnee][pos1.abscisse] = kVide;
        pos1.abscisse +=1;
        mat[pos1.ordonnee][pos1.abscisse] = symboleJoueur1;
        ++nbCoup1;
    }
    else if ((deplacement == entree.kToucheHautDefaut || deplacement ==toupper(entree.kToucheHautDefaut)) && (pos1.ordonnee !=0 && mat[pos1.ordonnee-1][pos1.abscisse]!= kMur)){
        mat[pos1.ordonnee][pos1.abscisse] = kVide;
        pos1.ordonnee -=1;

        mat[pos1.ordonnee ][pos1.abscisse] = symboleJoueur1;
        ++nbCoup1;
    }
    else {
        std::cout << "entree non valide";
    }
    afficheMatrice2D(mat);
}

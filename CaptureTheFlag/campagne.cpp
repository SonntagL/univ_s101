#include "versus.h"
#include "modejeu.h"
#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"
#include "campagne.h"

using namespace std;

bool initJeuFichier(const string & nomFichier,
                    position &posJoueur, position &posDrapeau,
                    matrice2D &map,
                    vector<position> &posGarde){
    ifstream ifs (nomFichier);

    unsigned hauteur;
    unsigned largeur;

    if (!ifs.is_open()){
        cout << "Erreur lecture fichier niveau" << endl ;
        return false;
    }

    while(ifs.is_open()){
        string linestr;
        getline(ifs, linestr);
        unsigned findSep=linestr.find(":");
        string tmpLignes=linestr.substr(0,findSep);

        if(tmpLignes=="nbLignes")
            hauteur = stoi(linestr.substr(findSep+1));
        if(tmpLignes=="nbColonnes")
            largeur = stoi(linestr.substr(findSep+1));
        if(tmpLignes=="joueur"){
            getline(ifs, linestr);
            unsigned findSep=linestr.find(":");
            string tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("ordonnee"))
                posJoueur.ordonnee = stoi(linestr.substr(findSep+1));

            getline(ifs, linestr);
            findSep=linestr.find(":");
            tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("abscisse"))
                posJoueur.abscisse = stoi(linestr.substr(findSep+1));
        }

        if(tmpLignes=="drapeau"){
            getline(ifs, linestr);
            unsigned findSep=linestr.find(":");
            string tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("ordonnee"))
                posDrapeau.ordonnee = stoi(linestr.substr(findSep+1));

            getline(ifs, linestr);
            findSep=linestr.find(":");
            tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("abscisse"))
                posDrapeau.abscisse = stoi(linestr.substr(findSep+1));
        }

        if(tmpLignes=="garde"){
            int tmpQuelGarde=stoi(linestr.substr(findSep+1));
            posGarde.resize(tmpQuelGarde);

            getline(ifs, linestr);
            unsigned findSep=linestr.find(":");
            string tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("ordonnee"))
                posGarde[tmpQuelGarde-1].ordonnee = stoi(linestr.substr(findSep+1));

            getline(ifs, linestr);
            findSep=linestr.find(":");
            tmpLignes=linestr.substr(0,findSep);

            if(tmpLignes.find("abscisse"))
                posGarde[tmpQuelGarde-1].abscisse = stoi(linestr.substr(findSep+1));
        }


        if(tmpLignes=="grille"){
            map.assign(hauteur, ligne(largeur, kVide));
            for (unsigned i=0; i<hauteur; ++i){
                getline(ifs, linestr);
                string tmpGrille = linestr.substr(2);
                if(tmpGrille.size()==largeur){
                    for (unsigned j=0; j<largeur; ++j){
                        if (tmpGrille[j] == ' ')
                            map[i][j] = kVide;
                        else
                            map[i][j] = kMur;
                    }
                }
                else{
                    cout << endl << endl<< "Erreur lecture " << nomFichier
                         << " : grille taille incompatible" << endl ;
                    return false;
                }
            }
        }

        if(ifs.eof()) break;
    }

    if (posJoueur.ordonnee < hauteur && posJoueur.abscisse < largeur){
        map[posJoueur.ordonnee][posJoueur.abscisse]=kSymboleJoueur1;
        posJoueur={posJoueur.abscisse,posJoueur.ordonnee};
    }
    else{
        cout << endl << endl<< "Erreur lecture " << nomFichier
             << " : Joueur hors du labyrinthe" << endl ;
        return false;
    }
    if (posDrapeau.ordonnee < hauteur && posDrapeau.abscisse < largeur){
        map[posDrapeau.ordonnee][posDrapeau.abscisse]=kSymboleArrive;
        posDrapeau={posDrapeau.abscisse,posDrapeau.ordonnee};
    }
    else{
        cout << endl << endl<< "Erreur lecture " << nomFichier
             << " : Drapeau hors du labyrinthe" << endl ;
        return false;
    }
    if(posGarde.size()!=0){
        for(unsigned i=0;i < (posGarde.size());++i){
            if (posGarde[i].ordonnee < hauteur && posGarde[i].abscisse < largeur){
                map[posGarde[i].ordonnee][posGarde[i].abscisse]=kSymboleGarde;
            }
            else{
                cout << endl << endl<< "Erreur lecture " << nomFichier
                     << " : Garde" << i+1 << " hors du labyrinthe" << endl ;
                return false;
            }
        }
    }

    return true;
}

ushort ppalCampagneNiveau(string pathNiveau){
    position pos = {1,1};
    position posJoueur;
    position posDrapeau;
    vector<position> posGarde;

    matrice2D labyrinthe;
    initJeuFichier(pathNiveau, posJoueur, posDrapeau, labyrinthe, posGarde);
    ushort nbCoup = 0;

    pos = {1, 0};
    while (!(posJoueur == posDrapeau)) {
        clearScreen();
        afficheMatrice2D(labyrinthe);
        bougeJeton(labyrinthe, pos, nbCoup);
    }

    clearScreen();
    afficheMatrice2D(labyrinthe);
    cout << "Bravo ! Sortie atteinte en " << nbCoup << " coups." << endl;

    return nbCoup;
}


void ppalModeCampagne(){
    ushort nbCoup=0;

    nbCoup += ppalCampagneNiveau("Campagne1");
    nbCoup += ppalCampagneNiveau("Campagne2");
    nbCoup += ppalCampagneNiveau("Campagne3");
    nbCoup += ppalCampagneNiveau("Campagne4");
    nbCoup += ppalCampagneNiveau("Campagne5");
    nbCoup += ppalCampagneNiveau("Campagne6");
    nbCoup += ppalCampagneNiveau("Campagne7");

    std::cout << "Bravo ! vous avez terminé la campagne en " << nbCoup << " coups." << std::endl;
}
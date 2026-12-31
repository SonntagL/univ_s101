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

bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes) {
    return ((ordonnee > 0) && (ordonnee < static_cast<int>(nbLignes) - 1) &&
            (abscisse > 0) && (abscisse < static_cast<int>(nbColonnes) - 1));
}

void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & positionDrapeau) {
    // 1. Initialiser toute la grille avec des murs
    labyrinthe.assign(nbLignes, ligne(nbColonnes, kMur));

    // Moteur aléatoire standard
    random_device generateurMateriel;
    mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Point de départ pour creuser (abscisse = 1, ordonnee = 1)
    position depart = {1, 1};
    labyrinthe[depart.ordonnee][depart.abscisse] = kVide;

    stack<position> pile;
    pile.push(depart);

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleOrdonnee][nouvelleAbscisse] == kMur) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                labyrinthe[murOrdonnee][murAbscisse] = kVide;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                labyrinthe[suivante.ordonnee][suivante.abscisse] = kVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }

    // 4. Placer l'entrée (E) en haut et la sortie (S) en bas
    labyrinthe[1][1] = kSymboleJoueur1;
    positionJoueur={1,1};


    // Cherche un passage ouvert sur l'avant-dernière ligne pour percer la sortie
    for (unsigned int col = (nbColonnes - 1); col > 0; --col) {
        if (labyrinthe[nbLignes - 3][col] == kVide) {
            labyrinthe[nbLignes - 2][col] = kSymboleArrivee;
            positionDrapeau={col, nbLignes - 2};
            break;
        }
    }
}

bool initJeuFichier(const string & nomFichier,
                    position &posJoueur, position &posDrapeau,
                    matrice2D &map, unsigned &hauteur, unsigned &largeur,
                    vector<position> &posGarde){
    ifstream ifs (nomFichier);

    if (!ifs.is_open()){
        cout << "Erreur lecture fichier niveau" << endl ;
        return false;
    }

    while(ifs.is_open()){
        string linestr;
        getline(ifs, linestr);
        unsigned findSep=linestr.find(":");
        string tmpLignes=linestr.substr(0,findSep);

        /*
        cout << "ligne : " << linestr << endl
             << "param : " << tmpLignes<< endl
             << "separ : " << findSep<< endl
             << "valeur: " << linestr.substr(findSep+1) << endl << endl;
        */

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

        //map.assign(hauteur, ligne(largeur, kVide));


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
        map[posDrapeau.ordonnee][posDrapeau.abscisse]=kSymboleArrivee;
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
                //posGarde[i]={posGarde[i].abscisse,posGarde[i].ordonnee};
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
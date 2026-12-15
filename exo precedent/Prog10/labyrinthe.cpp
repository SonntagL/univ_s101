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
                    matrice2D &map, unsigned &hauteur, unsigned &largeur){
    ifstream ifs (nomFichier);

    if (!ifs.is_open()){
        cout << "Erreur lecture fichier niveau" << endl ;
        return false;
    }
    else if(ifs.is_open()){
        string linestr;
        getline(ifs, linestr);

        if(ifs.eof()){
            cout << "Erreur fichier vide" << endl ;
            return false;
        }

        cout << endl << linestr << endl;

        unsigned tmpLignes=linestr.find("nbLignes: ");
        if(tmpLignes!=string::npos){
            string val = linestr.substr(tmpLignes+10);
            /**/cout << "(Val hauteur):" << hauteur << endl;
            hauteur = stoi(val);
            /**/cout << "(Val hauteur):" << hauteur << endl;
        }

        getline(ifs, linestr);
        unsigned tmpCol=linestr.find("nbColonnes: ");
        if(tmpCol!=string::npos){
            string val=linestr.substr(tmpCol+12);
            /**/cout << "(Val largeur):" << largeur << endl;
            largeur = std::stoi(val);
            /**/cout << "(Val largeur):" << largeur << endl;
        }

        getline(ifs, linestr);
        /**/cout << linestr << endl;
        if((linestr.find("joueur:"))!=string::npos){

            getline(ifs, linestr);
            unsigned tmpOrdJ=linestr.find("ordonnee: ");
            if(tmpOrdJ!=string::npos){
                string val=linestr.substr(tmpOrdJ+10);
                /**/cout << "(Val ord joueur):" << posJoueur.ordonnee << endl;
                posJoueur.ordonnee = stoi(val);
                /**/cout << "(Val ord joueur):" << posJoueur.ordonnee << endl;
            }

            getline(ifs, linestr);
            unsigned tmpAbsJ=linestr.find("abscisse: ");
            if(tmpAbsJ!=string::npos){
                string val=linestr.substr(tmpAbsJ+10);
                /**/cout << "(Val abs joueur):" << posJoueur.abscisse << endl;
                posJoueur.abscisse = stoi(val);
                /**/cout << "(Val abs joueur):" << posJoueur.abscisse << endl;
            }
        }

        getline(ifs, linestr);
        /**/cout << linestr << endl;
        if((linestr.find("drapeau:"))!=string::npos){

            getline(ifs, linestr);
            unsigned tmpOrdD=linestr.find("ordonnee: ");
            if(tmpOrdD!=string::npos){
                string val=linestr.substr(tmpOrdD+10);
                /**/cout << "(Val ord drpeau):" << posDrapeau.ordonnee << endl;
                posDrapeau.ordonnee = stoi(val);
                /**/cout << "(Val ord drpeau):" << posDrapeau.ordonnee << endl;
            }

            getline(ifs, linestr);
            unsigned tmpAbsD=linestr.find("abscisse: ");
            if(tmpAbsD!=string::npos){
                string val=linestr.substr(tmpAbsD+10);
                /**/cout << "Val abs drpeau:" << posDrapeau.abscisse << endl;
                posDrapeau.abscisse = stoi(val);
                /**/cout << "Val abs drpeau:" << posDrapeau.abscisse << endl;
            }
        }

        map.assign(hauteur, ligne(largeur, kMur));

        getline(ifs, linestr);
        /**/cout << linestr << endl;
        if((linestr.find("grille:"))!=string::npos){
            for (int i=0; i<hauteur; ++i){
                getline(ifs, linestr);
                string tmpGrille = linestr.substr(2);
                /**/cout << tmpGrille << endl;
                if(tmpGrille.size()==largeur){
                    for (int j=0; j<largeur; ++j){
                        if (linestr[j] != ' ')
                            map[i][j] = kMur;
                        else
                            map[i][j] = kVide;
                    }
                    cout << "1";
                }
                cout << "2";
            }
            cout << "3";
        }
        cout << "4";
        if (posJoueur.ordonnee < hauteur && posJoueur.abscisse < largeur)
            map[posJoueur.ordonnee][posJoueur.abscisse]=kSymboleJoueur1;
        cout << "5";
        if (posDrapeau.ordonnee < hauteur && posDrapeau.abscisse < largeur)
            map[posDrapeau.ordonnee][posDrapeau.abscisse]=kSymboleArrivee;
    }
    cout << "complete";
}
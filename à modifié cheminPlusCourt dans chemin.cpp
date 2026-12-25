#include <algorithm>

vector<position> cheminPlusCourt(matrice2D& mat, position & joueur, position & garde, vector<position> cheminPos, position pos) {

    //fonction récursive pour trouver le chemin le plus court entre un garde et le joueur dans un labyrinthe contenant des murs '#'
    //mat = le labyrinthe, joueur = position du joueur, garde = position du garde,
    //cheminPos = un vecteur de positions contenant le garde au premier appel : {garde}
    //pos = la position actuelle dans l'algo de recherche (garde au premier appel)

    //si on a trouvé un chemin menant au joueur on le renvoie
    if (cheminPos.back() == joueur) return cheminPos;

    //on créer un vecteur pour chaque chemin possible (les 4 directions)
    vector<position> cheminPosGauche = cheminPos;
    vector<position> cheminPosDroite = cheminPos;
    vector<position> cheminPosHaut = cheminPos;
    vector<position> cheminPosBas = cheminPos;
    
    //on vérifie que la case n'est pas déjà dans le chemin
    //sinon on recommence l'algorithme dans cette direction 

    //chemin vers la gauche
    position gauche = {pos.abscisse - 1, pos.ordonnee};
    if (mat[gauche.ordonnee][gauche.abscisse] != '#'
        && find(cheminPos.begin(), cheminPos.end(), gauche) == cheminPos.end()) {

        cheminPosGauche.push_back(gauche);
        cheminPosGauche = cheminPlusCourt(mat, joueur, garde, cheminPosGauche, gauche);
    }

    //chemin vers la droite
    position droite = {pos.abscisse + 1, pos.ordonnee};
    if (mat[droite.ordonnee][droite.abscisse] != '#'
        && find(cheminPos.begin(), cheminPos.end(), droite) == cheminPos.end()) {

        cheminPosDroite.push_back(droite);
        cheminPosDroite = cheminPlusCourt(mat, joueur, garde, cheminPosDroite, droite);
    }

    //chemin vers le haut
    position haut = {pos.abscisse, pos.ordonnee - 1};
    if (mat[haut.ordonnee][haut.abscisse] != '#'
        && find(cheminPos.begin(), cheminPos.end(), haut) == cheminPos.end()) {

        cheminPosHaut.push_back(haut);
        cheminPosHaut = cheminPlusCourt(mat, joueur, garde, cheminPosHaut, haut);
    }

    //chemin vers le bas
    position bas = {pos.abscisse, pos.ordonnee + 1};
    if (mat[bas.ordonnee][bas.abscisse] != '#'
        && find(cheminPos.begin(), cheminPos.end(), bas) == cheminPos.end()) {

        cheminPosBas.push_back(bas);
        cheminPosBas = cheminPlusCourt(mat, joueur, garde, cheminPosBas, bas);
    }

    //initialisation de la liste qui servira à comparer toutes les listes et renvoyer le chemin le plus court
    vector<vector<position>> cheminsListe;

    //si on a trouvé le joueur on ajoute le chemin dans la liste de comparaison
    if (cheminPosGauche.back() == joueur) cheminsListe.push_back(cheminPosGauche);
    if (cheminPosDroite.back() == joueur) cheminsListe.push_back(cheminPosDroite);
    if (cheminPosHaut.back() == joueur) cheminsListe.push_back(cheminPosHaut);
    if (cheminPosBas.back() == joueur) cheminsListe.push_back(cheminPosBas);

    //si aucun des chemins ne mène au joueur on rajoute la valeur {0,0} (valeur d'un mur donc aucun risque)
    //cette valeur signifie au niveau au-dessus que c'est un cul de sac
    if (cheminsListe.size() == 0){
        position final = {0,0};
        cheminPos.push_back(final);
        return cheminPos;
    }

    unsigned indiceListePlusPetite = 0;

    //on compare les différents chemins qui mènent au joueur et on renovoie le chemin le plus court
    for (unsigned i = 1; i < cheminsListe.size(); ++i){
        if (cheminsListe[i].size() < cheminsListe[indiceListePlusPetite].size()){
            indiceListePlusPetite = i;
        }
    }

    return cheminsListe[indiceListePlusPetite];
}

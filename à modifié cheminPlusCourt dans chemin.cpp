vector<position> cheminPlusCourt(matrice2D& mat, position & joueur, position & garde, vector<position> cheminPos, string direction, position pos) {
    
    //fonction récursive pour trouver le chemin le plus court entre un garde et le joueur dans un labyrinthe contenant des murs '#'
    //pour utiliser la fonction, il faut utilsier 
    //mat = le labyrinthe, joueur = position du joueur, garde = position du garde, 
    //cheminPos = un vecteur de positions (vide comme valeur par défaut)
    //direction = la direction du dernier déplacement ("" par défaut)
    //pos = la position actuelle dans l'algo de recherche (garde par défaut)

    //si on a trouvé un chemin menant au joueur on le renvoie
    if (cheminPos[cheminPos.size()-1] == joueur) return cheminPos;

    //{0,0} que j'ai défini comme valeur pour dire que c'est un cul de sac
    //si c'est un cul de sac on peut plus avancer donc on renvoie notre chemin
    if (cheminPos[cheminPos.size()-1].abscisse == 0
        && cheminPos[cheminPos.size()-1].ordonnee == 0) return cheminPos;

    //on créer un vecteur pour chaque chemin possible (les 4 directions)
    vector<position> cheminPosGauche = cheminPos;
    vector<position> cheminPosDroite = cheminPos;
    vector<position> cheminPosHaut = cheminPos;
    vector<position> cheminPosBas = cheminPos;

    //si on ne vient pas de la gauche (dernier déplacement vers la droite) :
    //on appelle récusivement la fonction pour créer le vecteur qui ira vers la gauche
    if (mat[pos.ordonnee][pos.abscisse -1] != '#' && direction != "droite") {

        position gauche = {pos.abscisse -1 ,pos.ordonnee};
        cheminPosGauche.push_back(gauche);
        cheminPosGauche = cheminPlusCourt(mat, joueur, garde, cheminPosGauche, "gauche", gauche);
    }

    //de meme si on vient pas de la gauche on crée le veceur qui ira à droite
    if (mat[pos.ordonnee][pos.abscisse +1] != '#' && direction != "gauche") {

        position droite = {pos.abscisse +1 ,pos.ordonnee};
        cheminPosDroite.push_back(droite);
        cheminPosDroite = cheminPlusCourt(mat, joueur, garde, cheminPosDroite, "droite", droite);
    }

    //de meme si on vient pas du bas on crée le veceur qui ira en haut
    if (mat[pos.ordonnee -1][pos.abscisse] != '#' && direction != "bas") {

        position haut = {pos.abscisse ,pos.ordonnee -1};
        cheminPosHaut.push_back(haut);
        cheminPosHaut = cheminPlusCourt(mat, joueur, garde, cheminPosHaut, "haut", haut);
    }

    //de meme si on vient pas du haut on crée le veceur qui ira en bas
    if (mat[pos.ordonnee +1][pos.abscisse] != '#' && direction != "haut") {

        position bas = {pos.abscisse, pos.ordonnee +1};
        cheminPosBas.push_back(bas);
        cheminPosBas = cheminPlusCourt(mat, joueur, garde, cheminPosBas, "bas", bas);
    }

    //initialisation de la liste qui servira à comparer toutes les listes listes et renvoyer le chemin le plus court
    vector<vector<position>> cheminsListe;

    //si on a trouver le joueur on l'ajouter dans la liste de comparaison
    if (cheminPosGauche[cheminPosGauche.size() -1] == joueur)
        cheminsListe.push_back(cheminPosGauche);

    if (cheminPosGauche[cheminPosDroite.size() -1] == joueur)
        cheminsListe.push_back(cheminPosDroite);

    if (cheminPosGauche[cheminPosHaut.size() -1] == joueur)
        cheminsListe.push_back(cheminPosHaut);

    if (cheminPosGauche[cheminPosBas.size() -1] == joueur)
        cheminsListe.push_back(cheminPosBas);

    //si aucuns des chemins ne mène au joueur on rajoute la valeur {0,0} (valeur d'un mur donc aucuns risques)
    //cette valeur va signifier au dessus que c'est un cul de sac donc on le renvoie directement
    if (cheminsListe.size() == 0){
        position final = {0,0};
        cheminPos.push_back(final);
        return cheminPos;
    }

    unsigned indiceListePlusPetite = 0;

    //on compare les différents chemins qui mènent au joueur et on renovoie le chemin le plus court
    for (unsigned i (0); i < cheminsListe.size(); ++i){
        if (cheminsListe[i].size() < indiceListePlusPetite){
            indiceListePlusPetite = i;
        }
    }

    return cheminsListe[indiceListePlusPetite];
}

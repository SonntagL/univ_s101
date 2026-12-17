#PAS ENCORE FINI !!!!!!!!

vector<position> cheminPlusCourt(matrice2D& mat, position & joueur, position & garde, vector<position> chemin_pos, string direction, position pos) {

    if (chemin_pos[chemin_pos.size()-1] == joueur) return chemin_pos;
    if (chemin_pos[chemin_pos.size()-1].abscisse == 0
        && chemin_pos[chemin_pos.size()-1].ordonnee == 0) return chemin_pos;

    if (mat[pos.ordonnee][pos.abscisse -1] != '#' && direction != "droite") {

        vector<position> chemin_pos_gauche = chemin_pos;
        position gauche = {pos.abscisse -1 ,pos.ordonnee};
        chemin_pos_gauche.push_back(gauche);

        return cheminPlusCourt(mat, joueur, garde, chemin_pos_gauche, "gauche", gauche);

    }

    if (mat[pos.ordonnee][pos.abscisse +1] != '#' && direction != "gauche") {

        vector<position> chemin_pos_droite = chemin_pos;
        position droite = {pos.abscisse +1 ,pos.ordonnee};
        chemin_pos_droite.push_back(droite);

        return cheminPlusCourt(mat, joueur, garde, chemin_pos_droite, "droite", droite);

    }

    if (mat[pos.ordonnee -1][pos.abscisse] != '#' && direction != "bas") {

        vector<position> chemin_pos_haut = chemin_pos;
        position haut = {pos.abscisse ,pos.ordonnee -1};
        chemin_pos_haut.push_back(haut);

        return cheminPlusCourt(mat, joueur, garde, chemin_pos_haut, "haut", haut);

    }

    if (mat[pos.ordonnee +1][pos.abscisse] != '#' && direction != "haut") {

        vector<position> chemin_pos_bas = chemin_pos;
        position bas = {pos.abscisse, pos.ordonnee +1};
        chemin_pos_bas.push_back(bas);

        return cheminPlusCourt(mat, joueur, garde, chemin_pos_bas, "bas", bas);

    }

    position final = {0,0};
    chemin_pos.push_back(final);
    return chemin_pos;

}

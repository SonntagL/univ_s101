#ifndef LABYRINTHE_H
#define LABYRINTHE_H
bool estValide(int ordonnee, int abscisse, unsigned nbLignes, unsigned nbColonnes);
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes);
void genererLabyrinthe2J(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes);
#endif // LABYRINTHE_H

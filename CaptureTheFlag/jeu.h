#ifndef JEU_H
#define JEU_H
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau);
void bougeJeton (matrice2D & mat, position & pos, ushort & nbCoup);
#endif // JEU_H

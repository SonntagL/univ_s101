#ifndef JEU_H
#define JEU_H
void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn, position & positionJoueur, position & posDrapeau);
void bougeJeton (matrice2D & mat, position & pos, ushort & nbCoup);
void bougeJetonModeVersus (matrice2D & mat, position & pos1,position & pos2 ,ushort & nbCoup1,ushort nbCoup2);
#endif // JEU_H

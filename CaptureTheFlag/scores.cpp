#include "scores.h"
#include <vector>
#include "type.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>

std::vector<score> chargerScores (const std::string & nomFichier){
    std::vector<score> scores;
    std::ifstream niveau(nomFichier);
    if (!niveau) return scores;
    score sc;
    std::string ligne;
    while(std::getline(niveau,ligne)){
        std::string cle;
        std::stringstream ss(ligne);
        if (std::getline(ss,cle,':')){
            if(cle.find("pseudo") != std::string::npos){
                    ss >> sc.pseudo;
            }
            else if(cle.find("nbCoups")!=std::string::npos){
                ss >> sc.nbCoups;
            }
            else if(cle.find("niveau")!= std::string::npos){
                ss >> sc.niveau;
                scores.push_back(sc);
            }
        }
    }
    return scores;
}

bool comparer(const score & a, const score &b){
    return a.nbCoups < b.nbCoups;
}

void ajouterScore (std::vector<score> & listeScores, const score & nouveauScore){
    listeScores.push_back(nouveauScore);
    std::sort(listeScores.begin(),listeScores.end(),comparer);
    if (listeScores.size()>10){
        listeScores.resize(10);
    }
}

bool sauvegarderScores (const std::string & nomFichier, const std::vector<score> & listeScores){
    std::ofstream fichier(nomFichier);
    if (!fichier) return false;
    for (size_t i = 0;i< listeScores.size();++i){
        fichier << "-peudo: " << listeScores[i].pseudo << std::endl;
        fichier << "nbCoups: " << listeScores[i].nbCoups << std::endl;
        fichier << "niveau: " << listeScores[i].niveau << std::endl;
    }
    return true;
}


parametres chargerConfigYAML(const string & nomFichier){
    ifstream ifs (nomFichier);

    parametres paramEdit;
    if (!ifs.is_open()) return paramEdit;

    unsigned i=1;
    while(ifs.is_open()){
        string linestr;
        getline(ifs, linestr);
        if(ifs.eof()) break;

        unsigned findSep=linestr.find(":");
        string   findKey=linestr.substr(0,findSep);
        if(findSep!=string::npos){
            cout<<findKey << ":"  << linestr.substr(findSep+1) << endl;

            if(findKey=="toucheHaut")
                paramEdit.toucheHaut = linestr.substr(findSep+1)[0];
            if(findKey=="toucheBas")
                paramEdit.toucheBas = linestr.substr(findSep+1)[0];
            if(findKey=="toucheDroite")
                paramEdit.toucheDroite = linestr.substr(findSep+1)[0];
            if(findKey=="toucheGauche")
                paramEdit.toucheGauche = linestr.substr(findSep+1)[0];
            if(findKey=="symboleJoueur1")
                paramEdit.symboleJoueur1 = linestr.substr(findSep+1)[0];
            if(findKey=="symboleDrapeau")
                paramEdit.symboleDrapeau = linestr.substr(findSep+1)[0];
            if(findKey=="symboleMur")
                paramEdit.symboleMur = linestr.substr(findSep+1)[0];
            if(findKey=="symboleVide")
                paramEdit.symboleVide = linestr.substr(findSep+1)[0];
            /*if(findKey=="couleurJoueur")
                paramEdit.couleurJoueur = stoi(linestr.substr(findSep+1));
            if(findKey=="couleurDrapeau")
                paramEdit.couleurDrapeau = stoi(linestr.substr(findSep+1));
            if(findKey=="couleurMur")
                paramEdit.couleurMur = stoi(linestr.substr(findSep+1));*/
        }
        ++i;
    }
    return paramEdit;
}

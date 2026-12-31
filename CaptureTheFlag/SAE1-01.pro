TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        aleatoire.cpp \
        alleretour.cpp \
        campagne.cpp \
        chemin.cpp \
        jeu.cpp \
        journuit.cpp \
        labyrinthe.cpp \
        main.cpp \
        modejeu.cpp \
        scores.cpp \
        versus.cpp

HEADERS += \
    affichage.h \
    aleatoire.h \
    alleretour.h \
    campagne.h \
    chemin.h \
    constantes.h \
    jeu.h \
    journuit.h \
    labyrinthe.h \
    modejeu.h \
    scores.h \
    type.h \
    versus.h

DISTFILES += \
    build/Desktop_Qt_6_11_1-Debug/scores.yaml

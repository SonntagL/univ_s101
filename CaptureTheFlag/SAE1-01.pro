TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        chemin.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        modejeu.cpp \
        scores.cpp

HEADERS += \
    affichage.h \
    chemin.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    modejeu.h \
    scores.h \
    type.h

DISTFILES += \
    build/Desktop_Qt_6_11_1-Debug/scores.yaml

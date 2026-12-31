#include <iostream>
#include "constantes.h"
#include "scores.h"
#include "type.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "scores.h"
#include "jeu.h"
#include "modejeu.h"
#ifdef _WIN32
#include <windows.h>
#endif


int main()
{
    #ifdef _WIN32
    // 1. Active les accents (UTF-8)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // 2. Active les codes couleur ANSI (\033[31m, \033[0m, etc.)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    #endif
    choixMode();
    return 0;
}
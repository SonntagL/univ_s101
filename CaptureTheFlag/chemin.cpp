#include "chemin.h"
#include "type.h"
#include "constantes.h"
#ifdef _WIN32
    #define getch _mingw_getch_ignore
    #include <conio.h>
    #undef getch
#else
    #include <termios.h>
    #include <unistd.h>
#endif
char getch() {
#ifdef _WIN32
    return static_cast<char>(_getch());
#else
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
#endif
}


// char getch() {
//     char buf = 0;
//     struct termios old_tio, new_tio;

//     tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
//     new_tio = old_tio;
//     new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
//     tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

//     read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

//     tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
//     return buf;
// }

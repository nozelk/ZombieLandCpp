#include <QApplication>
#include <ctime>
#include <QTime>
#include "game.h"

Game *game;
bool deadPlayer=false;

int main(int argc, char *argv[]){
    QApplication a(argc, argv);
    qsrand(time(NULL));
    game = new Game;
    game->mainMenu();

    return a.exec();
}

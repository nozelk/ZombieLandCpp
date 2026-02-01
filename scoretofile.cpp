#include "scoretofile.h"

extern Game *game;

Scoretofile::Scoretofile(QObject *parent){
}
void Scoretofile::write(){
    QFile file("highscore.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);
    out << game->score->getScore() << "\n";

}

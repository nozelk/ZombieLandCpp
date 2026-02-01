#include "score.h"
#include "game.h"

#include <QFont>

extern Game *game;

Score::Score(QGraphicsItem *parent): QGraphicsTextItem (parent){
    // player zacne s 0 score
    score = 0;
    tmp = 0;
    // poziciramo na (0,0) od viewa
    setPlainText(QString("Score: ")+ QString::number(score));
    setDefaultTextColor(Qt::yellow);
    setFont(QFont("times",19,100));  // QFont(times roman, velikost crk)
    setPos(game->mapToScene(850,750));
    setZValue(10);
}

void Score::increaseScore(int x){
    tmp=x;
    setScore(tmp);
}

void Score::setScore(int num){
    score+= num;
    setPlainText(QString("Score: ")+ QString::number(score));

}

int Score::getScore(){
    return score;
}

void Score::setScorePos(){
    if(Game::helpingNum == 0){ // ni fullscreen
        setPos(game->mapToScene(850,750));
        qDebug() << "ok";
    }else                      // ce je fullscreen
        setPos(game->mapToScene(1770,1030));
}
void Score::write(){
    int pom=getScore();
    qDebug() << "ja?";

    QString filename="C:/Users/Nejc/Desktop/Zombie_Land_Remasterd/highscore.txt";
    QFile file( filename );
    if ( file.open(QIODevice::ReadWrite) )
    {
        QTextStream stream( &file );
        stream << pom << endl;
    }

}



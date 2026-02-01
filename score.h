#ifndef SCORE_H
#define SCORE_H


#include <QGraphicsTextItem>
#include <QFile>
#include <QTextStream>

class Score: public QGraphicsTextItem{
    int health;
public:
    Score(QGraphicsItem *parent=0);
    int getScore();
    void setScore(int num);
    void setScorePos();
    void increaseScore(int x);
    void write();
private:
    int score;
    int tmp;
};

#endif // SCORE_H

#ifndef ENEMY_H
#define ENEMY_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QGraphicsItem>
#include <QTimer>

class Enemy: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
public:
    Enemy(QGraphicsItem *parent=0);
    QTimer *enemyTime;
    bool getDeadEnemy();
    void setDeadEnemy();
    void collision();
public slots:
    void enemyMove();
    void gold();
private:
    bool enemySpawned;
    int direction;
    int moveX;
    int moveY;
    bool deadEnemy;
    bool g;
    int damage;
};

#endif // ENEMY_H

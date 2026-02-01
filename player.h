#ifndef PLAYER_H
#define PLAYER_H

#include <QDebug>
#include <QObject>
#include <QMouseEvent>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsItem>

#include "bullet.h"

class Player: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
public:
    Player(QGraphicsItem *parent=0);
    int getLeftOrRightDirection();
    int getDirection();
    void setMaxHealth(int n);
    int getMaxHealth();
    void decreaseHP(int a);
    void decreaseHPtoTen();
    void healthadd(int x);
    void setHealthBarPos();
    void increaseMaxHealth(int x);
    int getHP();
    QTimer *timeTillNextShot;
    QTimer *tillNextBullet;
    QTimer *tillNextLaser;
    QGraphicsRectItem *rect;
    QGraphicsLineItem *healthBar;
public slots:
    void keyPressEvent(QKeyEvent *event);
    void increaseNum();
private:
    int direction;
    int leftOrRight;
    bool canonBallFired;
    bool bulletNext;
    int helpingNumber;
    int playerMode;
    int num;
    int health;
    int maxhealth;
};

#endif // PLAYER_H

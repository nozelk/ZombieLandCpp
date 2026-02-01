#ifndef GAME_H
#define GAME_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsTextItem>
#include <QObject>
#include <QWheelEvent>

#include "button.h"
#include "player.h"
#include "enemy.h"
#include "boss.h"
#include "hospital.h"
#include "moneyboard.h"
#include "score.h"
#include "healhitem.h"


class Game: public QGraphicsView{
    Q_OBJECT
public:
    Player *player;
    Hospital *hospital;
    Enemy *enemy;
    Boss *boss;
    Item *item;
    MoneyBoard *moneyBoard;
    Score *score;
    Game(QWidget *parent=0);
    void mainMenu();
    void settingsMenu();
    void increaseScore(int x);
    void heal(int x);
    QGraphicsScene *scene;
    Button *playButton;
    Button *quitButton;
    Button *resumeButton;
    Button *loadGameButton;
    Button *fullScreenButton;
    int getW();
    int getH();
    int getWView();
    int getHView();
    bool getSettingsMenuOpened();
    bool getPauseMode();
    QTimer *enemyTime;
    QTimer *itemTime;
    QTimer *PlayerResurrectionTimer;
    QTimer *timeIncrease;
    QTimer *pauseDecrease;
    QGraphicsTextItem *pauseText;
    static int helpingNum;
public slots:
    void start();
    void settingsMenuDelete();
    void setGameToFullScreen();
    void spawnPlayer();
    void spawnEnemy();
    void spawnBoss();
    void spawnItem();
    void increaseTime();
    void decreasePause();
    //void mousePressEvent(QMouseEvent *event);
    //void mouseDoubleClickEvent(QMouseEvent *event);
    //void wheelEvent(QWheelEvent *event);
private:
    int wView;
    int hView;
    int w;
    int h;
    bool menu;
    int secondsTillResurrection;
    int time;
    int pause;
    bool pauseMode;
    int level;
};

#endif // GAME_H

#ifndef BOSS_H
#define BOSS_H


#include <QGraphicsPixmapItem>
#include <QObject>
#include <QGraphicsItem>
#include <QTimer>

class Boss: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
public:
    Boss(QGraphicsItem *parent=0);
    QTimer *bossTime;
    bool getDeadBoss();
    void setDeadBoss();
    void collision();
public slots:
    void bossMove();
    void gold();
private:
    bool bossSpawned;
    int direction;
    int moveX;
    int moveY;
    int health;
    int tmphealth;
    int tmp;
    bool deadBoss;
    bool g;
    int damage;
};

#endif // BOSS_H

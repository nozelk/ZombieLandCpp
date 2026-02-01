#ifndef ISLAND_H
#define ISLAND_H

#include "button.h"
#include "hospitalmenu.h"

#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QObject>
#include <QList>

class Hospital: public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    Hospital(QGraphicsItem *parent=0);
    QTimer *checker;
    QTimer *checker2;
    QTimer *moneyIncrease;
    static bool getMenuOpened();
    static void setMenuOpened(bool a);
    Button *collectButton;
    Button *upgradeButton;
    HospitalMenu *hospitalMenu;
    QGraphicsRectItem *rect;
    QGraphicsLineItem *healthBar;
public slots:
    void check();
    void check2();
    void increaseMoney();

private:
    bool acquired;
    int money;
    int level;
    int hospitalX;
    int hospitalY;
    bool hospitalSpawned;
    static bool menuOpened;
    int i;
};

#endif // ISLAND_H

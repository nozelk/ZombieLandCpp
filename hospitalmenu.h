#ifndef HOSPITALMENU_H
#define HOSPITALMENU_H

#include "button.h"

#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QObject>
#include <QList>
#include <QMouseEvent>

class HospitalMenu:  public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    HospitalMenu(bool &acquired, int &m, int &n, QGraphicsItem *parent=0);
    ~HospitalMenu();
    QGraphicsRectItem *rect;
    Button *collectButton;
    Button *upgradeOrBuyButton;
    Button *buyButton;
    QGraphicsPixmapItem *upgradeOrBuyPic;
    QGraphicsPixmapItem *collectPic;
    QGraphicsPixmapItem *buyPic;
    QGraphicsTextItem *moneyText;
    QGraphicsTextItem *upgradeOrBuyText;
    void moneyTextMake();
public slots:
    void setAcquiredToTrue();
    void nextPlayer();
    void increaseLevel();
private:
    bool *ac;
    int *coins;
    int *level;
    short isClosed;
    bool check;
    bool check2;
    QString playerMode;
};

#endif // HOSPITALMENU_H

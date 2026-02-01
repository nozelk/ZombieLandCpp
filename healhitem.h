#ifndef SUPERITEMS_H
#define SUPERITEMS_H

#include <QGraphicsPixmapItem>
#include <QGraphicsItem>
#include <QObject>
#include <QTimer>

class Item: public QObject, public QGraphicsPixmapItem{
    Q_OBJECT
public:
    Item(QGraphicsItem *parent=0);
    QTimer *itemTime;
    bool getItemEaten();
    void setItemEatenToFalse();
    void setItemEatenToTrue();
public slots:
    void dotik();
private:
    bool itemEaten;
    int num;

};

#endif // SUPERITEMS_H

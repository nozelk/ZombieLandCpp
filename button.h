#ifndef BUTTON_H
#define BUTTON_H

#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>
#include <QBrush>
#include <QGraphicsTextItem>

class Button:public QObject, public QGraphicsRectItem{
    Q_OBJECT
public:
    Button(int w, int h, QString name, QString c, bool clickOrNah, QString hoverChangeColor, QString hoverChangeColorAway, QGraphicsItem* parent=NULL);
    void mousePressEvent(QGraphicsSceneMouseEvent *event);
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event);
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event);
    QGraphicsTextItem *text;
    QBrush *brush;
signals:
    void clicked();
private:
    //QGraphicsTextItem *text;
    bool o;
    QString mouseOverButtonColor;
    QString mouseAwayFromButtonColor;
};

#endif // BUTTON_H

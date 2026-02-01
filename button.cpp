#include "Button.h"
#include "game.h"
#include <QGraphicsTextItem>
#include <QBrush>

extern Game *game;

Button::Button(int w, int h, QString name, QString c, bool clickOrNah, QString hoverChangeColor, QString hoverChangeColorAway, QGraphicsItem *parent): QGraphicsRectItem(parent){

    o = clickOrNah;
    mouseOverButtonColor = hoverChangeColor;
    mouseAwayFromButtonColor = hoverChangeColorAway;

    // narisemo gumb
    setRect(0,0,w,h);

    // pobarvamo gumb
    brush = new QBrush;
    brush->setStyle(Qt::SolidPattern);
    brush->setColor(c);
    setBrush(*brush);

    // nardimo text
    text = new QGraphicsTextItem(name,this);
    int posX = rect().width()/2 - text->boundingRect().width()/2;
    int posY = rect().height()/2 - text->boundingRect().height()/2;
    text->setPos(posX,posY);

    // dovolimo funkcijo da ko gremo z misko cez gumb se neki zgodi
    setAcceptHoverEvents(true);
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event){
    // ce je o = true pomeni da player lahko clkne na gumb in se bo neki zgodilo (player ima dovolj denarja da nagradi island)
    if(o==true)emit clicked();
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent *event){
        // ko gremo z misko cez gumb jo prebarvamo
        QBrush brush;
        brush.setStyle(Qt::SolidPattern);
        brush.setColor(mouseOverButtonColor);
        setBrush(brush);

}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent *event){
        // barvo gumba spremenimo nazaj na original ko misko odmaknemo z gumba
        QBrush brush;
        brush.setStyle(Qt::SolidPattern);
        brush.setColor(mouseAwayFromButtonColor);
        setBrush(brush);

}

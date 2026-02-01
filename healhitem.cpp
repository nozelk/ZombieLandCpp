#include "enemy.h"
#include "game.h"
#include "bullet.h"
#include "player.h"

#include <QList>
#include <QGraphicsRectItem>
extern Game *game;
extern bool deadPlayer;

Item::Item(QGraphicsItem *parent): QGraphicsPixmapItem (parent){
    itemEaten=false;
    setPos(rand()%2500,rand()%2500);
    setPixmap(QPixmap(":/pictures/iteamh.png"));

    itemTime = new QTimer(this);
    connect(itemTime,SIGNAL(timeout()),this,SLOT(dotik()));
    itemTime->start(10);

}

bool Item::getItemEaten()
{
    return itemEaten;
}

void Item::setItemEatenToFalse()
{
    itemEaten = false;
}
void Item::setItemEatenToTrue()
{
    itemEaten = true;
}

void Item::dotik(){

    QList<QGraphicsItem *> colliding_items = collidingItems();

    for(int i=0;i<colliding_items.size();++i){
        if(typeid (*(colliding_items[i])) == typeid (Player)){
            itemEaten = true;
            game->heal(10);
            itemTime->stop();
            game->scene->removeItem(this);
            delete this;

        }
    }
}




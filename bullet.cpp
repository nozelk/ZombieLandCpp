#include "bullet.h"
#include "game.h"
#include <QTimer>
#include <QtDebug>

extern Game *game;

Bullet::Bullet(QGraphicsItem *parent): QGraphicsPixmapItem(parent){

   setPixmap(QPixmap(":/pictures/bullet.png")); // 25x20
   setTransformOriginPoint(50,50);
   direction=game->player->getDirection();
   if(direction==1){ // right
       setPos(game->player->x()+80,game->player->y()+50);
   }else if(direction==2){ // down
       setPos(game->player->x()+40,game->player->y()+100);
   }else if(direction==3){ // left
       setPos(game->player->x()/*-25*/,game->player->y()+50);
   }else if(direction==4){ // up
       setPos(game->player->x()+40,game->player->y());
   }

   moveTime = new QTimer(this);
   connect(moveTime,SIGNAL(timeout()),this,SLOT(moveBullet()));
   moveTime->start(30);
   game->scene->addItem(this);

}

void Bullet::moveBullet(){

   if(direction==1){ // right
       setPos(x()+10,y());
   }else if(direction==2){ // down
       setPos(x(),y()+10);
   }else if(direction==3){ // left
       setPos(x()-10,y());
   }else if(direction==4){ // up
       setPos(x(),y()-10);
   }

   if(x()<(0-90) || x()>game->getW()+25){
       game->scene->removeItem(this);
       delete moveTime;
       delete this;
       return;
   }

   if(y()<(0-90) || y()>(game->getH()+20)){
       game->scene->removeItem(this);
       delete moveTime;
       delete this;
       return;
   }
}

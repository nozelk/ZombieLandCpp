#include "boss.h"
#include "game.h"
#include "bullet.h"

#include <QList>
#include <QGraphicsRectItem>
extern Game *game;
extern bool deadPlayer;

Boss::Boss(QGraphicsItem *parent): QGraphicsPixmapItem (parent){
    deadBoss=false;
    g=false;
    tmp=10;
    health=tmp*50;
    tmphealth=health;
    qDebug() <<"Pred "<< health;
    damage = 30;
    qDebug() <<"Pred "<< damage;
    int random;
    random = rand()%4;
    moveX=0;
    moveY=0;
    if(random==0){
        setPos(-100,rand()%(game->getH()-100));
        setPixmap(QPixmap(":/pictures/bosse.png"));
        /*
         random = rand()%4;
         if(random==0){
            setPixmap(QPixm ap(":/slike/Smajli.png"));
         }else if(random==1){
            setPixmap(QPixmap(":/Images/Boss_Right_2"));
         }else if(random==2){...}
        */
        direction = 1;
    }
    else if(random == 1){
        setPos(game->getW(),rand()%(game->getH()-100));
        setPixmap(QPixmap(":/pictures/bosse.png"));
        direction = 3;
    }
    else if(random == 2){
        setPos(rand()%(game->getW()-100),-100);
        setPixmap(QPixmap(":/pictures/bosse.png"));
        direction = 3;
    }
    else if(random == 3){
        setPos(rand()%(game->getW()-100),game->getH());
        setPixmap(QPixmap(":/pictures/bosse.png"));
        direction = 3;
    }
    bossSpawned=true;
    setTransformOriginPoint(50,50);

    bossTime = new QTimer(this);
    connect(bossTime,SIGNAL(timeout()),this,SLOT(bossMove()));
    bossTime->start(10);

}

void Boss::setDeadBoss(){
    deadBoss=true;
}

void Boss::collision(){

}
bool Boss::getDeadBoss(){
    return deadBoss;
}

void Boss::gold(){

    if(g==false){
        QTimer *goldTime = new QTimer(this);
        connect(goldTime,SIGNAL(timeout()),this,SLOT(gold()));
        goldTime->start(5);
        g=true;
    }
    // preverimo ce je krogla zadela sovraznika
    QList<QGraphicsItem *> colliding_items = collidingItems();

    for(int i=0;i<colliding_items.size();++i){

        if(typeid (*(colliding_items[i])) == typeid (Player)){
            game->moneyBoard->setCoins(game->moneyBoard->getCoins()+1000);
            game->scene->removeItem(this);
            delete this;
        }
    }
}

void Boss::bossMove(){

    int whichDir=rand()%2;
    int moveByX=1;
    int moveByY=1;

    /*
    QList<QGraphicsItem *> colliding_items = game->hospital->rect->collidingItems();

    for(int i=0;i<colliding_items.size();++i){

        if(Boss *Boss = dynamic_cast<Boss *>(colliding_items[i]){

        }
    }
    */
    if(deadBoss==false){
    if(x()<game->player->x() && y()<game->player->y()){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/bosse.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()+moveByY);
        }


    }else if(x()>game->player->x() && y()>game->player->y()){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/bosse.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()<game->player->x() && y()>game->player->y()){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/bosse.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()>game->player->x() && y()<game->player->y()){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/bosse.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()+moveByY);
        }
    }else if(x()>game->player->x() && y()==game->player->y()){
        setPos(x()-moveByX,y());
        if(direction==1){
            setPixmap(QPixmap(":/pictures/bosse.png"));
            direction=3;
        }
    }else if(x()<game->player->x() && y()==game->player->y()){
        setPos(x()+moveByX,y());
        if(direction==3){
            setPixmap(QPixmap(":/pictures/bosse.png"));
            direction=1;
        }
    }else if(x()==game->player->x() && y()>game->player->y()){
        setPos(x(),y()-moveByY);
    }else if(x()==game->player->x() && y()<game->player->y()){
        setPos(x(),y()+moveByY);
    }
/* if(x()<game->hospital->x()+125 && y()<game->hospital->y()+125){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()+moveByY);
        }


    }else if(x()>game->hospital->x()+125 && y()>game->hospital->y()+125){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()<game->hospital->x()+125 && y()>game->hospital->y()+125){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()>game->hospital->x()+125 && y()<game->hospital->y()+125){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()+moveByY);
        }
    }else if(x()>game->hospital->x()+125 && y()==game->hospital->y()+125){
        setPos(x()-moveByX,y());
        if(direction==1){
            setPixmap(QPixmap(":/pictures/Smajli.png"));
            direction=3;
        }
    }else if(x()<game->hospital->x()+125 && y()==game->hospital->y()+125){
        setPos(x()+moveByX,y());
        if(direction==3){
            setPixmap(QPixmap(":/pictures/Smajli.png"));
            direction=1;
        }
    }else if(x()==game->player->x()+125 && y()>game->hospital->y()+125){
        setPos(x(),y()-moveByY);
    }else if(x()==game->hospital->x()+125 && y()<game->hospital->y()+125){
        setPos(x(),y()+moveByY);
    }
*/

    QList<QGraphicsItem *> colliding_items = collidingItems();

    for(int i=0;i<colliding_items.size();++i){
        if(typeid (*(colliding_items[i])) == typeid (Bullet)){
            if(tmphealth>0){
                game->scene->removeItem(colliding_items[i]);
                delete colliding_items[i];
                tmphealth-=20;
                qDebug() <<"Healt po "<< tmphealth;
            }else{
            deadBoss = true;
            game->scene->removeItem(colliding_items[i]);
            delete colliding_items[i];
            setPixmap(QPixmap(":/pictures/coins2.png"));
            setPos(x()+30,y()+30);
            bossTime->stop();
            tmp+=10;
            game->increaseScore(200);
            gold();
            }
        }else if(typeid (*(colliding_items[i])) == typeid (Player)){
            deadBoss = true;
            setPixmap(QPixmap(":/pictures/coins2.png"));
            setPos(x()+30,y()+30);
            bossTime->stop();
            gold();
            game->increaseScore(100);
            game->player->decreaseHPtoTen();
            game->scene->removeItem(this);
            delete this;
        }
    }

    }
}


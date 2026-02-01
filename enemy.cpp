#include "enemy.h"
#include "game.h"
#include "bullet.h"

#include <QList>
#include <QGraphicsRectItem>
extern Game *game;
extern bool deadPlayer;

Enemy::Enemy(QGraphicsItem *parent): QGraphicsPixmapItem (parent){
    deadEnemy=false;
    g=false;
    damage = 10;
    int random;
    random = rand()%4;
    moveX=0;
    moveY=0;
    if(random==0){
        setPos(-100,rand()%(game->getH()-100));
        setPixmap(QPixmap(":/pictures/Smajli.png"));
        /*
         random = rand()%4;
         if(random==0){
            setPixmap(QPixm ap(":/slike/Smajli.png"));
         }else if(random==1){
            setPixmap(QPixmap(":/Images/Enemy_Right_2"));
         }else if(random==2){...}
        */
        direction = 1;
    }
    else if(random == 1){
        setPos(game->getW(),rand()%(game->getH()-100));
        setPixmap(QPixmap(":/pictures/Smajli.png"));
        direction = 3;
    }
    else if(random == 2){
        setPos(rand()%(game->getW()-100),-100);
        setPixmap(QPixmap(":/pictures/Smajli.png"));
        direction = 3;
    }
    else if(random == 3){
        setPos(rand()%(game->getW()-100),game->getH());
        setPixmap(QPixmap(":/pictures/Smajli.png"));
        direction = 3;
    }
    enemySpawned=true;
    setTransformOriginPoint(50,50);

    enemyTime = new QTimer(this);
    connect(enemyTime,SIGNAL(timeout()),this,SLOT(enemyMove()));
    enemyTime->start(10);

}

void Enemy::setDeadEnemy(){
    deadEnemy=true;
}

void Enemy::collision(){

}
bool Enemy::getDeadEnemy(){
    return deadEnemy;
}

void Enemy::gold(){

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
            game->moneyBoard->setCoins(game->moneyBoard->getCoins()+200);
            game->scene->removeItem(this);
            delete this;
        }
    }
}

void Enemy::enemyMove(){

    int whichDir=rand()%2;
    int moveByX=1;
    int moveByY=1;

    /*
    QList<QGraphicsItem *> colliding_items = game->hospital->rect->collidingItems();

    for(int i=0;i<colliding_items.size();++i){

        if(Enemy *enemy = dynamic_cast<Enemy *>(colliding_items[i]){

        }
    }
    */
    if(deadEnemy==false){
    if(x()<game->player->x() && y()<game->player->y()){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()+moveByY);
        }


    }else if(x()>game->player->x() && y()>game->player->y()){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()<game->player->x() && y()>game->player->y()){
        if(whichDir==0){
            setPos(x()+moveByX,y());
            if(direction==3){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=1;
            }
        }else{
            setPos(x(),y()-moveByY);
        }
    }else if(x()>game->player->x() && y()<game->player->y()){
        if(whichDir==0){
            setPos(x()-moveByX,y());
            if(direction==1){
                setPixmap(QPixmap(":/pictures/Smajli.png"));
                direction=3;
            }
        }else{
            setPos(x(),y()+moveByY);
        }
    }else if(x()>game->player->x() && y()==game->player->y()){
        setPos(x()-moveByX,y());
        if(direction==1){
            setPixmap(QPixmap(":/pictures/Smajli.png"));
            direction=3;
        }
    }else if(x()<game->player->x() && y()==game->player->y()){
        setPos(x()+moveByX,y());
        if(direction==3){
            setPixmap(QPixmap(":/pictures/Smajli.png"));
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
            deadEnemy = true;
            game->scene->removeItem(colliding_items[i]);
            delete colliding_items[i];
            setPixmap(QPixmap(":/pictures/Coins_1.gif"));
            setPos(x()+30,y()+30);
            enemyTime->stop();
            game->increaseScore(10);
            gold();
        }else if(typeid (*(colliding_items[i])) == typeid (Player)){
            deadEnemy = true;
            setPixmap(QPixmap(":/pictures/Coins_1.gif"));
            setPos(x()+30,y()+30);
            enemyTime->stop();
            gold();
            game->increaseScore(5);
            game->scene->removeItem(this);
            game->player->decreaseHP(damage);
            delete this;
        }
    }

    }
}



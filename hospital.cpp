#include "hospital.h"
#include "hospitalmenu.h"
#include "game.h"
#include "button.h"

#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QList>
#include <QThread>
#include <QTimer>
#include <QDebug>
#include <QGraphicsRectItem>
#include <windows.h>
#include <QLine>

extern Game *game;
extern bool deadPlayer;

bool Hospital::menuOpened = false;


Hospital::Hospital(QGraphicsItem *parent): QGraphicsPixmapItem (parent){

    setPixmap(QPixmap(":/pictures/bolnica.png")); // 350x350
    setPos(game->getW()/2-125,game->getH()/2-125);
    //setPos(rand()%(game->getW()-350),rand()%(game->getH()-350));

    // na vsako milisekundo preverjamo ce se je player zaletu v island
    checker = new QTimer(this);
    connect(checker,SIGNAL(timeout()),this,SLOT(check()));
    checker->start(1);

    // vsakih 100 milisekund povecamo proizvodnjo coinsov
    moneyIncrease = new QTimer(this);
    connect(moneyIncrease,SIGNAL(timeout()),this,SLOT(increaseMoney()));
    moneyIncrease->start(100);

    acquired = false;
    money = 0;
    level = 1;
    i = 0;

    QPen pen;
    pen.setWidth(25);
    pen.setColor(Qt::red);

    /*QLineF l1(game->mapToScene(25,game->height()-20),game->mapToScene(25+health,game->height()-20));
    healthBar = new QGraphicsLineItem(l1);
    healthBar->setPen(pen);
    healthBar->setZValue(1);
    game->scene->addItem(healthBar);*/

    //rect = new QGraphicsRectItem(this);
    //rect->setRect(0,0,325,325);
    //rect->setPos(x()+6,y()+12);
    //game->scene->addItem(rect);
    /*
    islandSpawned = false;

    QList<QGraphicsItem *> colliding_items = collidingItems();

    while(islandSpawned == false){

        setPos(rand()%(game->getW()-350),rand()%(game->getH()-350));

        for(int i=0;i<colliding_items.size();++i){

            if(typeid (*(colliding_items[i])) == typeid (Player)){

                islandSpawned = false;
                break;

            }else{

                islandSpawned = true;
            }

        }

    }


    if(islandSpawned == true){

        game->scene->addItem(this);
    }
    */
}

bool Hospital::getMenuOpened(){
    return menuOpened;
}

void Hospital::setMenuOpened(bool a){
    menuOpened = a;
}


void Hospital::check(){

    QList<QGraphicsItem *> colliding_items = collidingItems();

    for(int i=0;i<colliding_items.size();++i){

        if(typeid (*(colliding_items[i])) == typeid (Player)){

            if(game->player->getDirection() == 1)
                            game->player->setPos(game->player->x()-20,game->player->y());
                        else if(game->player->getDirection() == 2)
                            game->player->setPos(game->player->x(),game->player->y()-20);
                        else if(game->player->getDirection() == 3)
                            game->player->setPos(game->player->x()+20,game->player->y());
                        else if(game->player->getDirection() == 4)
                            game->player->setPos(game->player->x(),game->player->y()+20);

            hospitalMenu = new HospitalMenu(acquired,money,level);
            menuOpened = true;

            // vsako milisekundo preverimo ce je uporabnik zaprl Hospital menu
            checker2 = new QTimer(this);
            connect(checker2,SIGNAL(timeout()),this,SLOT(check2()));
            checker2->start(1);
            checker->stop();
        }

    }
}
// ce je uporabnika zaprl island menu ga sprostimo iz pomnilnika
void Hospital::check2(){

    if(menuOpened==false){
        delete hospitalMenu;
        qDebug() << "neki";
        checker->start(1);
        checker2->stop();
    }
}
// ce je player kupil island, potem island proizvaja vsakih 100 milisekund denar
void Hospital::increaseMoney(){

        if(acquired==true){

            money+=level;
            game->moneyBoard->setCoins(game->moneyBoard->getCoins()+(money));
            money = 0;
            game->player->setFocus();

            if(menuOpened==true)
                  hospitalMenu->moneyTextMake();

        }
}

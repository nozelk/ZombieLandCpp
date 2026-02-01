#include "hospitalmenu.h"
#include "game.h"

#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QList>
#include <QThread>
#include <QTimer>
#include <QDebug>
#include <QGraphicsRectItem>
#include <QApplication>
#include <QCursor>
#include <windows.h>
#include <QString>

extern Game *game;

HospitalMenu::HospitalMenu(bool &acquired, int &m, int &n, QGraphicsItem *parent): QGraphicsPixmapItem (parent){

    ac = &acquired;
    isClosed = 0;
    if(*ac==false)
        isClosed = 1;
    coins = &m;
    level = &n;

    // ce ima uporabnik vec coinsov kot nagradnja zahteva nastavimo check na true
    if(*level*200<game->moneyBoard->getCoins())
        check=true;
    else
        check=false;
    if(5000<game->moneyBoard->getCoins())
        check2=true;
    else
        check2=false;

    rect = new QGraphicsRectItem;
    rect->setRect(0,0,250,250);

    // postavimo okvir cist desno spodi od view
    rect->setPos(game->mapToScene(game->width(),game->height()));
    rect->setX(rect->x()-275);
    rect->setY(rect->y()-265);

    //rect->setBrush(QBrush(QImage(":/Images/Background_2.png")));
    rect->setPen(Qt::NoPen);
    game->scene->addItem(rect);

    // prikazemo cursor nazaj in ga damo na sredino okvirja
    //setCursor(QPixmap(":/Images/Mouse_Cursor_1.png"));
    QApplication::setOverrideCursor(cursor());
    //cursor().setPos(game->mapToGlobal(QPoint((rect->x(),rect->y()))));
    cursor().setPos(game->mapToGlobal(QPoint(game->width()-(148),game->height()-52)));

    upgradeOrBuyPic = new QGraphicsPixmapItem;
    collectPic = new QGraphicsPixmapItem;

    // ce player se ni kupil otoka naredimo najprej samo en button kjer pise buy da lahko kupi otok (z bool ac preverjamo ce je otok ze playerjov ali ne)
    if(*ac==false){
       // ustvarimo buy pic za buy button
       upgradeOrBuyButton = new Button(100,30,"Buy","green",true,"darkGreen","green");
       upgradeOrBuyButton->setPos(rect->x() + 75,rect->y() + 200);
       upgradeOrBuyPic->setPos(rect->x() + 72,rect->y() + 85);
       upgradeOrBuyPic->setPixmap(QPixmap(":/pictures/BuyBuilding_1.png"));
       game->scene->addItem(upgradeOrBuyButton);
       game->scene->addItem(upgradeOrBuyPic);
       connect(upgradeOrBuyButton,SIGNAL(clicked()),this,SLOT(setAcquiredToTrue()));

       // naredimo text kjer izpise kateri level je otok
       upgradeOrBuyText = new QGraphicsTextItem(this);
       upgradeOrBuyText->setPlainText(QString("COST \n ")+ QString::number(350));
       upgradeOrBuyText->setDefaultTextColor(Qt::yellow);
       upgradeOrBuyText->setFont(QFont("times",18,100));
       upgradeOrBuyText->setPos(rect->x() + 90,rect->y() + 20);
       game->scene->addItem(upgradeOrBuyText);

    }else{

        // ustvarimo upgrade pic za upgrade button
        // preverimo ce ima uporabnik vec coinsov kolikor jih nagradnja zahteva pobarvamo gumb na zeleno, ce pa manj pa na rdece
        if(check==true){
            upgradeOrBuyButton = new Button(100,30,"Upgrade","green",true,"darkGreen","green");
        }else{
            upgradeOrBuyButton = new Button(100,30,"Upgrade","red",true,"darkRed","red");
        }

        if(check2==true){
            collectButton = new Button(100,30,"UPGRADE TO","green",true,"darkGreen","green");
        }else{
            collectButton = new Button(100,30,"UPGRADE TO","red",true,"darkRed","red");
        }
        // dodamo slikco "arrow up" za upgrade
        upgradeOrBuyPic->setPixmap(QPixmap(":/pictures/ArrowUp_1.png"));
        upgradeOrBuyPic->setPos(rect->x() + 10,rect->y() + 75);
        game->scene->addItem(upgradeOrBuyPic);

        // naredimo text kjer izpise kateri level je otok
        upgradeOrBuyText = new QGraphicsTextItem(this);
        upgradeOrBuyText->setPlainText(QString("LEVEL \n    ")+ QString::number(*level));
        upgradeOrBuyText->setDefaultTextColor(Qt::yellow);
        upgradeOrBuyText->setFont(QFont("times",19,100));
        upgradeOrBuyText->setPos(rect->x() + 16, rect->y() + 5);
        game->scene->addItem(upgradeOrBuyText);


        // naredimo text kjer izpise koliko coinsov je otok proizvedel
        moneyText = new QGraphicsTextItem(this);
        moneyText->setPlainText(QString(playerMode));
        moneyText->setDefaultTextColor(Qt::yellow);
        moneyText->setFont(QFont("times",18,100));
        moneyText->setPos(rect->x() + 144,rect->y() + 5);
        game->scene->addItem(moneyText);


        // nastavimo pozicijo upgrade buttona ter povezemo z funkcijo ki na vsak pritisk na gumb poveca level otoka za ena ( ce ima player dovolj coinsov)
        upgradeOrBuyButton->setPos(rect->x() + 10,rect->y() + 195);
        connect(upgradeOrBuyButton,SIGNAL(clicked()),this,SLOT(increaseLevel()));
        game->scene->addItem(upgradeOrBuyButton);

        // nastavimo pozicijo collect buttona ter povezemo z funkcijo ki na vsak pritisk na gumb poveca stevilo coinsov uporabnika za toliko kolikor je (otok)proizvedel
        collectButton->setPos(rect->x() + 140,rect->y() + 195);
        connect(collectButton,SIGNAL(clicked()),this,SLOT(nextPlayer()));
        game->scene->addItem(collectButton);

        // dodamo slikco "coins" za collect
        collectPic->setPixmap(QPixmap(":/pictures/heal.png")); // 100x100
        collectPic->setPos(rect->x() + 140,rect->y() + 70);
        game->scene->addItem(collectPic);


    }

}

void HospitalMenu::moneyTextMake(){

    // preverimo ce je gumb trenutno rdec preverimo ce ima player trenutno vec coinsov kot jih je potrebno za nadgradno in ce ima spremenimo gumb na zeleno(in obratno ce ima manj kot potrebno)
    if(check==true){
        if((*level)*200>game->moneyBoard->getCoins()){
            game->scene->removeItem(upgradeOrBuyButton);
            delete upgradeOrBuyButton;
            upgradeOrBuyButton = new Button(100,30,"Upgrade","red",true,"darkRed","red");
            upgradeOrBuyButton->setPos(rect->x() + 10,rect->y() + 195);
            connect(upgradeOrBuyButton,SIGNAL(clicked()),this,SLOT(increaseLevel()));
            game->scene->addItem(upgradeOrBuyButton);
            check=false;
        }
    }else if(check==false){
        if((*level)*200<game->moneyBoard->getCoins()){
            game->scene->removeItem(upgradeOrBuyButton);
            delete upgradeOrBuyButton;
            upgradeOrBuyButton = new Button(100,30,"Upgrade","green",true,"darkGreen","green");
            upgradeOrBuyButton->setPos(rect->x() + 10,rect->y() + 195);
            connect(upgradeOrBuyButton,SIGNAL(clicked()),this,SLOT(increaseLevel()));
            game->scene->addItem(upgradeOrBuyButton);
            check=true;
        }
    }

    if(check2==true){
        if(5000>game->moneyBoard->getCoins()){
            game->scene->removeItem(collectButton);
            delete collectButton;
            collectButton = new Button(100,30,"UPGRADE TO","red",true,"darkRed","red");
            collectButton->setPos(rect->x() + 140,rect->y() + 195);
            connect(collectButton,SIGNAL(clicked()),this,SLOT(nextPlayer()));
            game->scene->addItem(collectButton);
            check2=false;
        }
    }else if(check2==false){
        if(5000<game->moneyBoard->getCoins()){
            game->scene->removeItem(collectButton);
            delete collectButton;
            collectButton = new Button(100,30,"UPGRADE TO","green",true,"darkGreen","green");
            collectButton->setPos(rect->x() + 140,rect->y() + 195);
            connect(collectButton,SIGNAL(clicked()),this,SLOT(nextPlayer()));
            game->scene->addItem(collectButton);
            check2=true;
        }
    }
}

HospitalMenu::~HospitalMenu(){
    if(isClosed==1){
        game->scene->removeItem(upgradeOrBuyButton);
        game->scene->removeItem(upgradeOrBuyPic);
        game->scene->removeItem(upgradeOrBuyText);
        game->scene->removeItem(rect);
        delete upgradeOrBuyButton;
        delete upgradeOrBuyPic;
        delete upgradeOrBuyText;
        delete rect;

        QApplication::setOverrideCursor(Qt::BlankCursor);
    }else{
        game->scene->removeItem(upgradeOrBuyButton);
        game->scene->removeItem(collectButton);
        game->scene->removeItem(upgradeOrBuyPic);
        game->scene->removeItem(collectPic);
        game->scene->removeItem(moneyText);
        game->scene->removeItem(upgradeOrBuyText);
        game->scene->removeItem(rect);
        delete upgradeOrBuyButton;
        delete collectButton;
        delete upgradeOrBuyPic;
        delete collectPic;
        delete moneyText;
        delete upgradeOrBuyText;
        delete rect;

        QApplication::setOverrideCursor(Qt::BlankCursor);
    }
}


void HospitalMenu::setAcquiredToTrue(){
    // nastavimo acquired na true, kar pomeni da je island kupljen
    if(*ac==false){

        if(game->moneyBoard->getCoins() >= 350){
            game->moneyBoard->setCoins(game->moneyBoard->getCoins()-350);
            *ac = true;
            Hospital::setMenuOpened(false);
        }else{
            qDebug() << "not enough monay";
        }
    }

    game->player->setFocus();
}

void HospitalMenu::nextPlayer(){

    if(game->moneyBoard->getCoins() >= 2500 && game->player->getMaxHealth()==30){
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-2500);
        game->player->setMaxHealth(60);
        Hospital::setMenuOpened(false);
        qDebug() << game->player->getMaxHealth();
    }
    else if(game->moneyBoard->getCoins() >= 5000 && game->player->getMaxHealth()==60){
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-5000);
        game->player->setMaxHealth(100);
        Hospital::setMenuOpened(false);

        qDebug() << game->player->getMaxHealth();
    }
    else if(game->moneyBoard->getCoins() >= 7500 && game->player->getMaxHealth()==100){
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-7500);
        game->player->setMaxHealth(150);
        Hospital::setMenuOpened(false);

        qDebug() << game->player->getMaxHealth();
    }
    else if(game->moneyBoard->getCoins() >= 10000 && game->player->getMaxHealth()==150){
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-10000);
        game->player->setMaxHealth(200);
        Hospital::setMenuOpened(false);

        qDebug() << game->player->getMaxHealth();
    }
    else if(game->moneyBoard->getCoins() >= 15000 && game->player->getMaxHealth()==200){
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-15000);
        game->player->setMaxHealth(300);
        Hospital::setMenuOpened(false);

        qDebug() << game->player->getMaxHealth();
    }
    else if(game->player->getMaxHealth()==300){
        qDebug() << "MAX HP";
    }
}

// ce ima uporabik dovolj coinsov za nadgradnjo islanda povecamo level za + 1
void HospitalMenu::increaseLevel(){
    if(*level*200<=game->moneyBoard->getCoins()){
        qDebug() << *level;
        game->moneyBoard->setCoins(game->moneyBoard->getCoins()-(*level)*200);
        *level+=1;
        qDebug() << *level;
        upgradeOrBuyText->setPlainText(QString("LEVEL \n    ")+ QString::number(*level));
    }
    game->player->setFocus();
}

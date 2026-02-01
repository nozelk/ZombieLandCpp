#include "player.h"
#include "game.h"
#include "bullet.h"
#include "hospital.h"
#include "bullet.h"


#include <QKeyEvent>
#include <QBrush>
#include <QTimer>
#include <QDebug>
#include <fstream>


extern Game *game;
extern bool deadPlayer;

Player::Player(QGraphicsItem *parent): QGraphicsPixmapItem (parent){

    playerMode = 1;
    setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
    direction = 3;
    leftOrRight = 3;
    helpingNumber = 0;
    bulletNext = true;
    maxhealth = 30;
    health = maxhealth;

    QPen pen;
    pen.setWidth(25);
    pen.setColor(Qt::red);

    QLineF l1(game->mapToScene(25,game->height()-20),game->mapToScene(25+health,game->height()-20));
    healthBar = new QGraphicsLineItem(l1);
    healthBar->setPen(pen);
    healthBar->setZValue(1);
    game->scene->addItem(healthBar);

    tillNextBullet = new QTimer;
    connect(tillNextBullet,SIGNAL(timeout()),this,SLOT(increaseNum()));
    tillNextBullet->stop();

}

void Player::keyPressEvent(QKeyEvent *event){

    game->player->setFocus();

  // ce player ni mrtev
  if(deadPlayer==false){

  // ce je odprt settings menu alpa island menu player nemore nic prtisniti razen ESC
  if(Hospital::getMenuOpened()==false && game->getSettingsMenuOpened()==false){

    if(event->key() == Qt::Key_Left || event->key() == Qt::Key_A){

        if(pos().x() > 0)
        setPos(x()-20,y());
        /*if(playerMode==1){*/
            setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
       /* }else if(playerMode==2){
            setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
        }*/
        direction = 3;
        leftOrRight = 3;
        game->centerOn(this);
        game->moneyBoard->setMoneyBoardPos();
        game->player->setHealthBarPos();
        game->score->setScorePos();
        if(game->getPauseMode()){
            game->pauseText->setPos(game->mapToScene(game->width()-340,0));
        }

    }else if(event->key() == Qt::Key_Right || event->key() == Qt::Key_D){

        if(pos().x() + 100 < game->getW())
        setPos(x()+20,y());
        /*if(playerMode==1){*/
            setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
       /* }else if(playerMode==2){
            setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
        }*/
        direction = 1;
        leftOrRight = 1;
        game->centerOn(this);
        game->moneyBoard->setMoneyBoardPos();
        game->player->setHealthBarPos();
        game->score->setScorePos();
        if(game->getPauseMode()){
            game->pauseText->setPos(game->mapToScene(game->width()-340,0));
        }

    }else if(event->key() == Qt::Key_Up || event->key() == Qt::Key_W){

        if(pos().y() > 0)
        setPos(x(),y()-20);
        if(direction == 1)
                setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
        else if(direction == 3)
            setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
        direction=4;
        game->centerOn(this);
        game->moneyBoard->setMoneyBoardPos();
        game->player->setHealthBarPos();
        game->score->setScorePos();
        if(game->getPauseMode()){
            game->pauseText->setPos(game->mapToScene(game->width()-340,0));
        }

    }else if(event->key() == Qt::Key_Down || event->key() == Qt::Key_S){

        if(pos().y() + 105 < game->getH())
        setPos(x(),y()+20);
            if(direction == 1)
                setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
            else if(direction == 3)
                setPixmap(QPixmap(":/pictures/Flamenck.png")); // 100x100
        direction = 2;
        game->centerOn(this);
        game->moneyBoard->setMoneyBoardPos();
        game->player->setHealthBarPos();
        game->score->setScorePos();
        if(game->getPauseMode()){
            game->pauseText->setPos(game->mapToScene(game->width()-340,0));
        }

    }else if(event->key() == Qt::Key_Space){
            if(bulletNext == true || num > 5){
                 Bullet *bullet = new Bullet;
                 bulletNext = false;
                 tillNextBullet->start(10);
                 num = 0;
            }else if(bulletNext==false && num <  5){
                bulletNext=true;
                tillNextBullet->stop();
            }
  }}
        // ce ni nc odprt s prtiskom na ESC odpremo settings menu, ce je
        // settings menu ali pa island menu odprt ga s prtiskom na ESC zapremo
        if(event->key() == Qt::Key_Escape){
                qDebug()<<"esc";
                if(Hospital::getMenuOpened()==true)
                    Hospital::setMenuOpened(false);
                else if(game->getSettingsMenuOpened()==false)
                    game->settingsMenu();
                else if(game->getSettingsMenuOpened()==true)
                    game->settingsMenuDelete();

        }



}
}

/*void bulletfire(QMouseEvent *event){
    QDebug()<<ui->plot->xAis;
}
*/

void Player::setHealthBarPos(){
    QLineF l1(game->mapToScene(25,game->height()-20),game->mapToScene(25+health,game->height()-20));
    healthBar->setLine(l1);
}

/*void Player::setScorePos(){
    QLineF l2(game->mapToScene(25,game->height()-20),game->mapToScene(25+health,game->height()-20));
    healthBar->setLine(l2);
}*/

void Player::decreaseHP(int a){
    health = health - a;
    setHealthBarPos();

    if(health <= 0){
        game->score->write();
        game->close();
    }
}

void Player::decreaseHPtoTen(){
    health=10;
    qDebug() << "Lajf " << health;
}
void Player::healthadd(int x){
    if(health==maxhealth){}
    else{
    health+=10;}
    qDebug() << "Lajf " << health;
}
void Player::increaseMaxHealth(int x){
    maxhealth+=x;
}
void Player::increaseNum(){
    num++;
}
// vrne 1(desno) ali 3(levo)
int Player::getLeftOrRightDirection(){
    return leftOrRight;
}
// vrne eno izmed vseh stiri directions
int Player::getDirection(){
    return direction;
}

void Player::setMaxHealth(int n){
    maxhealth = n;
    health = n;
}

int Player::getMaxHealth(){
    return maxhealth;
}



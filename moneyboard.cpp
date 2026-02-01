#include "moneyboard.h"
#include "game.h"

#include <QFont>

extern Game *game;

MoneyBoard::MoneyBoard(QGraphicsItem *parent): QGraphicsTextItem (parent){
    // player zacne z 950 coinsov
    coins = 250000;

    // ustvarimo text Coins in stevilo coinsov ki jih player trenutno ima
    // poziciramo na (0,0) od viewa
    setPlainText(QString("Coins: ")+ QString::number(coins));
    setDefaultTextColor(Qt::yellow);
    setFont(QFont("times",19,100));  // QFont(times roman, velikost crk)
    setPos(game->mapToScene(0,0));
    setZValue(1);
}

int MoneyBoard::getCoins(){
    return coins;
}

void MoneyBoard::setCoins(int num){
    coins = num;
    setPlainText(QString("Coins: ")+ QString::number(coins));

}

void MoneyBoard::setMoneyBoardPos(){
    setPos(game->mapToScene(0,0));
}

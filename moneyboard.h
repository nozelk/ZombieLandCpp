#ifndef MONEYBOARD_H
#define MONEYBOARD_H


#include <QGraphicsTextItem>

class MoneyBoard: public QGraphicsTextItem{
    int health;
public:
    MoneyBoard(QGraphicsItem *parent=0);
    int getCoins();
    void setCoins(int num);
    void setMoneyBoardPos();
private:
    int coins;
};

#endif // MONEYBOARD_H

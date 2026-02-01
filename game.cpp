#include "game.h"
#include "button.h"
#include "player.h"
#include "hospital.h"
#include "enemy.h"
#include "boss.h"
#include "healhitem.h"

#include <QMainWindow>
#include <QGraphicsScene>
#include <QDebug>
#include <QObject>
#include <QGraphicsTextItem>
#include <QGraphicsTextItem>
#include <QWidget>
#include <QBrush>
#include <QImage>
#include <QTimer>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QApplication>
#include <QPixmap>
#include <QPoint>

extern bool deadPlayer;

int Game::helpingNum = 0;

Game::Game(QWidget *parent)
{
    scene = new QGraphicsScene();
    scene->setSceneRect(0,0,800,600);

    setScene(scene);    // == view->setScene(scene)
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); //(znebimo se sliderjov na desni strani) == view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff)
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);   //(znebimo se sliderjov na spodnji strani) == view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff)
    setFixedSize(800,600);  // == view->setFixedSize(800,600);

    score=0;
    secondsTillResurrection=0;
    time = 1;
    pause = 30;
    pauseMode = false;
    level = 1;
    menu = false;
    show();
}

void Game::mainMenu(){

    // nardimo title in 3 gumbe na katere lahko uporabnik zacne igrati igrco, prvi gumb zacne igrco ostala 2 pa jo zapreta

    QGraphicsTextItem *title = new QGraphicsTextItem("Zombie Land");
    QFont titleFont("comic sans",50);
    title->setFont(titleFont);

    int xPos = this->width()/2 - title->boundingRect().width()/2;
    int yPos = 150;
    title->setPos(xPos,yPos);
    scene->addItem(title);

    // ustvarimo start gumb
    playButton = new Button( 200,50,"Play","darkCyan",true,"cyan","darkCyan");
    int pxPos = this->width()/2 - playButton->boundingRect().width()/2;
    int pyPos = 275;
    playButton->setPos(pxPos,pyPos);
    connect(playButton,SIGNAL(clicked()),this,SLOT(start()));
    scene->addItem(playButton);


    // ustvarimo quit button s katerim uporabnik zapre igrco
    quitButton = new Button(200,50,"Quit","darkCyan",true,"cyan","darkCyan");
    int qxPos = this->width()/2 - quitButton->boundingRect().width()/2;
    int qyPos = 395;
    quitButton->setPos(qxPos,qyPos);
    connect(quitButton,SIGNAL(clicked()),this,SLOT(close()));
    scene->addItem(quitButton);
}

void Game::settingsMenu(){

    // s prtiskom na ESC uporabnik odpre settings menu v katerem lahko zapre igrco alpa nadaljuje igranje
    // ima tudi opcijo povecat zaslon na fullscreen (in ko je v fullscreenu nazaj v windowed mode)

    menu = true;
    QApplication::setOverrideCursor(cursor());
    cursor().setPos(mapToGlobal(QPoint(width()/2,height()/2)));

    resumeButton = new Button(250,50,"RESUME","white",true,"gray","white");
    resumeButton->setPos(mapToScene(width()/2-125,height()/2-125));
    connect(resumeButton,SIGNAL(clicked()),this,SLOT(settingsMenuDelete()));
    scene->addItem(resumeButton);

    // ce je helpingNum==0 pomeni da je uporabnik v windowed modu, ce pa ni 0 je pa v fullscreenu
    if(helpingNum==0)
        fullScreenButton = new Button(250,50,"FULLSCREEN MODE","white",true,"gray","white");
    else
        fullScreenButton = new Button(250,50,"WINDOWED MODE","white",true,"gray","white");
    fullScreenButton->setPos(mapToScene(width()/2-125,height()/2-25));
    connect(fullScreenButton,SIGNAL(clicked()),this,SLOT(setGameToFullScreen()));
    scene->addItem(fullScreenButton);

    quitButton = new Button(250,50,"EXIT","white",true,"gray","white");
    quitButton->setPos(mapToScene(width()/2-125,height()/2+75));
    connect(quitButton,SIGNAL(clicked()),this,SLOT(close()));
    scene->addItem(quitButton);

}

void Game::setGameToFullScreen(){
    if(helpingNum==0){
        showFullScreen();


            centerOn(player);
            player->setFocus();
        resumeButton->setPos(mapToScene(width()/2-125,height()/2-125));
        fullScreenButton->setPos(mapToScene(width()/2-125,height()/2-25));
        quitButton->setPos(mapToScene(width()/2-125,height()/2+75));
        fullScreenButton->text->setPlainText("WINDOWED MODE");
        helpingNum = 1;
        scene->removeItem(resumeButton);
        scene->removeItem(fullScreenButton);
        scene->removeItem(quitButton);
        scene->addItem(resumeButton);
        scene->addItem(fullScreenButton);
        scene->addItem(quitButton);
        moneyBoard->setMoneyBoardPos();
        score->setScorePos();
        player->setHealthBarPos();
        scene->removeItem(moneyBoard);
        scene->addItem(moneyBoard);
        scene->removeItem(score);
        scene->addItem(score);
        scene->removeItem(player->healthBar);
        scene->addItem(player->healthBar);
        if(pauseMode==true){
            scene->removeItem(pauseText);
            scene->addItem(pauseText);
            pauseText->setPos(mapToScene(width()-340,0));
        }
        cursor().setPos(mapToGlobal(QPoint(width()/2,height()/2)));
    }else{
        //setFixedSize(1000,800);
        showNormal();
        setFixedSize(1001,800);
        setFixedWidth(width()+1);
        centerOn(player);
        player->setFocus();
        resumeButton->setPos(mapToScene(width()/2-125,height()/2-100));
        fullScreenButton->setPos(mapToScene(width()/2-125,height()/2-25));
        quitButton->setPos(mapToScene(width()/2-125,height()/2+75));
        fullScreenButton->text->setPlainText("FULLSCREEN MODE");
        helpingNum=0;
        moneyBoard->setMoneyBoardPos();
        score->setScorePos();
        player->setHealthBarPos();
        if(pauseMode==true){
            scene->removeItem(pauseText);
            scene->addItem(pauseText);
            pauseText->setPos(mapToScene(width()-340,0));
        }
        cursor().setPos(mapToGlobal(QPoint(width()/2,height()/2)));
    }
}

void Game::settingsMenuDelete(){
    // ce uporabnik prtisn na "RESUME" gumb zapre setting menu in ga sprosti iz pomnilnika
    scene->removeItem(quitButton);
    scene->removeItem(resumeButton);
    scene->removeItem(fullScreenButton);
    delete quitButton;
    delete resumeButton;
    delete fullScreenButton;

    menu = false;
    QApplication::setOverrideCursor(Qt::BlankCursor);
        centerOn(player);
        player->setFocus();
}

bool Game::getSettingsMenuOpened(){
    return menu;
}

bool Game::getPauseMode(){
    return pauseMode;
}


void Game::spawnPlayer(){
    secondsTillResurrection++;

    if(secondsTillResurrection==5){
        /*scene->removeItem(deadCamera);
        delete deadCamera;*/

        //player = new Player;
        player->setPos(w/2-50,h/2+250);
        player->setFlag(QGraphicsItem::ItemIsFocusable);
        player->setFocus();
        scene->addItem(player);
        centerOn(player);

        secondsTillResurrection=0;
        deadPlayer=false;
        PlayerResurrectionTimer->stop();
        moneyBoard->setMoneyBoardPos();
        score->setScorePos();
        player->setHealthBarPos();

        if(pauseMode==true)
            pauseText->setPos(mapToScene(width()-340,0));

        if(menu == true){
            resumeButton->setPos(mapToScene(width()/2-125,height()/2-125));
            fullScreenButton->setPos(mapToScene(width()/2-125,height()/2-25));
            quitButton->setPos(mapToScene(width()/2-125,height()/2+75));

            scene->removeItem(resumeButton);
            scene->removeItem(fullScreenButton);
            scene->removeItem(quitButton);
            scene->addItem(resumeButton);
            scene->addItem(fullScreenButton);
            scene->addItem(quitButton);

        }
    }
}

int Game::getW(){
    return w;
}

int Game::getH(){
    return h;
}
int Game::getWView()
{
    return wView;
}

int Game::getHView()
{
    return hView;
}
void Game::start(){

    w = 2500;
    h = 2500;

    scene->clear();
    setSceneRect(0,0,w,h);
    setBackgroundBrush(QBrush(QImage(":/pictures/Forest2.png")));
    setFixedSize(1000,800);
    wView=1000;
    hView=800;

    //showFullScreen();
    QApplication::setOverrideCursor(Qt::BlankCursor);
    //setCursor(QPixmap(":/Images/Mouse_Cursor_1.png"));
    //QApplication::setOverrideCursor(cursor());
    setAttribute(Qt::WA_TransparentForMouseEvents);

    // ustvarimo playerja
    player = new Player;
    player->setPos(w/2-50,h/2+250);
    player->setFlag(QGraphicsItem::ItemIsFocusable);
    player->setFocus();
    scene->addItem(player);

    // nacentriramo view na playerja
    centerOn(player);
    // ustvarimo gold text ki se nahaja levo zgoraj od viewa
    moneyBoard = new MoneyBoard();
    scene->addItem(moneyBoard);

    score = new Score();
    scene->addItem(score);
    score->setScorePos();
    player->setHealthBarPos();

    timeIncrease = new QTimer;
    connect(timeIncrease,SIGNAL(timeout()),this,SLOT(increaseTime()));
    timeIncrease->start(1000);
    /*
    deadCamera = new DeadCamera;
    deadCamera->setPos(player->x(),player->y());

    if(dead==true){
        deadCamera->setFlag(QGraphicsItem::ItemIsFocusable);
        deadCamera->setFocus();
        centerOn(deadCamera);
        scene->addItem(deadCamera);
        deadCamera->rect().isEmpty();
        deadCamera->setPen(Qt::NoPen);
    }
    */


    hospital = new Hospital;
    scene->addItem(hospital);

    enemyTime = new QTimer();
    connect(enemyTime,SIGNAL(timeout()),this,SLOT(spawnEnemy()));
    enemyTime->start(5000);

    QTimer *itemTime = new QTimer();
    connect(itemTime,SIGNAL(timeout()),this,SLOT(spawnItem()));
    itemTime->start(35000);


}

void Game::spawnEnemy(){

    enemy = new Enemy;
    scene->addItem(enemy);
}

void Game::spawnItem(){
    qDebug() << "poof item";
    item = new Item;
    scene->addItem(item);
}

void Game::spawnBoss(){
        qDebug()<<"boss";
        boss = new Boss;
        scene->addItem(boss);
}

void Game::increaseTime(){

    time++;
    qDebug() << time;
    if(time==(0+(level*25))){
        pauseDecrease = new QTimer;
        connect(pauseDecrease,SIGNAL(timeout()),this,SLOT(decreasePause()));
        pauseDecrease->start(1000);

        // naredimo text ki izpise koliko casa ima se player na voljo preden se zacne nov level
        pauseText = new QGraphicsTextItem();
        pauseText->setPlainText(QString("TIME TILL NEXT LEVEL: ")+ QString::number(pause));
        pauseText->setDefaultTextColor(Qt::yellow);
        pauseText->setFont(QFont("times",18,100));
        pauseText->setPos(mapToScene(width()-340,0));
        pauseText->setZValue(1);
        scene->addItem(pauseText);

        timeIncrease->stop();
        time=0;
        pauseMode=true;
        level++;
        qDebug() << "Level " << level;
        if(level%2==0){
            spawnBoss();
        }
        qDebug() << "pause game";
    }
}

void Game::decreasePause(){
    pause--;
    pauseText->setPlainText(QString("TIME TILL NEXT LEVEL: ")+ QString::number(pause));
    if(pause==0){
        timeIncrease->start(1000);
        pause=30;
        enemyTime->start(5000);
        pauseMode=false;
        scene->removeItem(pauseText);
        delete pauseText;
        delete pauseDecrease;
    }
}
void Game::increaseScore(int x){
    score->setScore(x);
}
void Game::heal(int x){
    qDebug() << "add lajf";
    player->healthadd(x);
}
/*
void Game::mousePressEvent(QMouseEvent *event){
    player->setFocus();
}

void Game::mouseDoubleClickEvent(QMouseEvent *event){
    player->setFocus();
}

void Game::wheelEvent(QWheelEvent *event){
    player->setFocus();
}
*/

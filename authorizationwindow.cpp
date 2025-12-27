#include "authorizationwindow.h"
#include "ui_authorizationwindow.h"
#include "productframe.h"
#include "global.h"

#include <QDebug>
#include <QTimer>
#include <ctime>
#include <cstdlib>
#include <QFont>
AuthorizationWindow::AuthorizationWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::AuthorizationWindow)
{
    timer = new QTimer(this);
    timer->setSingleShot(true);
    ui->setupUi(this);
    ui->FR_Captha->setVisible(false);
    ui->BTN_CheckCaptha->setVisible(false);
    connect(ui->BTN_Authorization,&QPushButton :: clicked,this,&AuthorizationWindow ::authorization);
    connect(ui->BTN_CheckCaptha,&QPushButton :: clicked,this,&AuthorizationWindow ::checkCaptha);
    connect(timer, &QTimer::timeout, this, &AuthorizationWindow::captchaTimeout);
}

AuthorizationWindow::~AuthorizationWindow()
{
    delete ui;
}
void AuthorizationWindow::authorization()
{
    if(ui->LE_Login->text().length()>0){
        if(ui->LE_Password->text().length()>0){
            db = QSqlDatabase :: database("auth_db");
            if(getDBConnection(db)){
                QSqlQuery query(db);
                query.prepare("SELECT RoleName from userdata join roledata  on roledata.RoleID = userdata.RoleId where Login like ? and Password like ? ;");
                query.addBindValue(ui->LE_Login->text());
                query.addBindValue(ui->LE_Password->text());
                query.exec();
                if(query.next()){
                    QString role = query.value(0).toString();
                    currentUserRole = role;
                    ProductFrame *product_w = new ProductFrame();
                    qDebug()<<"Вы зашли как "<<currentUserRole;
                    this->hide();
                    product_w->show();
                    while(product_w->isVisible()){
                        QApplication::processEvents();
                    }
                    delete product_w;
                    ui->LE_Login->clear();
                    ui->LE_Password->clear();
                    this->show();
                }
                else{
                    ShowMessageBox("Ошибка авторизации!", "Неправильный логин или пароль",QMessageBox :: Ok,QMessageBox :: Critical);
                    setCaptha();
                    ui->LE_Login->clear();
                    ui->LE_Password->clear();
                }
            }
            else{
                ShowMessageBox("Ошибка БД","Неудачное подключение к БД",QMessageBox :: Ok,QMessageBox :: Critical);
            }
        }
        else ShowMessageBox("Ошибка авторизации","Введите логин или пароль!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
    else {
        ShowMessageBox("Ошибка авторизации","Введите логин или пароль!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}

void AuthorizationWindow::captchaTimeout()
{
    ui->BTN_CheckCaptha->setEnabled(true);
}

void AuthorizationWindow::checkCaptha()
{
    QString userInput = ui->LE_Captha->text();

    if(userInput == trueCaptha){
        ShowMessageBox("Каптча верная!", "Вы успешно прошли каптчу, можете продолжать вход",QMessageBox::Ok, QMessageBox::Information);
        ui->BTN_Authorization->setEnabled(true);
        ui->FR_Captha->setVisible(false);
        ui->BTN_CheckCaptha->setVisible(false);
        ui->LE_Captha->clear();
        if(timer->isActive()) {
            timer->stop();
        }
    }
    else {
        ShowMessageBox("Каптча неверная!", "Попробуйте ещё раз через 10 секунд",QMessageBox::Ok, QMessageBox::Critical);

        ui->BTN_CheckCaptha->setEnabled(false);
        timer->start(10000);
        ui->LE_Captha->clear();
        setCaptha();
    }
}


void AuthorizationWindow::setCaptha()
{
    ui->BTN_CheckCaptha->setVisible(true);
    ui->FR_Captha->setVisible(true);
    QString chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ@$0123456789";
    srand(time(0));
    int random = rand() % 3;
    QString captha1 = QString(chars[rand() % chars.size()]);
    QString captha2 = QString(chars[rand() % chars.size()]);
    QString captha3 = QString(chars[rand() % chars.size()]);
    QString captha4 = QString(chars[rand() % chars.size()]);
    trueCaptha = captha1 + captha2 + captha3 + captha4;
    ui->LB_Captha1->setText(captha1);
    ui->LB_Captha2->setText(captha2);
    ui->LB_Captha3->setText(captha3);
    ui->LB_Captha4->setText(captha4);

    if(random == 1 )
    {
        ui->LB_Captha1->setStyleSheet("font-style:italic;");
    }
    else if (random == 2 ) {
        ui->LB_Captha1->setStyleSheet("font-weight: bold;");
    }
    else {
        ui->LB_Captha1->setStyleSheet("color: grey;");

    }
    if(ui->FR_Captha->isVisible()){
        ui->BTN_Authorization->setEnabled(false);
    }
}





//зайти как гость
void AuthorizationWindow::on_BTN_Guest_clicked()
{
    ProductFrame *product_w = new ProductFrame();
    this->hide();
    product_w->show();
    while(product_w->isVisible()){
        QApplication::processEvents();
    }
    delete product_w;
    ui->LE_Login->clear();
    ui->LE_Password->clear();
    this->show();

}


#include "global.h"

bool getDBConnection(QSqlDatabase db)
{
    if(db.isOpen()==true)
    {
        return true;
    }
    else
    {
        db.setHostName("localhost");
        db.setPort(3306);
        db.setDatabaseName("ostin4");
        db.setUserName("root");
        db.setPassword("63511");
        return db.open();
    }
}

int ShowMessageBox (QString title,QString text, QMessageBox :: Button button, QMessageBox :: Icon icon){
    QMessageBox msg;
    msg.setText(text);
    msg.setWindowTitle(title);
    msg.setDefaultButton(button);
    msg.setIcon(icon);
    return msg.exec();
}

int ShowMessageChoise(QString title, QString text, QList<QMessageBox::Button> buttonList, QMessageBox::Icon icon)
{
    QMessageBox msg;
    msg.setText(text);
    msg.setWindowTitle(title);
    for(QMessageBox :: Button button : buttonList){
        msg.addButton(button);
    }
    msg.setDefaultButton(buttonList.at(0));
    msg.setIcon(icon);
    return msg.exec();
}

QString generateConnect()
{
    QString dbCh = "ABCDEFGHIJKLMNOPQRSTUVWXYZqwertyuiopasdfghjklzxcvbnm1234567890";
    QString value = "";

    int maxSize = rand() % 15 + 1;

    for(int i = 0; i < maxSize; i++)
    {
        value += dbCh.at(rand() % dbCh.size());
    }

    return value;
}

QString currentUserRole = "";

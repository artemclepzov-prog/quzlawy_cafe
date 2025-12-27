#ifndef GLOBAL_H
#define GLOBAL_H

#include<QSqlDatabase>
#include<QSqlQuery>
#include<QMessageBox>
#include <QDebug>
#include <QSqlError>

bool getDBConnection(QSqlDatabase db);
int ShowMessageBox (QString title,QString text, QMessageBox :: Button button, QMessageBox :: Icon icon);
int ShowMessageChoise(QString title,QString text,QList<QMessageBox::Button>buttonList,QMessageBox::Icon icon);
QString generateConnect();
extern QString currentUserRole;

#endif // GLOBAL_H

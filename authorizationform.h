#ifndef AUTHORIZATIONFORM_H
#define AUTHORIZATIONFORM_H


#include <QMainWindow>
#include "global.h"
#include <QTimer>

namespace Ui {
class AuthorizationWindow;
}

class AuthorizationWindow : public QMainWindow
{
    Q_OBJECT

public:
    AuthorizationWindow(QWidget *parent = nullptr);
    ~AuthorizationWindow();

    void setCaptha();

private:
    Ui::AuthorizationWindow *ui;
    QSqlDatabase db = QSqlDatabase :: addDatabase("QMYSQL","auth_db");
    QTimer *timer;
    QString trueCaptha;

public slots:
    void authorization();
    void  captchaTimeout();
    void checkCaptha();

private slots:
    void on_BTN_Guest_clicked();
};
#endif // AUTHORIZATIONFORM_H

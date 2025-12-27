#include "productpreview.h"
#include "ui_productpreview.h"
#include "global.h"
#include "addeditproductframe.h"

#include <QPixmap>
#include <QNetworkAccessManager>
#include <QNetworkReply>

ProductPreview::ProductPreview(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ProductPreview)
{
    ui->setupUi(this);
    dbRand = generateConnect();
    connect(ui->BTN_ProductCard, &QPushButton::clicked, this, &ProductPreview::openUpdateForm);

    dbPrev = QSqlDatabase::addDatabase("QMYSQL",dbRand);

}


ProductPreview::~ProductPreview()
{
    delete ui;
    dbPrev.close();
}

void ProductPreview::loadProductData(QString id)
{


    this->ID = id;
    dbPrev = QSqlDatabase::database(dbRand);
    if(getDBConnection(dbPrev))
    {
        QSqlQuery query(dbPrev);
        query.prepare("SELECT ClotheName,ClotheDesc,ClotheCoast,ClotheCount,ClothePhoto FROM clothes where ClotheId = ?;");
        query.addBindValue(id);
        query.exec();
        if(query.next())
        {
            ui->LB_ProductName->setText(query.value(0).toString());
            //ui->LB_ProductDesc->setText(query.value(1).toString());
            ui->LB_ProductCost->setText(query.value(2).toString());
            ui->LB_ProductQuantityInStock->setText(query.value(3).toString() + " шт.");

            if (query.value(4) != ""){

                QString photoUrl = query.value(4).toString().trimmed();

                if (photoUrl.isEmpty()) {
                    ui->LB_ProductPhoto->setPixmap(QPixmap(":/images/no-photo.png")); // запасная локальная картинка
                } else if (photoUrl.startsWith("http://") || photoUrl.startsWith("https://")) {
                    // Это интернет-ссылка — грузим асинхронно
                    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

                    connect(manager, &QNetworkAccessManager::finished, this, [=](QNetworkReply *reply) {
                        if (reply->error() == QNetworkReply::NoError) {
                            QPixmap pix;
                            pix.loadFromData(reply->readAll());
                            if (!pix.isNull()) {
                                ui->LB_ProductPhoto->setPixmap(pix.scaled(
                                    ui->LB_ProductPhoto->size(),
                                    Qt::KeepAspectRatio,
                                    Qt::SmoothTransformation));
                            } else {
                                ui->LB_ProductPhoto->setText("Ошибка загрузки изображения");
                            }
                        } else {
                            qDebug() << "Ошибка сети:" << reply->errorString();
                            ui->LB_ProductPhoto->setText("Нет соединения");
                        }
                        reply->deleteLater();
                        manager->deleteLater(); // важно!
                    });

                    manager->get(QNetworkRequest(QUrl(photoUrl)));
                } else {
                    // Это локальный путь (на всякий случай поддерживаем оба варианта)
                    QPixmap pix(photoUrl);
                    if (!pix.isNull()) {
                        ui->LB_ProductPhoto->setPixmap(pix.scaled(
                            ui->LB_ProductPhoto->size(),
                            Qt::KeepAspectRatio,
                            Qt::SmoothTransformation));
                    } else {
                        ui->LB_ProductPhoto->setText("Файл не найден");
                    }
                }

            }
            else
            {
                ui->LB_ProductPhoto->setPixmap(QPixmap("C:/qt project/DE_V5_Rusakov/Товар_import/picture.png"));
            }
            int ProductCount = query.value(3).toInt();
            if(ProductCount <= 0){
                ui->LB_ProductAvailability->setText("Нет наличии");
                ui->frame->setStyleSheet("background-color:grey");
            }
            else
            {
                ui->frame->setStyleSheet("");
                ui->LB_ProductAvailability->setText("В наличии");
            }

        }

        else
            ShowMessageBox("Ошибка!","Ошибка чтения данных БД!",QMessageBox ::Ok,QMessageBox::Critical);
    }
    else {
        ShowMessageBox("Отсутсвует подключение к БД","Ошибка!",QMessageBox ::Ok,QMessageBox::Critical);

    }
}


void ProductPreview::openUpdateForm()
{

    AddEditProductFrame *edit = new AddEditProductFrame();
    connect(edit, &AddEditProductFrame::addInfo, this, &ProductPreview::updateInfo);
    this->setEnabled(false);
    emit showed(false);
    edit->loadData(ID);
    edit->loadProductData(ID);
    edit->show();
    while(edit->isVisible())
    {
        QApplication :: processEvents();
    }

    delete edit;
    emit showed(true);
    this->setEnabled(true);

}






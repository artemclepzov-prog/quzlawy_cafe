#include "addeditproductframe.h"
#include "ui_addeditproductframe.h"
#include <ctime>
#include <QSqlError>
#include <cstdlib>
#include <QProcess>
#include <QFileDialog>
#include <QNetworkAccessManager>
#include <QNetworkReply>



//СДЕЛАТЬ РЕДАКТИРОВАНИЕ ТОВАРА
//РАЗОБРАТЬСЯ С КНОПКОЙ РЕДАКТИРВОАНИЯ ТОВАРА ЧТОБЫ ОНА НЕ ОТОБРАЖАЛАСЬ У ОБЫЧНОГО ПОЛЬЗОВАТЕЛЯ
//ПОПРАВИТЬ ОТОБРАЖЕНИЕ ДАННЫХ ПРИ РЕДАКТИРОВАНИИ В loadData
AddEditProductFrame::AddEditProductFrame(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::AddEditProductFrame)
{
    ui->setupUi(this);
    dbRand = generateConnect();

    db = QSqlDatabase::addDatabase("QMYSQL",dbRand);
    if(currentUserRole == "Админ"){
        ui->BTN_EditClothe->setVisible(true);
    }
    else  ui->BTN_EditClothe->setVisible(false);
    connect(ui->BTN_Apply,&QPushButton ::clicked, this, &AddEditProductFrame :: applyChanges);
    connect(ui->BTN_DeleteProduct,&QPushButton ::clicked, this, &AddEditProductFrame :: deleteProduct);
    connect(ui->BTN_ProductLoadImg,&QPushButton ::clicked, this, &AddEditProductFrame :: addImage);
    connect(ui->CHB_UseURL,&QCheckBox ::clicked, this, &AddEditProductFrame :: useURL);
    connect(ui->LE_SearchType,&QLineEdit:: textChanged,this,&AddEditProductFrame :: searchType);
    ui->LB_ProductPhoto->setPixmap(QPixmap("C:/qt project/DE_V5_Rusakov/Товар_import/picture.png"));
    showSize();
    showCategory();
    showGender();
    showStructure();


}

AddEditProductFrame::~AddEditProductFrame()
{
    delete ui;
}

void AddEditProductFrame::showSize()
{
    db = QSqlDatabase :: database(dbRand);
    if(getDBConnection(db)==true){
        QSqlQuery query(db);
        query.exec("select SizeName from sizedata");
        while(query.next()){
            ui->CB_Size->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}




// void AddEditProductFrame::setCrtRole(QString role)
// {
//     rolecrt = role;
//     updateBTNedit();
// }

// void AddEditProductFrame::updateBTNedit()
// {
//     if(rolecrt == "Админ"){
//         ui->BTN_EditClothe->setVisible(true);

//     }
//     else {
//         ui->BTN_EditClothe->setVisible(false);
//     }
// }


void AddEditProductFrame::showCategory()
{
    db = QSqlDatabase :: database(dbRand);
    if(getDBConnection(db)==true){
        QSqlQuery query(db);
        query.exec("select TypeName from type");
        while(query.next()){
            ui->CB_ProductCategory->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}

void AddEditProductFrame::showGender()
{
    db = QSqlDatabase :: database(dbRand);
    if(getDBConnection(db)==true){
        QSqlQuery query(db);
        query.exec("select SexName from type_sex");
        while(query.next()){
            ui->CB_Gender->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}

void AddEditProductFrame::showStructure()
{
    db = QSqlDatabase :: database(dbRand);
    if(getDBConnection(db)==true){
        QSqlQuery query(db);
        query.exec("select SructureName from structure");
        while(query.next()){
            ui->CB_Structure->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}



void AddEditProductFrame::loadData(QString id)
{
    currentId = id;
    db = QSqlDatabase ::database(dbRand);
    if(getDBConnection(db))
    {
        QSqlQuery query(db);
        query.prepare("select ClotheName,TypeName,ClotheCount,ClotheCoast,ClotheDesc,ClothePhoto,SexName,SructureName,SizeName from clothes "
                      "join sizedata on sizedata.SizeId = clothes.ClotheSizeId join type on type.TypeId = clothes.ClotheType "
                      "join structure on structure.StructureID = clothes.ClotheStructureId join type_sex on type_sex.SexId = clothes.TypeSexId where ClotheId = ?");
        query.addBindValue(id);
        query.exec();
        query.next();
        ui->LB_Title->setText("Изменение записи  № "+ currentId);
        ui->LE_ProductName->setText(query.value(0).toString());
        for(int i = 0; i < ui->CB_ProductCategory->count();i ++){
            if(ui->CB_ProductCategory->itemText(i)==query.value(1).toString()){
                ui->CB_ProductCategory->setCurrentIndex(i);
                break;
            }
        }
        for(int i = 0; i < ui->CB_Gender->count();i ++){
            if(ui->CB_Gender->itemText(i)==query.value(6).toString()){
                ui->CB_Gender->setCurrentIndex(i);
                break;
            }
        }

        for(int i = 0; i < ui->CB_Structure->count();i ++){
            if(ui->CB_Structure->itemText(i)==query.value(7).toString()){
                ui->CB_Structure->setCurrentIndex(i);
                break;
            }
        }

        for(int i = 0; i < ui->CB_Size->count();i ++){
            if(ui->CB_Size->itemText(i)==query.value(8).toString()){
                ui->CB_Size->setCurrentIndex(i);
                break;
            }
        }
        ui->SB_ProductQuanity->setValue(query.value(2).toInt());
        ui->DSB_ProductCost->setValue(query.value(3).toDouble());
        ui->PTE_ProductDescription->setPlainText(query.value(4).toString());
        if (query.value(5) != ""){

            QString photoUrl = query.value(5).toString().trimmed();

            if (photoUrl.isEmpty()) {
                ui->LB_ProductPhoto->setPixmap(QPixmap("C:/qt project/DE_V5_Rusakov/Товар_import/picture.png"));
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

    }
    else {
        ShowMessageBox("Ошибка","Ошибка подключения к бд!",QMessageBox :: Ok,QMessageBox :: Critical);

    }
}


void AddEditProductFrame::applyChanges()
{
    if(ui->LE_ProductName->text().length()>0)
    {
        if(ui->CB_ProductCategory->currentIndex()>-1)
        {
            if(ui->DSB_ProductCost->value()>0.0)
            {
                if(ui->PTE_ProductDescription->toPlainText().length()>0)
                {
                    db = QSqlDatabase :: database(dbRand);
                    if(getDBConnection(db)==true){
                        QSqlQuery query(db);
                        QString typeSexId = "",typeId="",sizeId="",structureId ="";

                        query.prepare("select TypeId from type where TypeName = ?");
                        query.addBindValue(ui->CB_ProductCategory->currentText());
                        query.exec();
                        query.next();
                        typeId = query.value(0).toString();


                        query.prepare("select SexId from type_sex where SexName = ?");
                        query.addBindValue(ui->CB_Gender->currentText());
                        query.exec();
                        query.next();
                        typeSexId = query.value(0).toString();


                        query.prepare("select StructureID from structure where SructureName = ?");
                        query.addBindValue(ui->CB_Structure->currentText());
                        query.exec();
                        query.next();
                        structureId = query.value(0).toString();


                        query.prepare("select SizeId from sizedata where SizeName = ?");
                        query.addBindValue(ui->CB_Size->currentText());
                        query.exec();
                        query.next();
                        sizeId = query.value(0).toString();


                        if(currentId == "") //добавление
                        {

                            query.prepare("INSERT INTO `ostin4`.`clothes` (`ClotheName`,`TypeSexId`,`ClotheCoast`,`ClotheSizeId`,`ClotheType`,`ClotheDesc`,`ClotheCount`,`ClothePhoto`,`ClotheStructureId`) VALUES(?,?,?,?,?,?,?,?,?);");
                            query.addBindValue(ui->LE_ProductName->text());
                            query.addBindValue(typeSexId);
                            query.addBindValue(ui->DSB_ProductCost->value());
                            query.addBindValue(sizeId);
                            query.addBindValue(typeId);
                            query.addBindValue(ui->PTE_ProductDescription->toPlainText());
                            query.addBindValue(ui->SB_ProductQuanity->value());
                            if(ui->CHB_UseURL->isChecked()){
                                query.addBindValue(ui->LE_URLPhoto->text());
                            }
                            else{
                                query.addBindValue(img);
                            }
                            query.addBindValue(structureId);
                            if(!query.exec())
                            {
                                ShowMessageBox("Ошибка добавления в таблицу", "Проверьте данные!",QMessageBox :: Ok,QMessageBox :: Critical);
                                return;
                            }
                            query.exec("select max(ClotheId) from clothes;");
                            query.next();
                            currentId = query.value(0).toString();
                            if(ShowMessageBox("Успешно!","Данные нового товара успешно добавлены в БД!",QMessageBox::Ok,QMessageBox :: Information)==QMessageBox :: Ok)
                            {

                            }
                            emit addInfo();
                            this->close();
                        }
                        else //редактированиее
                        {
                            QSqlQuery queryImg(db);
                            query.prepare("UPDATE `ostin4`.`clothes` SET  `ClotheName` = ?, `TypeSexId` = ?, `ClotheCoast` = ?,`ClotheSizeId` = ?,`ClotheType` = ?, `ClotheDesc` = ?, `ClotheCount` = ?, `ClothePhoto` = ?, `ClotheStructureId` = ? WHERE `ClotheId` = ?;");
                            query.addBindValue(ui->LE_ProductName->text());
                            query.addBindValue(typeSexId);
                            query.addBindValue(ui->DSB_ProductCost->value());
                            query.addBindValue(sizeId);
                            query.addBindValue(typeId);
                            query.addBindValue(ui->PTE_ProductDescription->toPlainText());
                            query.addBindValue(ui->SB_ProductQuanity->value());
                            //photo

                            queryImg.prepare("select ClothePhoto from clothes where ClotheId = ?");
                            queryImg.addBindValue(currentId);
                            queryImg.exec();
                            queryImg.next();

                            QString imgSave =img.isEmpty() ? queryImg.value(0).toString() :img;

                            if(ui->CHB_UseURL->isChecked()){
                                query.addBindValue(ui->LE_URLPhoto->text());
                            }
                            else{
                                query.addBindValue(imgSave);
                            }
                            query.addBindValue(structureId);
                            query.addBindValue(currentId);
                            if(!query.exec())
                            {
                                ShowMessageBox("Ошибка обновления данных!","Проверьте данные!",QMessageBox:: Ok,QMessageBox :: Critical);
                                qDebug()<< query.lastError().text();
                                return;
                            }
                            if(ShowMessageBox("Успешно!","Данные выбранного материала успешно обновлены!",QMessageBox:: Ok,QMessageBox :: Information))
                            {

                            }
                            emit addInfo();
                            this->close();
                        }
                    }
                    else
                    {
                        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
                    }
                }
                else ShowMessageBox("Ошибка добаления", "Укажите описание товара!", QMessageBox :: Ok, QMessageBox ::Critical);
            }
            else ShowMessageBox("Ошибка добаления", "Укажите значение цены товара!", QMessageBox :: Ok, QMessageBox ::Critical);
        }
        else ShowMessageBox("Ошибка добаления", "Укажите категорию товара!", QMessageBox :: Ok, QMessageBox ::Critical);
    }
    else ShowMessageBox("Ошибка добаления", "Укажите название товара!", QMessageBox :: Ok, QMessageBox ::Critical);
}

void AddEditProductFrame::addImage()
{

    QFileDialog fd;
    fd.setAcceptMode(QFileDialog::AcceptOpen);
    fd.setViewMode(QFileDialog::Detail);
    fd.setFileMode(QFileDialog::ExistingFile);
    fd.setWindowTitle("Выберите фото товара");
    fd.setNameFilter("Image (*.png *.jpg *.jpeg *.webp)");

    if (fd.exec()) {
        QPixmap image;
        img = fd.selectedFiles().first(); // сохраняем путь
        if (image.load(img)) {
            ui->LB_ProductPhoto->setPixmap(image.scaled(
                ui->LB_ProductPhoto->geometry().width(),
                ui->LB_ProductPhoto->geometry().height(),
                Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }

    }

}
void AddEditProductFrame::toggleTabIndex(int index)
{
    ui->TBW_AddEditShow->setCurrentIndex(index);
}

void AddEditProductFrame::useURL()
{
    if(ui->CHB_UseURL->isChecked())
    {
        ui->LE_URLPhoto->setEnabled(true);
        ui->BTN_ProductLoadImg->setEnabled(false);
    }
    else{
        ui->BTN_ProductLoadImg->setEnabled(true);
        ui->LE_URLPhoto->setEnabled(false);
        ui->LE_URLPhoto->clear();
    }
}




void AddEditProductFrame::loadProductData(QString id)
{
    currentId = id;
    db = QSqlDatabase::database(dbRand);;
    if(!getDBConnection(db))
    {
        ShowMessageBox("Не удалось подключиться к БД!", "Ошибка", QMessageBox::Ok, QMessageBox::Critical);
        return;
    }

    QSqlQuery query(db);

    QString baseQuery = R"(
        SELECT
            clothes.ClothePhoto,
            clothes.ClotheName,
            type.TypeName,
            clothes.ClotheDesc,
            clothes.ClotheCoast,
            sizedata.SizeName,
            structure.SructureName
        FROM clothes
        JOIN type ON type.TypeId = clothes.ClotheType
        JOIN sizedata ON sizedata.SizeId = clothes.ClotheSizeId
        JOIN structure ON structure.StructureID = clothes.ClotheStructureId
        WHERE clothes.ClotheId = ?;
        )";

    query.prepare(baseQuery);
    query.addBindValue(currentId);

    if(query.exec() && query.next())
    {

        //Фото
        currentPhotoLink = query.value(0).toString();

        //Имя товара
        ui->LE_Name->setText("Наименование: "+ query.value(1).toString());

        //Размер
        ui->LE_Size->setText("Размер: " +query.value(5).toString());

        //Описани
        ui->PTE_Desc->setPlainText("Описание: "+query.value(3).toString());

        //Характеристики
        ui->LE_Type->setText("Тип товара: "+query.value(2).toString());

        //Состав
        ui->LE_Structure->setText("Структура: " + query.value(6).toString());

        //Цена
        ui->LE_Price->setText("Цена: " + query.value(4).toString());


        // Загружаем фото товара — поддержка URL и локальных путей
        if (currentPhotoLink.isEmpty())
        {
            ui->LE_Photo->setText("Фото отсутствует");
            ui->LE_Photo->setPixmap(QPixmap()); // очищаем старое изображение
        }
        else if (currentPhotoLink.startsWith("http://", Qt::CaseInsensitive) ||
                 currentPhotoLink.startsWith("https://", Qt::CaseInsensitive))
        {
            // Это интернет-ссылка — грузим асинхронно
            QNetworkAccessManager *manager = new QNetworkAccessManager(this);
            connect(manager, &QNetworkAccessManager::finished, this, [this, manager](QNetworkReply *reply)
                    {
                        if (reply->error() == QNetworkReply::NoError)
                        {
                            QPixmap pix;
                            if (pix.loadFromData(reply->readAll()) && !pix.isNull())
                            {
                                ui->LE_Photo->setPixmap(pix.scaled(
                                    ui->LE_Photo->size(),
                                    Qt::KeepAspectRatio,
                                    Qt::SmoothTransformation));
                            }
                            else
                            {
                                ui->LE_Photo->setText("Ошибка формата изображения");
                            }
                        }
                        else
                        {
                            ui->LE_Photo->setText("Нет интернета");
                            qDebug() << "Ошибка сети:" << reply->errorString();
                        }
                        reply->deleteLater();
                        manager->deleteLater();
                    });
            manager->get(QNetworkRequest(QUrl(currentPhotoLink)));
        }
        else
        {
            // Это локальный путь — пытаемся загрузить как файл
            QPixmap pix(currentPhotoLink);
            if (!pix.isNull())
            {
                ui->LE_Photo->setPixmap(pix.scaled(
                    ui->LE_Photo->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation));
            }
            else
            {
                // Дополнительная проверка через QFileInfo (на случай некорректного пути)
                QFileInfo fileInfo(currentPhotoLink);
                if (fileInfo.exists() && fileInfo.isFile())
                {
                    QPixmap fallback(currentPhotoLink);
                    ui->LE_Photo->setPixmap(fallback.scaled(
                        ui->LE_Photo->size(),
                        Qt::KeepAspectRatio,
                        Qt::SmoothTransformation));
                }
                else
                {
                    ui->LE_Photo->setText("Файл не найден");
                }
            }
        }

    }
    else
    {
        ShowMessageBox("Ошибка", "Продукт не найден!", QMessageBox::Ok, QMessageBox::Warning);
        qDebug()<<"Error is: "+query.lastError().text();
    }
}

void AddEditProductFrame::searchType()
{
    ui->CB_ProductCategory->clear();
    db = QSqlDatabase ::database(dbRand);
    if(getDBConnection(db)){
        QSqlQuery query(db);
        query.prepare("Select TypeName FROM type where (TypeName like '%"+ ui->LE_SearchType->text()+ "%')");
        query.exec();
        while(query.next()){
            ui->CB_ProductCategory->addItem(query.value(0).toString());
        }
    }
}

void AddEditProductFrame::deleteProduct()
{
    db = QSqlDatabase ::database(dbRand);
    if(getDBConnection(db)){

        QSqlQuery query(db);
        QList<QMessageBox::Button>buttons ={QMessageBox::No,QMessageBox::Yes};
        if(ShowMessageChoise("Подтвердите ввод!","Вы действительнр хотите удалить запись?",buttons, QMessageBox :: Question)==QMessageBox::Yes)
        {
            query.prepare("DELETE FROM `ostin4`.`clothes` WHERE (`ClotheId` = ?);");
            query.addBindValue(currentId);
            query.exec();

            if(ShowMessageBox("Успешно", "Данные товара успешно удалены из БД!",QMessageBox::Ok,QMessageBox :: Information)==QMessageBox :: Ok)
            {

            }


            this->close();
        }
        else{
            ShowMessageBox("Принято!","Действие отменено пользователем",QMessageBox::Ok,QMessageBox::Information);
        }
        emit addInfo();
    }
}


//перейти к редактированию товара
void AddEditProductFrame::on_BTN_EditClothe_clicked()
{
    ui->TBW_AddEditShow->setCurrentIndex(1);
}




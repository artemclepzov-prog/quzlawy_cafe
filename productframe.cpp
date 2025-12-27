#include "productframe.h"
#include "ui_productframe.h"
#include "productpreview.h"
#include "global.h"
#include "addeditproductframe.h"
#include <QSqlError>

ProductFrame::ProductFrame(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ProductFrame)
{
    ui->setupUi(this);
    dbRand = generateConnect();
    db = QSqlDatabase::addDatabase("QMYSQL",dbRand);
    if(currentUserRole == "Админ"){
        ui->BTN_AddNewClothe->setVisible(true);
    }
    else ui->BTN_AddNewClothe->setVisible(false);

    connect(ui->CB_CostFilter, &QComboBox :: currentIndexChanged,this, &ProductFrame :: updateProductList);
    connect(ui->LE_Search, &QLineEdit :: textChanged,this, &ProductFrame :: updateProductList);
    connect(ui->BTN_ResetFilter, &QPushButton::clicked, this, &ProductFrame::on_BTN_ResetFilter_clicked);
    connect(ui->CHKB_Size_XS,  &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);
    connect(ui->CHKB_Size_S,   &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);
    connect(ui->CHKB_Size_M,   &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);
    connect(ui->CHKB_Size_L,   &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);
    connect(ui->CHKB_Size_XL,  &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);
    connect(ui->CHKB_Size_XXL, &QCheckBox::stateChanged, this, &ProductFrame::onSizeCheckBoxChanged);

    showStructure();
    showType();
    updateProductList();
}

ProductFrame::~ProductFrame()
{
    delete ui;
    db.close();
}

// Кнопки пола
void ProductFrame::on_BTN_Men_clicked()    { currentSexFilter = "Мужское";   updateProductList(); }
void ProductFrame::on_BTN_Women_clicked()  { currentSexFilter = "Женское";   updateProductList(); }
void ProductFrame::on_BTN_Boys_clicked()   { currentSexFilter = "Мальчик";   updateProductList(); }
void ProductFrame::on_BTN_Girls_clicked()  { currentSexFilter = "Девочка";   updateProductList(); }

void ProductFrame::on_BTN_AllSex_clicked()  { currentSexFilter.clear();      updateProductList(); }
// Комбобоксы
void ProductFrame::on_CMBB_TypeOfClothes_currentIndexChanged(int)
{
    currentTypeFilter = ui->CMBB_TypeOfClothes->currentText();
    if (currentTypeFilter == "Все" || currentTypeFilter.isEmpty())
        currentTypeFilter.clear();
    updateProductList();
}

void ProductFrame::on_CMBB_StructureOfClothes_currentIndexChanged(int)
{
    currentStructureFilter = ui->CMBB_StructureOfClothes->currentText();
    if (currentStructureFilter == "Все" || currentStructureFilter.isEmpty())
        currentStructureFilter.clear();
    updateProductList();
}
void ProductFrame::onSizeCheckBoxChanged()
{
    selectedSizes.clear();
    if (ui->CHKB_Size_XS->isChecked())  selectedSizes.insert("XS");
    if (ui->CHKB_Size_S->isChecked())   selectedSizes.insert("S");
    if (ui->CHKB_Size_M->isChecked())   selectedSizes.insert("M");
    if (ui->CHKB_Size_L->isChecked())   selectedSizes.insert("L");
    if (ui->CHKB_Size_XL->isChecked())  selectedSizes.insert("XL");
    if (ui->CHKB_Size_XXL->isChecked()) selectedSizes.insert("XXL");

    updateProductList();
}

//функция фильтрации и отображения всех карточек товара
void ProductFrame::updateProductList()
{
    ui->LW_ProductList->clear();

    db = QSqlDatabase::database(dbRand);
    if (!getDBConnection(db)) {
        ShowMessageBox("Ошибка!", "Ошибка подключения к БД!", QMessageBox::Ok, QMessageBox::Critical);
        return;
    }

    QSqlQuery query(db);

    // Базовый запрос
    QString command = R"(
        SELECT clothes.ClotheId
        FROM clothes
        JOIN type_sex ON clothes.TypeSexId = type_sex.SexId
        JOIN type ON clothes.ClotheType = type.TypeId
        JOIN structure ON clothes.ClotheStructureId = structure.StructureID
        JOIN sizedata ON clothes.ClotheSizeId = sizedata.SizeId
        WHERE 1=1
    )";

    // Список условий и параметров для привязки
    QStringList conditions;
    QList<QVariant> bindValues;
    QList<QString> paramNames;

    // 1. Поиск по названию
    QString searchText = ui->LE_Search->text().trimmed();
    if (!searchText.isEmpty()) {
        conditions << "(clothes.ClotheName LIKE :search)";
        bindValues << "%" + searchText + "%";
        paramNames << ":search";
    }

    // 2. Фильтр по полу
    if (!currentSexFilter.isEmpty()) {
        conditions << "type_sex.SexName = :sex";
        bindValues << currentSexFilter;
        paramNames << ":sex";
    }

    // 3. Фильтр по размерам (множественный!)
    if (!selectedSizes.isEmpty()) {
        QStringList sizeConditions;
        int index = 0;
        for (const QString &size : selectedSizes) {
            QString param = QString(":size%1").arg(index++);
            sizeConditions << "sizedata.SizeName = " + param;
            bindValues << size;
            paramNames << param;
        }
        conditions << "(" + sizeConditions.join(" OR ") + ")";
    }

    // 4. Фильтр по типу одежды
    if (!currentTypeFilter.isEmpty()) {
        conditions << "type.TypeName = :type";
        bindValues << currentTypeFilter;
        paramNames << ":type";
    }

    // 5. Фильтр по составу
    if (!currentStructureFilter.isEmpty()) {
        conditions << "structure.SructureName = :structure";
        bindValues << currentStructureFilter;
        paramNames << ":structure";
    }

    // Добавляем все условия
    if (!conditions.isEmpty()) {
        command += " AND " + conditions.join(" AND ");
    }

    // 6. Сортировка по цене
    switch (ui->CB_CostFilter->currentIndex()) {
    case 1: command += " ORDER BY clothes.ClotheCoast ASC"; break;
    case 2: command += " ORDER BY clothes.ClotheCoast DESC"; break;
    }

    command += ";";

    // Подготовка и привязка параметров
    query.prepare(command);
    for (int i = 0; i < bindValues.size(); ++i) {
        query.bindValue(paramNames[i], bindValues[i]);
    }

    qDebug() << "SQL Query:" << query.lastQuery();
    foreach (const QString &name, paramNames) {
        qDebug() << name << "=" << query.boundValue(name);
    }

    if (!query.exec()) {
        qDebug() << "SQL Error:" << query.lastError().text();
        ShowMessageBox("Ошибка SQL", query.lastError().text(), QMessageBox::Ok, QMessageBox::Critical);
        return;
    }

    // Отображаем карточки
    while (query.next()) {
        ProductPreview *productPrev = new ProductPreview();
        productPrev->loadProductData(query.value(0).toString());

        connect(productPrev, &ProductPreview::updateInfo, this, &ProductFrame::updateProductList);
        connect(productPrev, &ProductPreview::showed, this, &ProductFrame::toggleVisible);

        QListWidgetItem *item = new QListWidgetItem();
        item->setSizeHint(QSize(0, productPrev->height()));
        ui->LW_ProductList->addItem(item);
        ui->LW_ProductList->setItemWidget(item, productPrev);
    }
}

void ProductFrame::on_BTN_ResetFilter_clicked()
{
    // 1. Сбрасываем все переменные фильтров
    currentSexFilter.clear();
    selectedSizes.clear();
    currentTypeFilter.clear();
    currentStructureFilter.clear();

    // 2. Сбрасываем элементы интерфейса
    ui->LE_Search->clear();

    ui->CB_CostFilter->setCurrentIndex(0);  // Предполагаю, что 0 — это "Без сортировки"

    // Снимаем галочки со всех чекбоксов размеров
    ui->CHKB_Size_XS->setChecked(false);
    ui->CHKB_Size_S->setChecked(false);
    ui->CHKB_Size_M->setChecked(false);
    ui->CHKB_Size_L->setChecked(false);
    ui->CHKB_Size_XL->setChecked(false);
    ui->CHKB_Size_XXL->setChecked(false);

    // Сбрасываем комбобоксы (если у тебя есть пункт "Все" — поставь его)
    ui->CMBB_TypeOfClothes->setCurrentIndex(0);        // Обычно 0 — это "Все типы"
    ui->CMBB_StructureOfClothes->setCurrentIndex(0);   // Обычно 0 — это "Все составы"

    // 3. Перезагружаем список товаров (без фильтров)
    updateProductList();
}



void ProductFrame::isAdminDude()
{
    if(currentUserRole == "Админ"){
        ui->BTN_AddNewClothe->setVisible(true);
    }
    else{
        ui->BTN_AddNewClothe->setVisible(false);
    }
}

void ProductFrame::showStructure()
{
    db = QSqlDatabase :: database(dbRand);
    if(getDBConnection(db)==true){
        QSqlQuery query(db);
        query.exec("select SructureName from structure;");
        while(query.next()){
            ui->CMBB_StructureOfClothes->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}

void ProductFrame::showType()
{
    db = QSqlDatabase :: database (dbRand);
    if(getDBConnection(db)){
        QSqlQuery query(db);
        query.exec("select TypeName from type;");
        while(query.next()){
            ui->CMBB_TypeOfClothes->addItem(query.value(0).toString());
        }
    }
    else
    {
        ShowMessageBox("Ошибка!","Ошибка подключения к БД!",QMessageBox :: Ok,QMessageBox :: Critical);
    }
}






//функция перехода на окно карточки товара (я в этом окне сделаю tab widget, если пользователь не админ, то будет отображаться общая ифнормация о товаре, если админ, то будет отркываться окно редактирвоания, которое я сделаю сам)
void ProductFrame::openProductCard()
{
    AddEditProductFrame *addedit_w = new AddEditProductFrame();
    connect(addedit_w, &AddEditProductFrame::addInfo, this, &ProductFrame::updateProductList);
    addedit_w->toggleTabIndex(0);
    this->hide();
    addedit_w->show();

    while(addedit_w->isVisible()){
        QApplication::processEvents();
    }

    disconnect(addedit_w, &AddEditProductFrame::addInfo, this, &ProductFrame::updateProductList);
    delete addedit_w;
    this->show();

}


void ProductFrame::toggleVisible(bool value)
{
    this->setVisible(value);
}


//октрыть окно добавления товара
void ProductFrame::on_BTN_AddNewClothe_clicked()
{
    AddEditProductFrame *addedit_w = new AddEditProductFrame();
    connect(addedit_w, &AddEditProductFrame::addInfo, this, &ProductFrame::updateProductList);
    addedit_w->toggleTabIndex(1);
    this->hide();

    addedit_w->show();
    while(addedit_w->isVisible()){
        QApplication::processEvents();
    }
    disconnect(addedit_w, &AddEditProductFrame::addInfo, this, &ProductFrame::updateProductList);
    delete addedit_w;
    this->show();

}



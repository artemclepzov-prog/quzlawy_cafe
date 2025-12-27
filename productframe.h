#ifndef PRODUCTFRAME_H
#define PRODUCTFRAME_H

#include <QMainWindow>
#include <QSqlDatabase>



namespace Ui {
class ProductFrame;
}

class ProductFrame : public QMainWindow
{
    Q_OBJECT

public:
    explicit ProductFrame(QWidget *parent = nullptr);
    ~ProductFrame();
    void updateProductList();
    void loadUserData(QString role);
    void isAdminDude();
    void checkAdmin();
    void showStructure();
    void showType();



public slots:

    void openProductCard();

    void on_BTN_Girls_clicked();
    void on_BTN_Men_clicked();
    void on_BTN_Women_clicked();
    void on_BTN_Boys_clicked();
    void on_BTN_AllSex_clicked();
    void onSizeCheckBoxChanged();
    void on_CMBB_TypeOfClothes_currentIndexChanged(int);
    void on_CMBB_StructureOfClothes_currentIndexChanged(int);
    void on_BTN_ResetFilter_clicked();

private:
    Ui::ProductFrame *ui;
    QString dbRand;
    QSqlDatabase db;
    bool isAdmin;
    QString currentSexFilter;        // "Мужское", "Женское", "Мальчик", "Девочка" или пусто
    QSet<QString> selectedSizes;     // Множество выбранных размеров
    QString currentTypeFilter;       // Тип одежды (Футболка, Джинсы и т.д.)
    QString currentStructureFilter;  // Состав (Хлопок, Полиэстер и т.д.)
    QString currentId="";
    void applyFiltersToQuery(QString &command, QList<QVariant> &params, QList<QString> &paramNames);
private slots:
    void toggleVisible(bool value);
    void on_BTN_AddNewClothe_clicked();
};

#endif // PRODUCTFRAME_H

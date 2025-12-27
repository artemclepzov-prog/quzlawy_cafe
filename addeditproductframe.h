#ifndef ADDEDITPRODUCTFRAME_H
#define ADDEDITPRODUCTFRAME_H

#include <QMainWindow>
#include <global.h>
namespace Ui {
class AddEditProductFrame;
}

class AddEditProductFrame : public QMainWindow
{
    Q_OBJECT

public:
    explicit AddEditProductFrame(QWidget *parent = nullptr);
    ~AddEditProductFrame();
    void showMeasure();
    void showSize();
    void showCategory();
    void showGender();
    void showStructure();
    void loadData(QString id);
    void prepareNotAdmin();
    void replaceImage(QString oldImage);
    void setCrtRole(QString role);
    void updateBTNedit();
    void checkAdmin();
    void loadProductData(QString id);
public slots:
    void applyChanges();
    void addImage();
    void deleteProduct();
    void  toggleTabIndex(int index);
    void useURL();
    void searchType();
signals:
    void addInfo();



private slots:
    void on_BTN_EditClothe_clicked();


private:
    Ui::AddEditProductFrame *ui;
    QSqlDatabase db ;
    QString currentId = "";
    QString img ="";
    QString dbRand;
    QString currentPhotoLink;

    // bool imgCH = false;
};

#endif // ADDEDITPRODUCTFRAME_H

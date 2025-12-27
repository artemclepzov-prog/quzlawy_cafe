#ifndef PRODUCTPREVIEW_H
#define PRODUCTPREVIEW_H

#include <QWidget>
#include <QSqlDatabase>
#include <ctime>
#include <cstdlib>

namespace Ui {
class ProductPreview;
}

class ProductPreview : public QWidget
{
    Q_OBJECT

public:
    explicit ProductPreview(QWidget *parent = nullptr);
    ~ProductPreview();
    void loadProductData(QString id);
    void loadTRUERole();
public slots:
    void openUpdateForm();
private:

    Ui::ProductPreview *ui;
    QString dbRand;
    QSqlDatabase dbPrev;
    QString ID = "";
    bool notAdmin= false;
signals:
    void updateInfo();
    void showed(bool value);


};

#endif // PRODUCTPREVIEW_H

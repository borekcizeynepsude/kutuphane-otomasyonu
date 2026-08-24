// OGRENCI NO: 23100011054
// OGRENCI AD - SOYAD: ZEYNEP SUDE BOREKCI


#ifndef ODUNCTESLIM_H
#define ODUNCTESLIM_H

#include <QWidget>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlQueryModel>

namespace Ui {
class oduncTeslim;
}

class oduncTeslim : public QWidget
{
    Q_OBJECT

public:
    explicit oduncTeslim(QWidget *parent = nullptr);
    ~oduncTeslim();

private slots:
    void on_odncKitList_tv_clicked(const QModelIndex &index);

    void on_odncVer_pb_clicked();

private:
    Ui::oduncTeslim *ui;

    void setupModel();

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    QSqlQueryModel *model1, *model2;
};

#endif // ODUNCTESLIM_H

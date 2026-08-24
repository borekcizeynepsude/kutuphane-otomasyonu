// 23100011054-ZEYNEP SUDE BÖREKCI


#ifndef KITISLEM_H
#define KITISLEM_H

#include <QWidget>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlQueryModel>

namespace Ui {
class kitIslem;
}

class kitIslem : public QWidget
{
    Q_OBJECT

public:
    explicit kitIslem(QWidget *parent = nullptr);
    ~kitIslem();

private slots:
    void on_tumKit_tv_clicked(const QModelIndex &index);

    void on_yeniKayit_pb_clicked();

    void on_guncelle_pb_clicked();

    void on_sil_pb_clicked();

private:
    Ui::kitIslem *ui;

    QSqlTableModel *model;

    QSqlQueryModel *model1, *model2;

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    void setupModel();
    void formTemizle();
    void kitapDetayYukle(int satir);
};

#endif // KITISLEM_H

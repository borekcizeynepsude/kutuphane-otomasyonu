// OGRENCI NO: 23100011054
// OGRENCI AD - SOYAD: ZEYNEP SUDE BOREKCI


#ifndef UYEISLEM_H
#define UYEISLEM_H

#include <QWidget>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>

namespace Ui {
class uyeIslem;
}

class uyeIslem : public QWidget
{
    Q_OBJECT

public:
    explicit uyeIslem(QWidget *parent = nullptr);
    ~uyeIslem();

private slots:
    void on_tableView_clicked(const QModelIndex &index);

    void on_yeniKayit_pb_clicked();

    void on_guncelle_pb_clicked();

    void on_sil_pb_clicked();

private:
    Ui::uyeIslem *ui;

    QSqlTableModel *model;

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    void setupModel();
};

#endif // UYEISLEM_H

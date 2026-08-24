

// ZEYNEP SUDE BOREKCI-23100011054

#include "oduncalma.h"
#include "ui_oduncalma.h"

oduncAlma::oduncAlma(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::oduncAlma)
{
    ui->setupUi(this);
    setupModel();
}

oduncAlma::~oduncAlma()
{
    delete ui;
}

void oduncAlma::setupModel()
{
    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    if(!db.isOpen())
    {
        QMessageBox::critical(this,
                              "Hata",
                              "Veritabani baglantisi yok.");
        return;
    }

    model = new QSqlTableModel(this, db);
    model->setTable("uye");
    model->select();
    ui->tumUyeler_tv->setModel(model);

    model1 = new QSqlTableModel(this, db);
    model1->setTable("kitap");
    model1->select();
    ui->tumKit_tv->setModel(model1);

    model2 = new QSqlTableModel(this, db);
    model2->setTable("odunc_alinan");
    model2->select();
    ui->odncKitList_tv->setModel(model2);
}

void oduncAlma::on_tumUyeler_tv_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;

    ui->uyeNo_le->setText(
        model->index(index.row(), 0).data().toString()
        );
}

void oduncAlma::on_tumKit_tv_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;

    ui->kitapNo_le->setText(
        model1->index(index.row(), 0).data().toString()
        );
}

void oduncAlma::on_odncAl_pb_clicked()
{
    QString uye = ui->uyeNo_le->text();
    QString kitap = ui->kitapNo_le->text();
    //QString tarih = ui->odncTarih_de->date().toString("dd-MM-yyyy");
    QString tarih = ui->odncTarih_de->dateTime().toString("dd.MM.yyyy");

    if(uye.isEmpty() || kitap.isEmpty())
    {
        QMessageBox::warning(this,
                             "Uyari",
                             "Uye ve kitap seciniz.");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    if(!db.isOpen())
    {
        QMessageBox::critical(this,
                              "Hata",
                              "Veritabani kapali.");
        return;
    }

    QSqlQuery q(db);

    // Aynı kayıt var mı kontrol
    q.prepare("SELECT COUNT(*) FROM odunc_alinan "
              "WHERE uye_no=:u AND kitap_no=:k");
    q.bindValue(":u", uye);
    q.bindValue(":k", kitap);

    if(!q.exec() || !q.next())
        return;

    if(q.value(0).toInt() > 0)
    {
        QMessageBox::information(this,
                             "Hata!",
                             "Bu bu kitabın bir tanesini şu an ödünç almış tekrar ödünç verilemez!");
        return;
    }

    // stok kontrol
    q.prepare("SELECT kitap_sayisi FROM kitap WHERE kitap_no=:k");
    q.bindValue(":k", kitap);

    if(!q.exec() || !q.next())
    {
        QMessageBox::critical(this,
                              "Hata",
                              "Kitap bulunamadi.");
        return;
    }

    int stok = q.value(0).toInt();

    // aktif ödünç sayısı
    q.prepare("SELECT COUNT(*) FROM odunc_alinan WHERE kitap_no=:k");
    q.bindValue(":k", kitap);

    if(!q.exec() || !q.next())
        return;

    int aktif = q.value(0).toInt();

    if(aktif >= stok)
    {
        QMessageBox::warning(this,
                             "Stok Yok",
                             "Kitap odunc verilemez.");
        return;
    }

    // insert
    q.prepare("INSERT INTO odunc_alinan (uye_no, kitap_no, odunc_alma_tarihi) "
              "VALUES (:u, :k, :t)");
    q.bindValue(":u", uye);
    q.bindValue(":k", kitap);
    q.bindValue(":t", tarih);

    if(!q.exec())
    {
        QMessageBox::critical(this,
                              "SQL Hata",
                              q.lastError().text());
        return;
    }

    model2->select();

    QMessageBox::information(this,
                             "Basarili",
                             "Odunc verildi.");

    ui->uyeNo_le->clear();
    ui->kitapNo_le->clear();
}

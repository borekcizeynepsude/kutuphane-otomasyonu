

// ZEYNEP SUDE BOREKCI-23100011054

#include "kitislem.h"
#include "ui_kitislem.h"

kitIslem::kitIslem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::kitIslem)
{
    ui->setupUi(this);
    setupModel();
}

kitIslem::~kitIslem()
{
    delete ui;
}


void kitIslem::setupModel()
{
    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    if(!db.isOpen())
    {
        QMessageBox::critical(this, "Hata", "Veritabani baglantisi yok.");
        return;
    }

    model = new QSqlTableModel(this, db);
    model->setTable("kitap");

    if(!model->select())
    {
        QMessageBox::warning(this, "Uyari", "Kitaplar yuklenemedi.");
        return;
    }

    ui->tumKit_tv->setModel(model);
}


void kitIslem::formTemizle()
{
    ui->kitNo_le->clear();
    ui->kitAd_le->clear();
    ui->stok_le->clear();
}


void kitIslem::kitapDetayYukle(int satir)
{
    ui->kitNo_le->setText(model->index(satir,0).data().toString());
    ui->kitAd_le->setText(model->index(satir,1).data().toString());
    ui->stok_le->setText(model->index(satir,2).data().toString());

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    model1 = new QSqlQueryModel(this);
    model1->setQuery(
        QString("SELECT * FROM odunc_alinan WHERE kitap_no=%1")
            .arg(ui->kitNo_le->text()), db);

    model2 = new QSqlQueryModel(this);
    model2->setQuery(
        QString("SELECT * FROM odunc_teslim_edilen WHERE kitap_no=%1")
            .arg(ui->kitNo_le->text()), db);

    ui->kitOduncDur_tv->setModel(model1);
    ui->kitOncdnOduncDur_tv->setModel(model2);
}


void kitIslem::on_tumKit_tv_clicked(const QModelIndex &index)
{
    if(!index.isValid())
        return;

    kitapDetayYukle(index.row());
}


void kitIslem::on_yeniKayit_pb_clicked()
{
    QString ad = ui->kitAd_le->text().trimmed();
    QString stok = ui->stok_le->text().trimmed();

    if(ad.isEmpty() || stok.isEmpty())
    {
        QMessageBox::critical(this, "Hata!", "Gerekli alanları doldurunuz!.");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");
    QSqlQuery q(db);

    q.prepare("INSERT INTO kitap(kitap_ad, kitap_sayisi) VALUES(:ad, :stok)");
    q.bindValue(":ad", ad);
    q.bindValue(":stok", stok);

    if(!q.exec())
    {
        QMessageBox::critical(this, "Hata", q.lastError().text());
        return;
    }

    model->select();
    formTemizle();

    QMessageBox::information(this, "OK", "Kitap eklendi.");
}


void kitIslem::on_guncelle_pb_clicked()
{
    QModelIndex secim = ui->tumKit_tv->currentIndex();


    if(!secim.isValid())
    {
        QMessageBox::warning(this, "Uyarı", "Güncellemek için listeden bir kitap seçiniz.");
        return;
    }


    if(ui->kitAd_le->text().trimmed().isEmpty() || ui->stok_le->text().trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Uyarı", "Kitap adı ve stok bilgisi boş bırakılamaz!");
        return;
    }


    bool ok =
        model->setData(model->index(secim.row(),1), ui->kitAd_le->text()) &&
        model->setData(model->index(secim.row(),2), ui->stok_le->text());

    if(ok && model->submitAll())
    {
        model->select();
        formTemizle();
        QMessageBox::information(this, "Başarılı", "Kitap bilgileri güncellendi.");
    }
    else
    {
        QMessageBox::warning(this, "Hata", model->lastError().text());
    }
}


void kitIslem::on_sil_pb_clicked()
{
    QModelIndex secim = ui->tumKit_tv->currentIndex();

    if(!secim.isValid())
    {
        QMessageBox::warning(this, "Uyari", "Secim yapiniz.");
        return;
    }

    QString kitapNo = model->index(secim.row(),0).data().toString();

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    QSqlQuery kontrol(db);
    kontrol.prepare("SELECT COUNT(*) FROM odunc_alinan WHERE kitap_no=:no");
    kontrol.bindValue(":no", kitapNo);

    if(!kontrol.exec())
        return;

    kontrol.next();

    if(kontrol.value(0).toInt() > 0)
    {
        QMessageBox::critical(this, "Hata", "Bu kitap silinemez!Bu kitap bir üyeye ödünç verilmiştir.");
        return;
    }

    if(QMessageBox::question(this, "Sil", "Silinsin mi?")
        == QMessageBox::No)
        return;

    model->removeRow(secim.row());

    if(model->submitAll())
    {
        model->select();
        formTemizle();

        QMessageBox::information(this, "OK", "Silindi.");
    }
}

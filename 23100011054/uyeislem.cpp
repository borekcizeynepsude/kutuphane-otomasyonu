// ZEYNEP SUDE BOREKCI-23100011054


#include "uyeislem.h"
#include "ui_uyeislem.h"

uyeIslem::uyeIslem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::uyeIslem)
{
    ui->setupUi(this);

    setupModel();
}

uyeIslem::~uyeIslem()
{
    delete ui;
}

void uyeIslem::setupModel()
{
    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    if(!db.isOpen()){
        QMessageBox::critical(this, "Hata", "Baglanti saglanamadi");
        return;
    }

    model = new QSqlTableModel(this, db);
    model->setTable("uye");

    if(!model->select()){
        QMessageBox::warning(this, "Uyari", "Veri cekilemedi");
        return;
    }

    ui->tableView->setModel(model);
}
void uyeIslem::on_tableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;

    int row = index.row();
    QAbstractItemModel *m = ui->tableView->model();

    ui->uyeNo_le->setText(m->index(row,0).data().toString());
    ui->uyeAd_le->setText(m->index(row,1).data().toString());
    ui->uyeSoyad_le->setText(m->index(row,2).data().toString());
}
void uyeIslem::on_yeniKayit_pb_clicked()
{
    // 1. ÖNCE veriyi kutucuklardan çek (Temizlemeden önce!)
    QString ad = ui->uyeAd_le->text().trimmed();
    QString soyad = ui->uyeSoyad_le->text().trimmed();

    // 2. SONRA kontrol et
    if(ad.isEmpty() || soyad.isEmpty()){
        QMessageBox::critical(this, "Hata!", "Gerekli alanları doldurunuz!");
        return; // Burada durur, kod aşağı inmez
    }

    // 3. Veritabanı işlemleri
    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");
    QSqlQuery q(db);
    q.prepare("INSERT INTO uye(uye_ad, uye_soyad) VALUES(?, ?)");
    q.addBindValue(ad);
    q.addBindValue(soyad);

    if(!q.exec()){
        QMessageBox::critical(this, "Hata", q.lastError().text());
        return;
    }

    // 4. İşlem bittikten sonra tabloyu güncelle ve formu temizle
    model->select();

    ui->uyeNo_le->clear();
    ui->uyeAd_le->clear();
    ui->uyeSoyad_le->clear();

    QMessageBox::information(this, "Başarılı", "Yeni üye eklendi.");
}

void uyeIslem::on_guncelle_pb_clicked()
{
    QModelIndex idx = ui->tableView->currentIndex();

    if(!idx.isValid())
    {
        QMessageBox::critical(this,
                             "Hata!",
                             "Guncelleme yapmak icin listeden bir uye seciniz.");
        return;
    }

    QString ad = ui->uyeAd_le->text();
    QString soyad = ui->uyeSoyad_le->text();
    QString no = ui->uyeNo_le->text();

    if(ad.isEmpty() || soyad.isEmpty())
    {
        QMessageBox::critical(this,
                             "Hata!",
                             "Ad ve soyad bos olamaz.");
        return;
    }

    QSqlQuery q(QSqlDatabase::database("kutuphane_baglanti"));
    q.prepare("UPDATE uye SET uye_ad=?, uye_soyad=? WHERE uye_no=?");
    q.addBindValue(ad);
    q.addBindValue(soyad);
    q.addBindValue(no);

    if(!q.exec())
    {
        QMessageBox::critical(this,
                              "Hata",
                              q.lastError().text());
        return;
    }

    model->select();

    QMessageBox::information(this,
                             "Basarili",
                             "Uye bilgileri guncellendi.");
}

void uyeIslem::on_sil_pb_clicked()
{
    QModelIndex idx = ui->tableView->currentIndex();

    if(!idx.isValid())
    {
        QMessageBox::critical(this,
                             "Hata",
                             "Silme islemi icin listeden bir uye seciniz.");
        return;
    }

    QString no = ui->uyeNo_le->text();

    QMessageBox::StandardButton cevap =
        QMessageBox::question(this,
                              "Onay",
                              "Secilen uyeyi silmek istiyor musunuz?",
                              QMessageBox::Yes | QMessageBox::No);

    if(cevap == QMessageBox::No)
        return;

    QSqlQuery kontrol(QSqlDatabase::database("kutuphane_baglanti"));
    kontrol.prepare("SELECT COUNT(*) FROM odunc_alinan WHERE uye_no=?");
    kontrol.addBindValue(no);

    if(!kontrol.exec() || !kontrol.next())
        return;

    if(kontrol.value(0).toInt() > 0)
    {
        QMessageBox::critical(this,
                             "Hata",
                             "Bu üye silinemez.Üyenin teslim etmediği kitaplar var.");
        return;
    }

    QSqlQuery sil(QSqlDatabase::database("kutuphane_baglanti"));
    sil.prepare("DELETE FROM uye WHERE uye_no=?");
    sil.addBindValue(no);

    if(!sil.exec())
    {
        QMessageBox::critical(this,
                              "Hata",
                              sil.lastError().text());
        return;
    }

    model->select();

    QMessageBox::information(this,
                             "Basarili",
                             "Uye silindi.");
}


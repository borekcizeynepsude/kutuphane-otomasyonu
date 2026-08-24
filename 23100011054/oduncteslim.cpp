//ZEYNEP SUDE BOREKCI-23100011054



#include "oduncteslim.h"
#include "ui_oduncteslim.h"

oduncTeslim::oduncTeslim(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::oduncTeslim)
{
    ui->setupUi(this);
    setupModel();
}

oduncTeslim::~oduncTeslim()
{
    delete ui;
}

void oduncTeslim::setupModel()
{
    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    if(!db.isOpen())
    {
        QMessageBox::critical(this,
                              "Hata",
                              "Veritabani baglantisi yok.");
        return;
    }

    model1 = new QSqlQueryModel(this);
    model1->setQuery("SELECT * FROM odunc_alinan", db);
    ui->odncKitList_tv->setModel(model1);

    model2 = new QSqlQueryModel(this);
    model2->setQuery("SELECT * FROM odunc_teslim_edilen", db);
    ui->teslimKitList_tv->setModel(model2);
}

void oduncTeslim::on_odncKitList_tv_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;

    ui->uyeNo_le->setText(model1->index(index.row(),0).data().toString());
    ui->kitapNo_le->setText(model1->index(index.row(),1).data().toString());
}


void oduncTeslim::on_odncVer_pb_clicked()
{
    QModelIndex secim = ui->odncKitList_tv->currentIndex();

    if(!secim.isValid()) {
        QMessageBox::warning(this, "Uyari", "Bir kayit seciniz.");
        return;
    }

    QString uye = model1->index(secim.row(),0).data().toString();
    QString kitap = model1->index(secim.row(),1).data().toString();
    QString alma = model1->index(secim.row(),2).data().toString();




    QDate almaTarihi = QDate::fromString(alma, "dd.MM.yyyy");



    QDate teslimTarihi = ui->odncTarih_de->date();


    int gun = almaTarihi.daysTo(teslimTarihi);
    int borc = (gun > 15) ? (gun - 15) * 4 : 0;


    QString verme = teslimTarihi.toString("yyyy-MM-dd");

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");
    QSqlQuery q(db);

    q.prepare("INSERT INTO odunc_teslim_edilen (uye_no, kitap_no, alma_tarihi, verme_tarihi, borc) VALUES(:u,:k,:a,:v,:b)");
    q.bindValue(":u", uye);
    q.bindValue(":k", kitap);
    q.bindValue(":a", alma);
    q.bindValue(":v", verme);
    q.bindValue(":b", borc);

    if(q.exec()) {

        q.prepare("DELETE FROM odunc_alinan WHERE uye_no=:u AND kitap_no=:k AND odunc_alma_tarihi=:a");
        q.bindValue(":u", uye);
        q.bindValue(":k", kitap);
        q.bindValue(":a", alma);
        q.exec();

        model1->setQuery("SELECT * FROM odunc_alinan", db);
        model2->setQuery("SELECT * FROM odunc_teslim_edilen", db);

        QMessageBox::information(this, "Başarılı", QString("Teslim tamamlandı. Borç: %1 TL").arg(borc));
    }
}

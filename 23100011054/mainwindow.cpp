// ZEYNEP SUDE BOREKCI-23100011054

#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    ui->label->setStyleSheet("color: red; font-size: 20px; font-weight: bold;");


    QList<QToolButton*> butonlar = {ui->uyeislem_pb, ui->kitislem_pb, ui->oduncAl_pb, ui->oduncTeslim_pb};




    ui->uyeislem_pb->setIcon(QIcon(":/images/images/user.jpg"));
    ui->kitislem_pb->setIcon(QIcon(":/images/images/book.jpg"));
    ui->oduncAl_pb->setIcon(QIcon(":/images/images/odunc_1.jpg"));
    ui->oduncTeslim_pb->setIcon(QIcon(":/images/images/odunc_2.jpg"));
    connect(ui->uyeislem_pb, SIGNAL(clicked()), this, SLOT(on_uyeislem_pb_clicked()));
    connect(ui->kitislem_pb, SIGNAL(clicked()), this, SLOT(on_kitislem_pb_clicked()));
    connect(ui->oduncAl_pb, SIGNAL(clicked()), this, SLOT(on_oduncAl_pb_clicked()));
    connect(ui->oduncTeslim_pb, SIGNAL(clicked()), this, SLOT(on_oduncTeslim_pb_clicked()));
    veritabaniBaglantisiKur();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::veritabaniBaglantisiKur()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "kutuphane_baglanti");
    db.setDatabaseName("kutuphane.db");

    if (!db.open()) {
        QMessageBox::critical(this, "Hata",
                              "Veritabani baglantisi kurulamadi:\n" + db.lastError().text());
        return;
    }

    // Tabloları oluştur (yoksa)
    QSqlQuery query(db);

    query.exec("CREATE TABLE IF NOT EXISTS uye ("
               "uye_no INTEGER PRIMARY KEY AUTOINCREMENT,"
               "uye_ad TEXT,"
               "uye_soyad TEXT)");

    query.exec("CREATE TABLE IF NOT EXISTS kitap ("
               "kitap_no INTEGER PRIMARY KEY AUTOINCREMENT,"
               "kitap_ad TEXT,"
               "kitap_sayisi INTEGER)");

    query.exec("CREATE TABLE IF NOT EXISTS odunc_alinan ("
               "uye_no INTEGER,"
               "kitap_no INTEGER,"
               "odunc_alma_tarihi TEXT)");

    query.exec("CREATE TABLE IF NOT EXISTS odunc_teslim_edilen ("
               "uye_no INTEGER,"
               "kitap_no INTEGER,"
               "alma_tarihi TEXT,"
               "verme_tarihi TEXT,"
               "borc INTEGER)");

   statusBar()->showMessage("Veri tabanina baglanildi!");
}

void MainWindow::on_uyeislem_pb_clicked()
{
    uyeIslem *pencere = new uyeIslem();
    pencere->setWindowTitle("Üye İşlemleri");
    pencere->show();
}

void MainWindow::on_kitislem_pb_clicked()
{
    kitIslem *pencere = new kitIslem();
    pencere->setWindowTitle("Kitap İşlemleri");
    pencere->show();
}

void MainWindow::on_oduncAl_pb_clicked()
{
    oduncAlma *pencere = new oduncAlma();
    pencere->setWindowTitle("Ödünç Alma İşlemleri");
    pencere->show();
}

void MainWindow::on_oduncTeslim_pb_clicked()
{
    oduncTeslim *pencere = new oduncTeslim();
    pencere->setWindowTitle("Ödünç Teslim Etme İşlemleri");
    pencere->show();
}




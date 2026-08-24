// 23100011054-ZEYNEP SUDE BOREKCI

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>

#include "uyeislem.h"
#include "kitislem.h"
#include "oduncalma.h"
#include "oduncteslim.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_uyeislem_pb_clicked();
    void on_kitislem_pb_clicked();
    void on_oduncAl_pb_clicked();
    void on_oduncTeslim_pb_clicked();

    //void on_uyelslem_pb_clicked();

private:
    Ui::MainWindow *ui;
    void veritabaniBaglantisiKur();
};

#endif // MAINWINDOW_H

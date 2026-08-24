// 23100011054-ZEYNEP SUDE BÖREKCI


#ifndef ODUNCALMA_H
#define ODUNCALMA_H

#include <QWidget>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>

namespace Ui {
class oduncAlma;
}

class oduncAlma : public QWidget
{
    Q_OBJECT

public:
    explicit oduncAlma(QWidget *parent = nullptr);
    ~oduncAlma();

private slots:
    void on_tumUyeler_tv_clicked(const QModelIndex &index);

    void on_tumKit_tv_clicked(const QModelIndex &index);

    void on_odncAl_pb_clicked();

private:
    Ui::oduncAlma *ui;

    void setupModel();

    QSqlDatabase db = QSqlDatabase::database("kutuphane_baglanti");

    QSqlTableModel *model, *model1, *model2;
};

#endif // ODUNCALMA_H

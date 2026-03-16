#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QtWidgetsApplication1.h"
#include <qsqldatabase.h>
#include <qstandarditemmodel.h>

class QtWidgetsApplication1 : public QMainWindow
{
    Q_OBJECT

public:
    QtWidgetsApplication1(QWidget *parent = nullptr);
    ~QtWidgetsApplication1();

private:
    Ui::QtWidgetsApplication1Class ui;

    QSqlDatabase db;
    QStandardItemModel* model;
    void updateUserList();

private slots :
    void onbtnForm();
    void onConnectUserBtn();
};


#include "QtWidgetsApplication1.h"
#include <qsqlquery.h>
#include <qdebug.h>
#include <qsqlerror.h>
#include <qmessagebox.h>

QtWidgetsApplication1::QtWidgetsApplication1(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    db = QSqlDatabase::addDatabase("QMYSQL");

    db.setHostName("172.29.19.141");
    db.setUserName("Ticket");
    db.setPassword("passwordticket");
    db.setDatabaseName("UserSite");
    int lineCounter = 0;
    if (db.open()) {

        ui.DBstatus->setText("Connecte");
        
        QSqlQuery query("select id,Login,Password from Users");
      
        model = new QStandardItemModel(query.size(),3);
        model->setHeaderData(0, Qt::Horizontal, "Id");
        model->setHeaderData(1, Qt::Horizontal, "Login");
        model->setHeaderData(2, Qt::Horizontal, "Password");

        

        while (query.next()) {
            //QString username = query.value(3).toString();
            //qDebug() << "Username : " << username;

            int id = query.value("id").toInt();
            QString login = query.value("Login").toString();
            QString password = query.value("Password").toString();

            model->setItem(lineCounter, 0,new QStandardItem(QString::number(id)));
            model->setItem(lineCounter, 1, new QStandardItem(login));
            model->setItem(lineCounter, 2, new QStandardItem(password));

            lineCounter++;
        }

        ui.TableView->setModel(model);
    }
    else {
        ui.DBstatus->setText("Non Connecte");
    }

    QObject::connect(ui.btnForm, SIGNAL(clicked()), this, SLOT(onbtnForm()));

    QObject::connect(ui.btnForm_2, SIGNAL(clicked()), this, SLOT(onConnectUserBtn()));

}

void QtWidgetsApplication1::onbtnForm() {
    qDebug()<< "btn click";
    QString username = ui.loginForm->text();
    QString password = ui.passwordForm->text();

    QSqlQuery query;
    query.prepare("INSERT INTO Users(Login,Password) VALUES(:user,SHA2(:password,512))");
    query.bindValue(":user", username);
    query.bindValue(":password", password);

    if (!query.exec()) {
        qDebug() << "Erreur SQL : " << query.lastError().text();
    }
    else {
        qDebug() << "Insertion réussi";
        updateUserList();
    }   

}

void QtWidgetsApplication1::updateUserList() {
    QSqlQuery query("select id,Login,Password from Users");

    //Si le model existe déjà
    if (model != nullptr) {
        model->deleteLater();
        model = nullptr;
    }

    model = new QStandardItemModel(query.size(), 3);
    model->setHeaderData(0, Qt::Horizontal, "Id");
    model->setHeaderData(1, Qt::Horizontal, "Login");
    model->setHeaderData(2, Qt::Horizontal, "Password");

    int lineCounter = 0;

    while (query.next()) {
        //QString username = query.value(3).toString();
        //qDebug() << "Username : " << username;

        int id = query.value("id").toInt();
        QString login = query.value("Login").toString();
        QString password = query.value("Password").toString();

        model->setItem(lineCounter, 0, new QStandardItem(QString::number(id)));
        model->setItem(lineCounter, 1, new QStandardItem(login));
        model->setItem(lineCounter, 2, new QStandardItem(password));

        lineCounter++;
    }

    ui.TableView->setModel(model);

}

void QtWidgetsApplication1::onConnectUserBtn() {

    QString username = ui.loginForm_2->text();
    QString password = ui.passwordForm_2->text();

    QSqlQuery query;

    query.prepare("select id, Login, Password FROM Users WHERE Login=:user AND Password = SHA2(:password,512)");
    query.bindValue(":user", username);
    query.bindValue(":password", password);

    query.exec();

    bool connected = query.next();
    if (connected) {
        QMessageBox msgBox;
        msgBox.setText("Connexion réussi");
        msgBox.exec();
    }
    else {
        QMessageBox msgBox;
        msgBox.setText("Connexion erreur");
        msgBox.exec();
    }
}

QtWidgetsApplication1::~QtWidgetsApplication1()
{}


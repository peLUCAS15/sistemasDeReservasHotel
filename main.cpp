#include "mainwindow.h"
#include "telalogin.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    TelaLogin login;
    if (login.exec() != QDialog::Accepted){
        return 0;
    }

    MainWindow w(login.getAtendenteLogado());
    w.show();
    return QApplication::exec();
}

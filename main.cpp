#include "mainwindow.h"
#include "telalogin.h"
#include "Estilo.h"
#include "ControladorReservas.h"

#include <QApplication>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Os arquivos reservas.csv e clientes.csv ficam sempre ao lado do executável

    QDir::setCurrent(QCoreApplication::applicationDirPath());

    Estilo::aplicar(a);

    int resultado = 0;

    {
        TelaLogin login;

        if (login.exec() == QDialog::Accepted){

            MainWindow w(login.getAtendenteLogado());
            w.show();
            resultado = QApplication::exec();
        }
    }

    // Todas as telas já foram destruídas, então pode liberar o Singleton

    ControladorReservas::destruirInstancia();

    return resultado;
}

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Atendente.h"
#include "ControladorReservas.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(Atendente atendente = Atendente("atendente1", "senha1"), QWidget *parent = nullptr);
    ~MainWindow() override;

    void setAtendente(Atendente atendente);

private slots:
    void on_pushButtonConsultar_clicked();
    void on_pushButtonReservar_clicked();
    void on_pushButtonPagar_clicked();
    void on_pushButtonListar_clicked();
    void on_pushButtonTrocarAtendente_clicked();
    void on_pushButtonSair_clicked();

private:
    Ui::MainWindow *ui;
    Atendente atendenteAtual;
    ControladorReservas *controlador;
};
#endif // MAINWINDOW_H

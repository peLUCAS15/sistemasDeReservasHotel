#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Atendente.h"
#include "ControladorReservas.h"
#include "ObservadorReservas.h"
#include "FabricaTelas.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// A tela principal é um Observer: o resumo do cabeçalho se atualiza sozinho quando as reservas mudam

class MainWindow : public QMainWindow, public ObservadorReservas
{
    Q_OBJECT

public:
    explicit MainWindow(Atendente atendente, QWidget *parent = nullptr);
    ~MainWindow() override;

    void reservasAlteradas() override;

protected:
    void closeEvent(QCloseEvent *evento) override;

private slots:
    void on_pushButtonConsultar_clicked();
    void on_pushButtonReservar_clicked();
    void on_pushButtonListar_clicked();
    void on_pushButtonSair_clicked();

private:
    Ui::MainWindow *ui;
    Atendente atendenteAtual;
    ControladorReservas *controlador;

    void abrirTela(const FabricaTela &fabrica);
    void atualizarResumo();
};
#endif // MAINWINDOW_H

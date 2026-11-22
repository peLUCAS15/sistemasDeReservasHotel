#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include "telalogin.h"
#include "telaconsulta.h"
#include "telareserva.h"
#include "telapagamento.h"
#include "telalistagem.h"

MainWindow::MainWindow(Atendente atendente, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , atendenteAtual(atendente)
{
    ui->setupUi(this);
    controlador = ControladorReservas::getInstancia();
    setAtendente(atendenteAtual);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setAtendente(Atendente atendente)
{
    atendenteAtual = atendente;
    ui->labelAtendente->setText("Atendente logado: " + QString::fromStdString(atendenteAtual.getLogin()));
}

void MainWindow::on_pushButtonConsultar_clicked()
{
    TelaConsulta tela(this);
    tela.exec();
}

void MainWindow::on_pushButtonReservar_clicked()
{
    TelaReserva tela(atendenteAtual, this);
    tela.exec();
}

void MainWindow::on_pushButtonPagar_clicked()
{
    TelaPagamento tela(this);
    tela.exec();
}

void MainWindow::on_pushButtonListar_clicked()
{
    TelaListagem tela(this);
    tela.exec();
}

void MainWindow::on_pushButtonTrocarAtendente_clicked()
{
    TelaLogin tela(this);
    if (tela.exec() == QDialog::Accepted){
        setAtendente(tela.getAtendenteLogado());
    }
}

void MainWindow::on_pushButtonSair_clicked()
{
    controlador->gerarArquivo("reservas.txt");
    QMessageBox::information(this, "Arquivo Gerado",
        "O arquivo 'reservas.txt' foi gerado com todas as reservas ordenadas por data de check-in.\n\nAte mais!");
    close();
}

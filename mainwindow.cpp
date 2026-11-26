#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QCloseEvent>
#include <QDir>
#include <QStatusBar>

MainWindow::MainWindow(Atendente atendente, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , atendenteAtual(atendente)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();
    controlador->adicionarObservador(this);

    ui->labelAtendente->setText("Atendente: " + QString::fromStdString(atendenteAtual.getNome()) +
                                " (" + QString::fromStdString(atendenteAtual.getLogin()) + ")");

    statusBar()->showMessage("Arquivo de reservas: " + QDir::current().absoluteFilePath(QString::fromStdString(controlador->getArquivoReservas())));

    atualizarResumo();
}

MainWindow::~MainWindow()
{
    controlador->removerObservador(this);
    delete ui;
}

// Observer: o controlador avisa quando alguma reserva muda

void MainWindow::reservasAlteradas()
{
    atualizarResumo();
}

void MainWindow::atualizarResumo()
{
    int total = (int)controlador->getReservas().size();

    if (total == 0){
        ui->labelResumoReservas->setText("Nenhuma reserva registrada");
        return;
    }

    ui->labelResumoReservas->setText(QString::number(total) + (total == 1 ? " reserva" : " reservas") +
        "  -  " + QString::number(controlador->contarConfirmadas()) + " confirmada(s)" +
        "  -  " + QString::number(controlador->contarPendentes()) + " pendente(s)" +
        "  -  " + QString::number(controlador->contarCanceladas()) + " cancelada(s)");
}

// Quem cria a janela é a fábrica (Factory Method). Aqui só abre e depois libera

void MainWindow::abrirTela(const FabricaTela &fabrica)
{
    QDialog *tela = fabrica.criarTela(atendenteAtual, this);
    tela->exec();
    delete tela;
}

void MainWindow::on_pushButtonConsultar_clicked()
{
    FabricaTelaConsulta fabrica;
    abrirTela(fabrica);
}

void MainWindow::on_pushButtonReservar_clicked()
{
    FabricaTelaReserva fabrica;
    abrirTela(fabrica);
}

void MainWindow::on_pushButtonListar_clicked()
{
    FabricaTelaListagem fabrica;
    abrirTela(fabrica);
}

void MainWindow::on_pushButtonSair_clicked()
{
    QMessageBox::StandardButton resposta = QMessageBox::question(this, "Sair do sistema",
        "Deseja sair do sistema?\n\nTodas as reservas ficam gravadas no arquivo '" +
        QString::fromStdString(controlador->getArquivoReservas()) + "', ordenadas pela data de check-in.",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (resposta == QMessageBox::Yes){
        close();
    }
}

// Qualquer jeito de fechar a janela (botão Sair ou X) grava o arquivo

void MainWindow::closeEvent(QCloseEvent *evento)
{
    if (!controlador->gerarArquivo()){
        QMessageBox::critical(this, "Erro ao gravar",
            "Não foi possível gravar o arquivo '" + QString::fromStdString(controlador->getArquivoReservas()) + "'.");
    }

    evento->accept();
}

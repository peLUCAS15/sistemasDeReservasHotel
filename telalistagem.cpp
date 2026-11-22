#include "telalistagem.h"
#include "ui_telalistagem.h"
#include <QMessageBox>
#include <sstream>

TelaListagem::TelaListagem(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaListagem)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    std::ostringstream texto;
    texto << controlador->listarReservas() << "\n";

    std::vector<Reserva> reservas = controlador->getReservas();
    for (int i = 0; i < (int)reservas.size(); i++){
        texto << reservas[i].gerarResumo() << "\n\n";
    }

    ui->textEditReservas->setPlainText(QString::fromStdString(texto.str()));
}

TelaListagem::~TelaListagem()
{
    delete ui;
}

void TelaListagem::on_pushButtonGerarArquivo_clicked()
{
    if (controlador->gerarArquivo("reservas.txt")){
        QMessageBox::information(this, "Arquivo Gerado",
            "O arquivo 'reservas.txt' foi gerado com sucesso (ordenado por data de check-in)!");
    } else {
        QMessageBox::critical(this, "Erro", "Erro ao criar o arquivo 'reservas.txt'.");
    }
}

void TelaListagem::on_pushButtonVoltar_clicked()
{
    close();
}

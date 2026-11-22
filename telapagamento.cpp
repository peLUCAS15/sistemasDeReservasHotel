#include "telapagamento.h"
#include "ui_telapagamento.h"
#include <QMessageBox>

TelaPagamento::TelaPagamento(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaPagamento)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();
    atualizarLista();
}

TelaPagamento::~TelaPagamento()
{
    delete ui;
}

void TelaPagamento::atualizarLista()
{
    std::string lista = controlador->listarReservas();
    ui->textEditReservas->setPlainText(QString::fromStdString(lista));
}

void TelaPagamento::on_pushButtonPagar_clicked()
{
    bool ok = false;
    int id = ui->lineEditIdReserva->text().toInt(&ok);

    if (!ok || id < 1){
        QMessageBox::warning(this, "ID Invalido", "Por favor, digite o numero (#ID) valido da reserva!");
        return;
    }

    std::string resultado = controlador->confirmarPagamento(id);
    ui->textEditResultado->setPlainText(QString::fromStdString(resultado));
    atualizarLista();

    QMessageBox::information(this, "Pagamento de Entrada", QString::fromStdString(resultado));
}

void TelaPagamento::on_pushButtonVoltar_clicked()
{
    close();
}

#include "telapagamento.h"
#include "ui_telapagamento.h"
#include "Formatador.h"
#include <QMessageBox>

TelaPagamento::TelaPagamento(int idReserva, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaPagamento)
    , idReserva(idReserva)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    try{

        Reserva reserva = controlador->getReserva(idReserva);

        ui->textEditResumo->setPlainText(QString::fromStdString(reserva.gerarResumo()));
        ui->labelEntrada->setText("Entrada a pagar: " + QString::fromStdString(Formatador::moeda(reserva.getValorEntrada())));

        // Avisa antes de confirmar quais reservas pendentes vão ser canceladas

        std::vector<int> conflitantes = controlador->getPendentesConflitantes(idReserva);

        if (conflitantes.empty()){

            ui->labelAviso->hide();

        }else{

            QString ids = "";

            for (int i = 0; i < (int)conflitantes.size(); i++){

                if (i > 0){
                    ids += ", ";
                }

                ids += "#" + QString::number(conflitantes[i]);
            }

            ui->labelAviso->setText("Atenção: ao confirmar este pagamento, a(s) reserva(s) pendente(s) " + ids +
                                    " do mesmo quarto e período será(ão) cancelada(s).");
        }

    }catch (const std::exception &erro){

        ui->textEditResumo->setPlainText(QString::fromStdString(erro.what()));
        ui->labelAviso->hide();
        ui->pushButtonPagar->setEnabled(false);
    }
}

TelaPagamento::~TelaPagamento()
{
    delete ui;
}

void TelaPagamento::on_pushButtonPagar_clicked()
{
    try{

        ResultadoPagamento resultado = controlador->confirmarPagamento(idReserva);

        if (!controlador->getUltimaGravacaoOk()){
            QMessageBox::warning(this, "Arquivo não gravado", "O pagamento foi registrado, mas não foi possível gravar o arquivo '" + QString::fromStdString(controlador->getArquivoReservas()) + "'.");
        }

        QMessageBox::information(this, "Pagamento confirmado",
            "Entrada paga! A reserva #" + QString::number(idReserva) + " está CONFIRMADA.\n"
            "O quarto ficou indisponível para esse período.");

        // Aviso ao atendente sobre as reservas canceladas

        if (resultado.temAvisos()){

            QString avisos = "";
            std::vector<std::string> lista = resultado.getAvisos();

            for (int i = 0; i < (int)lista.size(); i++){
                avisos += QString::fromStdString(lista[i]) + "\n\n";
            }

            QMessageBox::warning(this, "Reservas canceladas", avisos.trimmed());
        }

        accept();

    }catch (const std::exception &erro){

        QMessageBox::warning(this, "Pagamento não registrado", QString::fromStdString(erro.what()));
        reject();
    }
}

void TelaPagamento::on_pushButtonVoltar_clicked()
{
    reject();
}

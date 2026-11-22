#include "telareserva.h"
#include "ui_telareserva.h"
#include <QMessageBox>
#include "Cliente.h"
#include "Data.h"
#include "Quarto.h"

TelaReserva::TelaReserva(Atendente atendente, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaReserva)
    , atendenteAtual(atendente)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    ui->labelAtendente->setText("Atendente responsavel: " + QString::fromStdString(atendenteAtual.getLogin()));

    // Carrega localidades
    std::vector<std::string> localidades = controlador->getLocalidades();
    for (int i = 0; i < (int)localidades.size(); i++){
        ui->comboBoxLocalidade->addItem(QString::fromStdString(localidades[i]));
    }

    // Carrega tipos de quarto
    std::vector<Quarto> quartos = controlador->getQuartos();
    for (int i = 0; i < (int)quartos.size(); i++){
        QString textoQuarto = QString::fromStdString(quartos[i].getTipo()) +
                              " (R$ " + QString::number(quartos[i].getValorDiaria(), 'f', 2) + ") - " +
                              QString::fromStdString(quartos[i].getDescricao());
        ui->comboBoxQuarto->addItem(textoQuarto);
    }

    // Instâncias estáticas das estratégias de desconto (Padrão Strategy) para permanecerem válidas em todas as reservas
    static SemDesconto semDesconto;
    static DescontoVIP descontoVIP;
    static DescontoBaixaTemporada descontoBaixaTemporada;
    static DescontoFeriado descontoFeriado;

    descontos.push_back(&semDesconto);
    descontos.push_back(&descontoVIP);
    descontos.push_back(&descontoBaixaTemporada);
    descontos.push_back(&descontoFeriado);

    for (int i = 0; i < (int)descontos.size(); i++){
        ui->comboBoxDesconto->addItem(QString::fromStdString(descontos[i]->getNome()));
    }
}

TelaReserva::~TelaReserva()
{
    delete ui;
}

void TelaReserva::on_pushButtonReservar_clicked()
{
    int dia = ui->lineEditDia->text().toInt();
    int mes = ui->lineEditMes->text().toInt();
    int ano = ui->lineEditAno->text().toInt();

    Data checkin(dia, mes, ano);

    if (!checkin.valida()){
        QMessageBox::warning(this, "Data Invalida", "Por favor, digite uma data de check-in valida (DD/MM/AAAA)!");
        return;
    }

    std::string nomeCliente = ui->lineEditNome->text().trimmed().toStdString();
    std::string cpfCliente = ui->lineEditCpf->text().trimmed().toStdString();

    if (nomeCliente.empty() || cpfCliente.empty()){
        QMessageBox::warning(this, "Campos Obrigatorios", "Por favor, preencha o Nome completo e o CPF do cliente!");
        return;
    }

    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();
    int diarias = ui->spinBoxDiarias->value();

    std::vector<Quarto> quartos = controlador->getQuartos();
    int indiceQuarto = ui->comboBoxQuarto->currentIndex();
    Quarto quartoEscolhido = quartos[indiceQuarto];

    int indiceDesconto = ui->comboBoxDesconto->currentIndex();
    DescontoStrategy* descontoEscolhido = descontos[indiceDesconto];

    // Verifica disponibilidade antes de reservar
    if (!controlador->verificarDisponibilidade(localidade, quartoEscolhido.getTipo(), checkin, diarias)){
        QMessageBox::warning(this, "Quarto Indisponivel",
            "Quarto " + QString::fromStdString(quartoEscolhido.getTipo()) +
            " indisponivel em " + QString::fromStdString(localidade) + " nesse periodo!");
        return;
    }

    // Avisa caso exista reserva pendente concorrente
    if (controlador->temReservaPendente(localidade, quartoEscolhido.getTipo(), checkin, diarias)){
        QMessageBox::information(this, "Aviso de Reserva Concorrente",
            "AVISO: Ja existe reserva pendente para esse quarto nesse periodo.\n"
            "Quem pagar a entrada (1/3) primeiro fica com ele!");
    }

    int id = controlador->realizarReserva(
        atendenteAtual,
        Cliente(nomeCliente, cpfCliente),
        localidade,
        quartoEscolhido,
        checkin,
        diarias,
        descontoEscolhido
    );

    if (id != -1){
        int pos = controlador->buscarReserva(id);
        if (pos != -1){
            std::vector<Reserva> todas = controlador->getReservas();
            ui->textEditResumo->setPlainText(QString::fromStdString(todas[pos].gerarResumo()));
        }

        // Pergunta se quer pagar a entrada agora, exatamente como no Main.c++
        QMessageBox::StandardButton resposta = QMessageBox::question(
            this,
            "Reserva Realizada - Pagamento da Entrada",
            "Reserva #" + QString::number(id) + " registrada com sucesso!\n\n"
            "Deseja pagar a entrada (1/3) agora para confirmar a reserva?",
            QMessageBox::Yes | QMessageBox::No
        );

        if (resposta == QMessageBox::Yes){
            std::string msgPagamento = controlador->confirmarPagamento(id);
            ui->textEditResumo->setPlainText(QString::fromStdString(msgPagamento));
            QMessageBox::information(this, "Pagamento Confirmado", QString::fromStdString(msgPagamento));
        }
    }
}

void TelaReserva::on_pushButtonVoltar_clicked()
{
    close();
}

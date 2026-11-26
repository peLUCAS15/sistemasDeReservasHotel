#include "telareserva.h"
#include "ui_telareserva.h"
#include "Cliente.h"
#include "Data.h"
#include "Quarto.h"
#include "Excecoes.h"
#include "Estilo.h"
#include "Formatador.h"
#include <QMessageBox>

TelaReserva::TelaReserva(Atendente atendente, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaReserva)
    , atendenteAtual(atendente)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    ui->labelAtendente->setText("Atendente responsável: " + QString::fromStdString(atendenteAtual.getNome()) +
                                " (" + QString::fromStdString(atendenteAtual.getLogin()) + ")");

    // Localidades

    std::vector<std::string> localidades = controlador->getLocalidades();
    for (int i = 0; i < (int)localidades.size(); i++){
        ui->comboBoxLocalidade->addItem(QString::fromStdString(localidades[i]));
    }

    // Tipos de quarto

    std::vector<Quarto> quartos = controlador->getQuartos();
    for (int i = 0; i < (int)quartos.size(); i++){
        ui->comboBoxQuarto->addItem(QString::fromStdString(quartos[i].getTipo() + " - " + Formatador::moeda(quartos[i].getValorDiaria()) + " / diária"),
                                    QString::fromStdString(quartos[i].getTipo()));
    }

    // Políticas de desconto (Strategy): a tela só conhece a classe base, as filhas vêm do controlador

    descontos = controlador->getDescontos();
    for (int i = 0; i < (int)descontos.size(); i++){
        ui->comboBoxDesconto->addItem(QString::fromStdString(descontos[i]->getNome()));
    }

    // Check-in: não aceita data que já passou, só de hoje até 12 meses pra frente

    ui->dateEditCheckin->setMinimumDate(Estilo::paraQDate(controlador->getInicioPeriodo()));
    ui->dateEditCheckin->setMaximumDate(Estilo::paraQDate(controlador->getFimPeriodo()));
    ui->dateEditCheckin->setDate(Estilo::paraQDate(Data::hoje()));
    Estilo::estilizarCalendario(ui->dateEditCheckin);

    // Eventos: qualquer mudança recalcula a prévia na hora

    connect(ui->comboBoxLocalidade, &QComboBox::currentIndexChanged, this, &TelaReserva::atualizarPrevia);
    connect(ui->comboBoxQuarto, &QComboBox::currentIndexChanged, this, &TelaReserva::atualizarPrevia);
    connect(ui->comboBoxDesconto, &QComboBox::currentIndexChanged, this, &TelaReserva::atualizarPrevia);
    connect(ui->dateEditCheckin, &QDateEdit::dateChanged, this, &TelaReserva::atualizarPrevia);
    connect(ui->spinBoxDiarias, &QSpinBox::valueChanged, this, &TelaReserva::atualizarPrevia);

    atualizarPrevia();
}

TelaReserva::~TelaReserva()
{
    delete ui;
}

void TelaReserva::preencher(const QString &localidade, const QString &tipoQuarto, const QDate &checkin, int diarias)
{
    ui->comboBoxLocalidade->setCurrentText(localidade);

    int indice = ui->comboBoxQuarto->findData(tipoQuarto);
    if (indice != -1){
        ui->comboBoxQuarto->setCurrentIndex(indice);
    }

    ui->dateEditCheckin->setDate(checkin);
    ui->spinBoxDiarias->setValue(diarias);

    ui->lineEditNome->setFocus();
}

std::string TelaReserva::getTipoSelecionado()
{
    return ui->comboBoxQuarto->currentData().toString().toStdString();
}

DescontoStrategy* TelaReserva::getDescontoSelecionado()
{
    int indice = ui->comboBoxDesconto->currentIndex();

    if (indice < 0 || indice >= (int)descontos.size()){
        return nullptr;
    }

    return descontos[indice];
}

// Mostra, antes de confirmar, se o quarto está livre e quanto vai custar

void TelaReserva::atualizarPrevia()
{
    Data checkin = Estilo::paraData(ui->dateEditCheckin->date());
    int diarias = ui->spinBoxDiarias->value();
    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();
    std::string tipo = getTipoSelecionado();

    ui->labelCheckout->setText("Check-out: " + QString::fromStdString(checkin.somarDias(diarias).formatar()));

    try{

        ui->labelDisponibilidade->setText(QString::fromStdString(controlador->consultarDisponibilidade(localidade, tipo, checkin, diarias)));

        SituacaoQuarto situacao = controlador->verificarSituacao(localidade, tipo, checkin, diarias);

        if (situacao == SituacaoQuarto::Ocupado){
            Estilo::definirEstado(ui->labelDisponibilidade, "erro");
        } else if (situacao == SituacaoQuarto::DisponivelComPendencia){
            Estilo::definirEstado(ui->labelDisponibilidade, "aviso");
        } else {
            Estilo::definirEstado(ui->labelDisponibilidade, "ok");
        }

        Reserva previa = controlador->simularReserva(atendenteAtual, localidade, tipo, checkin, diarias, getDescontoSelecionado());

        ui->labelValorSemDesconto->setText(QString::fromStdString(Formatador::moeda(previa.getValorSemDesconto())));
        ui->labelValorDesconto->setText("- " + QString::fromStdString(Formatador::moeda(previa.getValorDesconto())));
        ui->labelValorTotal->setText(QString::fromStdString(Formatador::moeda(previa.getValorTotal())));
        ui->labelValorEntrada->setText(QString::fromStdString(Formatador::moeda(previa.getValorEntrada())));

    }catch (const std::exception &erro){

        ui->labelDisponibilidade->setText(QString::fromStdString(erro.what()));
        Estilo::definirEstado(ui->labelDisponibilidade, "erro");
    }
}

// Se o CPF já está no cadastro de clientes (clientes.csv), completa o nome sozinho

void TelaReserva::on_lineEditCpf_textChanged(const QString &texto)
{
    ui->labelClienteCadastrado->setText("");

    if (!Cliente::cpfValido(texto.toStdString())){
        return;
    }

    Cliente cadastrado("", "");

    if (controlador->buscarCliente(texto.toStdString(), cadastrado)){
        ui->labelClienteCadastrado->setText("Cliente já cadastrado: " + QString::fromStdString(cadastrado.getNome()));

        if (ui->lineEditNome->text().trimmed().isEmpty()){
            ui->lineEditNome->setText(QString::fromStdString(cadastrado.getNome()));
        }
    }
}

void TelaReserva::limparCliente()
{
    ui->lineEditNome->clear();
    ui->lineEditCpf->clear();
    ui->labelClienteCadastrado->setText("");
}

void TelaReserva::on_pushButtonReservar_clicked()
{
    // Campos obrigatórios

    if (ui->lineEditNome->text().trimmed().isEmpty()){
        QMessageBox::warning(this, "Campo obrigatório", "Informe o nome completo do cliente.");
        ui->lineEditNome->setFocus();
        return;
    }

    if (ui->lineEditCpf->text().trimmed().isEmpty()){
        QMessageBox::warning(this, "Campo obrigatório", "Informe o CPF do cliente.");
        ui->lineEditCpf->setFocus();
        return;
    }

    Data checkin = Estilo::paraData(ui->dateEditCheckin->date());
    int diarias = ui->spinBoxDiarias->value();
    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();
    std::string tipo = getTipoSelecionado();

    // Avisa se já existe reserva pendente concorrendo pelo mesmo quarto

    if (controlador->verificarSituacao(localidade, tipo, checkin, diarias) == SituacaoQuarto::DisponivelComPendencia){

        QMessageBox::StandardButton continuar = QMessageBox::question(this, "Reserva concorrente",
            "Já existe reserva pendente para esse quarto nesse período.\n"
            "Quem pagar a entrada (1/3) primeiro fica com o quarto e a outra reserva é cancelada.\n\n"
            "Deseja registrar esta reserva mesmo assim?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);

        if (continuar != QMessageBox::Yes){
            return;
        }
    }

    try{

        int id = controlador->realizarReserva(
            atendenteAtual,
            ui->lineEditNome->text().toStdString(),
            ui->lineEditCpf->text().toStdString(),
            localidade,
            tipo,
            checkin,
            diarias,
            getDescontoSelecionado()
        );

        ui->textEditResumo->setPlainText(QString::fromStdString(controlador->getReserva(id).gerarResumo()));
        limparCliente();

        if (!controlador->getUltimaGravacaoOk()){
            QMessageBox::warning(this, "Arquivo não gravado", "A reserva foi registrada, mas não foi possível gravar o arquivo '" + QString::fromStdString(controlador->getArquivoReservas()) + "'.\nVerifique se a pasta do programa permite gravação.");
        }

        // A reserva só "acontece" depois que a entrada é paga

        QMessageBox::StandardButton resposta = QMessageBox::question(this, "Reserva registrada",
            "Reserva #" + QString::number(id) + " registrada com sucesso!\n\n"
            "Ela está PENDENTE de confirmação até o pagamento da entrada (1/3).\n"
            "Deseja registrar o pagamento da entrada agora?",
            QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);

        if (resposta == QMessageBox::Yes){
            pagarEntrada(id);
        }

        atualizarPrevia();

    }catch (const QuartoIndisponivel &erro){

        QMessageBox::warning(this, "Quarto indisponível", QString::fromStdString(erro.what()));
        atualizarPrevia();

    }catch (const std::exception &erro){

        QMessageBox::warning(this, "Dados inválidos", QString::fromStdString(erro.what()));
    }
}

void TelaReserva::pagarEntrada(int id)
{
    try{

        ResultadoPagamento resultado = controlador->confirmarPagamento(id);

        if (!controlador->getUltimaGravacaoOk()){
            QMessageBox::warning(this, "Arquivo não gravado", "O pagamento foi registrado, mas não foi possível gravar o arquivo '" + QString::fromStdString(controlador->getArquivoReservas()) + "'.");
        }

        ui->textEditResumo->setPlainText(QString::fromStdString(controlador->getReserva(id).gerarResumo()));

        QMessageBox::information(this, "Pagamento confirmado",
            "Entrada paga! A reserva #" + QString::number(id) + " está CONFIRMADA e o quarto ficou indisponível para esse período.");

        // Se outras reservas pendentes disputavam o mesmo quarto, o atendente precisa saber

        if (resultado.temAvisos()){

            QString avisos = "";
            std::vector<std::string> lista = resultado.getAvisos();

            for (int i = 0; i < (int)lista.size(); i++){
                avisos += QString::fromStdString(lista[i]) + "\n\n";
            }

            QMessageBox::warning(this, "Reservas canceladas", avisos.trimmed());
        }

    }catch (const std::exception &erro){

        QMessageBox::warning(this, "Pagamento não registrado", QString::fromStdString(erro.what()));
    }
}

void TelaReserva::on_pushButtonVoltar_clicked()
{
    close();
}

#include "telaconsulta.h"
#include "ui_telaconsulta.h"
#include "telareserva.h"
#include "Estilo.h"
#include "Formatador.h"
#include <QMessageBox>
#include <QHeaderView>

TelaConsulta::TelaConsulta(Atendente atendente, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaConsulta)
    , atendenteAtual(atendente)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    // Localidades

    std::vector<std::string> localidades = controlador->getLocalidades();
    for (int i = 0; i < (int)localidades.size(); i++){
        ui->comboBoxLocalidade->addItem(QString::fromStdString(localidades[i]));
    }

    // Tipos de quarto (o tipo fica guardado no item, o texto mostra o valor da diária)

    std::vector<Quarto> quartos = controlador->getQuartos();
    for (int i = 0; i < (int)quartos.size(); i++){
        ui->comboBoxQuarto->addItem(QString::fromStdString(quartos[i].getTipo() + " - " + Formatador::moeda(quartos[i].getValorDiaria()) + " / diária"),
                                    QString::fromStdString(quartos[i].getTipo()));
    }

    // Check-in: não aceita data que já passou, só de hoje até 12 meses pra frente

    ui->dateEditCheckin->setMinimumDate(Estilo::paraQDate(controlador->getInicioPeriodo()));
    ui->dateEditCheckin->setMaximumDate(Estilo::paraQDate(controlador->getFimPeriodo()));
    ui->dateEditCheckin->setDate(Estilo::paraQDate(Data::hoje()));
    Estilo::estilizarCalendario(ui->dateEditCheckin);

    // Tabela com a situação de todos os quartos

    ui->tableWidgetQuartos->setColumnCount(4);
    ui->tableWidgetQuartos->setHorizontalHeaderLabels(QStringList() << "Quarto" << "Descrição" << "Diária" << "Situação no período");
    ui->tableWidgetQuartos->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidgetQuartos->setSelectionMode(QAbstractItemView::NoSelection);
    ui->tableWidgetQuartos->setAlternatingRowColors(true);
    ui->tableWidgetQuartos->setShowGrid(false);
    ui->tableWidgetQuartos->verticalHeader()->setVisible(false);
    ui->tableWidgetQuartos->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidgetQuartos->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tableWidgetQuartos->horizontalHeader()->setStretchLastSection(false);

    // Eventos: qualquer mudança nos campos invalida o resultado que está na tela

    connect(ui->comboBoxLocalidade, &QComboBox::currentIndexChanged, this, &TelaConsulta::camposAlterados);
    connect(ui->comboBoxQuarto, &QComboBox::currentIndexChanged, this, &TelaConsulta::camposAlterados);
    connect(ui->dateEditCheckin, &QDateEdit::dateChanged, this, &TelaConsulta::camposAlterados);
    connect(ui->spinBoxDiarias, &QSpinBox::valueChanged, this, &TelaConsulta::camposAlterados);

    atualizarCheckout();
}

TelaConsulta::~TelaConsulta()
{
    delete ui;
}

std::string TelaConsulta::getTipoSelecionado()
{
    return ui->comboBoxQuarto->currentData().toString().toStdString();
}

void TelaConsulta::atualizarCheckout()
{
    Data checkin = Estilo::paraData(ui->dateEditCheckin->date());
    Data checkout = checkin.somarDias(ui->spinBoxDiarias->value());

    ui->labelCheckout->setText("Check-out: " + QString::fromStdString(checkout.formatar()));
}

void TelaConsulta::camposAlterados()
{
    atualizarCheckout();

    ui->labelResultado->setText("Dados alterados. Clique em Consultar para ver a disponibilidade.");
    Estilo::definirEstado(ui->labelResultado, "");

    ui->pushButtonReservar->setEnabled(false);
    ui->tableWidgetQuartos->setRowCount(0);
}

void TelaConsulta::preencherTabela(Data checkin, int diarias)
{
    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();
    std::vector<Quarto> quartos = controlador->getQuartos();

    ui->tableWidgetQuartos->setRowCount((int)quartos.size());

    for (int i = 0; i < (int)quartos.size(); i++){

        SituacaoQuarto situacao = controlador->verificarSituacao(localidade, quartos[i].getTipo(), checkin, diarias);

        QString texto;
        QString estado;

        if (situacao == SituacaoQuarto::Ocupado){
            texto = "Ocupado";
            estado = "erro";
        } else if (situacao == SituacaoQuarto::DisponivelComPendencia){
            texto = "Disponível (há reserva pendente)";
            estado = "aviso";
        } else {
            texto = "Disponível";
            estado = "ok";
        }

        QTableWidgetItem *itemSituacao = new QTableWidgetItem(texto);
        Estilo::colorirItem(itemSituacao, estado);

        QTableWidgetItem *itemDiaria = new QTableWidgetItem(QString::fromStdString(Formatador::moeda(quartos[i].getValorDiaria())));
        itemDiaria->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        ui->tableWidgetQuartos->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(quartos[i].getTipo())));
        ui->tableWidgetQuartos->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(quartos[i].getDescricao())));
        ui->tableWidgetQuartos->setItem(i, 2, itemDiaria);
        ui->tableWidgetQuartos->setItem(i, 3, itemSituacao);
    }
}

void TelaConsulta::on_pushButtonConsultar_clicked()
{
    Data checkin = Estilo::paraData(ui->dateEditCheckin->date());
    int diarias = ui->spinBoxDiarias->value();
    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();
    std::string tipo = getTipoSelecionado();

    try{

        std::string mensagem = controlador->consultarDisponibilidade(localidade, tipo, checkin, diarias);
        SituacaoQuarto situacao = controlador->verificarSituacao(localidade, tipo, checkin, diarias);

        ui->labelResultado->setText(QString::fromStdString(mensagem));

        if (situacao == SituacaoQuarto::Ocupado){
            Estilo::definirEstado(ui->labelResultado, "erro");
        } else if (situacao == SituacaoQuarto::DisponivelComPendencia){
            Estilo::definirEstado(ui->labelResultado, "aviso");
        } else {
            Estilo::definirEstado(ui->labelResultado, "ok");
        }

        // Só deixa reservar se o quarto estiver livre em todas as diárias

        ui->pushButtonReservar->setEnabled(situacao != SituacaoQuarto::Ocupado);

        preencherTabela(checkin, diarias);

    }catch (const std::exception &erro){

        QMessageBox::warning(this, "Consulta inválida", QString::fromStdString(erro.what()));
    }
}

// Depois do "ok" de disponibilidade o atendente já segue para a reserva com os dados preenchidos

void TelaConsulta::on_pushButtonReservar_clicked()
{
    TelaReserva tela(atendenteAtual, this);

    tela.preencher(ui->comboBoxLocalidade->currentText(),
                   QString::fromStdString(getTipoSelecionado()),
                   ui->dateEditCheckin->date(),
                   ui->spinBoxDiarias->value());
    tela.exec();

    on_pushButtonConsultar_clicked(); // A disponibilidade pode ter mudado
}

void TelaConsulta::on_pushButtonVoltar_clicked()
{
    close();
}

#include "telalistagem.h"
#include "ui_telalistagem.h"
#include "telapagamento.h"
#include "Estilo.h"
#include "Formatador.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QDir>
#include <QGuiApplication>
#include <QScreen>

TelaListagem::TelaListagem(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaListagem)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();
    controlador->adicionarObservador(this);

    // Tabela (atendente, cliente, localidade, quarto, período, valores e desconto; o restante fica nos detalhes)

    QStringList colunas;
    colunas << "#" << "Check-in" << "Diárias" << "Localidade" << "Quarto" << "Cliente" << "Atendente"
            << "Política de desconto" << "Desconto" << "Total" << "Entrada (1/3)" << "Status";

    ui->tableWidgetReservas->setColumnCount(colunas.size());
    ui->tableWidgetReservas->setHorizontalHeaderLabels(colunas);
    ui->tableWidgetReservas->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidgetReservas->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidgetReservas->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidgetReservas->setAlternatingRowColors(true);
    ui->tableWidgetReservas->setShowGrid(false);
    ui->tableWidgetReservas->setSortingEnabled(false); // A ordem é sempre por data de check-in
    ui->tableWidgetReservas->verticalHeader()->setVisible(false);
    ui->tableWidgetReservas->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidgetReservas->horizontalHeader()->setStretchLastSection(true);

    // Abre grande, mas sem passar do tamanho da tela

    QRect tela = QGuiApplication::primaryScreen()->availableGeometry();
    resize(qMin(1300, tela.width() - 40), qMin(780, tela.height() - 60));

    carregarTabela();
}

TelaListagem::~TelaListagem()
{
    controlador->removerObservador(this);
    delete ui;
}

// Observer: o controlador avisou que as reservas mudaram

void TelaListagem::reservasAlteradas()
{
    carregarTabela();
}

int TelaListagem::getIdSelecionado()
{
    QList<QTableWidgetItem*> selecionados = ui->tableWidgetReservas->selectedItems();

    if (selecionados.isEmpty()){
        return -1;
    }

    return ui->tableWidgetReservas->item(selecionados.first()->row(), 0)->data(Qt::UserRole).toInt();
}

void TelaListagem::carregarTabela()
{
    int idSelecionado = getIdSelecionado(); // Pra manter a seleção depois de recarregar

    std::vector<Reserva> reservas = controlador->getReservasOrdenadas();
    int total = (int)reservas.size();

    ui->tableWidgetReservas->setRowCount(total);

    for (int i = 0; i < total; i++){

        Reserva r = reservas[i];

        QStringList textos;
        textos << ("#" + QString::number(r.getId()))
               << QString::fromStdString(r.getDataCheckin().formatar())
               << QString::number(r.getNumeroDiarias())
               << QString::fromStdString(r.getLocalidade())
               << QString::fromStdString(r.getQuarto().getTipo())
               << QString::fromStdString(r.getCliente().getNome())
               << QString::fromStdString(r.getAtendente().getLogin())
               << QString::fromStdString(r.getDesconto()->getNome())
               << QString::fromStdString(Formatador::moeda(r.getValorDesconto()))
               << QString::fromStdString(Formatador::moeda(r.getValorTotal()))
               << QString::fromStdString(Formatador::moeda(r.getValorEntrada()))
               << QString::fromStdString(r.getStatus());

        for (int c = 0; c < textos.size(); c++){

            QTableWidgetItem *item = new QTableWidgetItem(textos[c]);

            if (c == 0){
                item->setData(Qt::UserRole, r.getId()); // Guarda o id pra achar a reserva depois
            }

            if (c == 0 || c == 2){
                item->setTextAlignment(Qt::AlignCenter);
            } else if (c >= 8 && c <= 10){
                item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            }

            // Indicação visual do status

            if (c == 11){
                if (r.getCancelada()){
                    Estilo::colorirItem(item, "erro");
                } else if (r.getConfirmada()){
                    Estilo::colorirItem(item, "ok");
                } else {
                    Estilo::colorirItem(item, "aviso");
                }
                item->setTextAlignment(Qt::AlignCenter);
            }

            ui->tableWidgetReservas->setItem(i, c, item);
        }

        if (r.getId() == idSelecionado){
            ui->tableWidgetReservas->selectRow(i);
        }
    }

    // Resumo em cima da tabela

    if (total == 0){
        ui->labelContagem->setText("Nenhuma reserva cadastrada ainda.");
    } else {
        ui->labelContagem->setText(QString::number(total) + (total == 1 ? " reserva" : " reservas") +
            "  -  " + QString::number(controlador->contarConfirmadas()) + " confirmada(s)" +
            "  -  " + QString::number(controlador->contarPendentes()) + " pendente(s)" +
            "  -  " + QString::number(controlador->contarCanceladas()) + " cancelada(s)" +
            "  -  ordenadas pela data de check-in");
    }

    on_tableWidgetReservas_itemSelectionChanged();
}

// Mostra os detalhes da reserva escolhida e libera o botão de pagamento só se ela estiver pendente

void TelaListagem::on_tableWidgetReservas_itemSelectionChanged()
{
    int id = getIdSelecionado();

    if (id == -1){
        ui->textEditDetalhes->clear();
        ui->pushButtonPagar->setEnabled(false);
        return;
    }

    try{

        Reserva r = controlador->getReserva(id);

        ui->textEditDetalhes->setPlainText(QString::fromStdString(r.gerarResumo()));
        ui->pushButtonPagar->setEnabled(r.getPendente());

    }catch (const std::exception &erro){

        ui->textEditDetalhes->setPlainText(QString::fromStdString(erro.what()));
        ui->pushButtonPagar->setEnabled(false);
    }
}

void TelaListagem::on_pushButtonPagar_clicked()
{
    int id = getIdSelecionado();

    if (id == -1){
        QMessageBox::information(this, "Nenhuma reserva selecionada", "Clique em uma reserva pendente da tabela primeiro.");
        return;
    }

    TelaPagamento tela(id, this);
    tela.exec(); // Se o pagamento for feito, o controlador avisa (Observer) e a tabela se atualiza
}

void TelaListagem::on_pushButtonGerarArquivo_clicked()
{
    if (controlador->gerarArquivo()){
        QMessageBox::information(this, "Arquivo gerado",
            "O arquivo foi gravado com todas as reservas, ordenadas pela data de check-in:\n\n" +
            QDir::current().absoluteFilePath(QString::fromStdString(controlador->getArquivoReservas())));
    } else {
        QMessageBox::critical(this, "Erro", "Não foi possível gravar o arquivo '" + QString::fromStdString(controlador->getArquivoReservas()) + "'.");
    }
}

void TelaListagem::on_pushButtonVoltar_clicked()
{
    close();
}

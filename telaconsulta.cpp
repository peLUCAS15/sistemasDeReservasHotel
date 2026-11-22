#include "telaconsulta.h"
#include "ui_telaconsulta.h"
#include <QMessageBox>
#include "Data.h"

TelaConsulta::TelaConsulta(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaConsulta)
{
    ui->setupUi(this);

    controlador = ControladorReservas::getInstancia();

    std::vector<std::string> localidades = controlador->getLocalidades();
    for (int i = 0; i < (int)localidades.size(); i++){
        ui->comboBoxLocalidade->addItem(QString::fromStdString(localidades[i]));
    }
}

TelaConsulta::~TelaConsulta()
{
    delete ui;
}

void TelaConsulta::on_pushButtonConsultar_clicked()
{
    int dia = ui->lineEditDia->text().toInt();
    int mes = ui->lineEditMes->text().toInt();
    int ano = ui->lineEditAno->text().toInt();

    Data checkin(dia, mes, ano);

    if (!checkin.valida()){
        QMessageBox::warning(this, "Data Invalida", "Por favor, digite uma data de check-in valida (DD/MM/AAAA)!");
        return;
    }

    int diarias = ui->spinBoxDiarias->value();
    std::string localidade = ui->comboBoxLocalidade->currentText().toStdString();

    std::string resultado = controlador->consultarDisponibilidade(localidade, checkin, diarias);
    ui->textEditResultado->setPlainText(QString::fromStdString(resultado));
}

void TelaConsulta::on_pushButtonVoltar_clicked()
{
    close();
}

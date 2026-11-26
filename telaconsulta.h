#ifndef TELACONSULTA_H
#define TELACONSULTA_H

#include <QDialog>
#include "Atendente.h"
#include "ControladorReservas.h"

namespace Ui {
class TelaConsulta;
}

class TelaConsulta : public QDialog
{
    Q_OBJECT

public:
    explicit TelaConsulta(Atendente atendente, QWidget *parent = nullptr);
    ~TelaConsulta() override;

private slots:
    void on_pushButtonConsultar_clicked();
    void on_pushButtonReservar_clicked();
    void on_pushButtonVoltar_clicked();
    void camposAlterados(); // Qualquer campo mudou: o resultado anterior não vale mais

private:
    Ui::TelaConsulta *ui;
    ControladorReservas *controlador;
    Atendente atendenteAtual;

    std::string getTipoSelecionado();
    void atualizarCheckout();
    void preencherTabela(Data checkin, int diarias);
};

#endif // TELACONSULTA_H

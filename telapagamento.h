#ifndef TELAPAGAMENTO_H
#define TELAPAGAMENTO_H

#include <QDialog>
#include "ControladorReservas.h"

namespace Ui {
class TelaPagamento;
}

// Tela de confirmação do pagamento da entrada (abre a partir da listagem)

class TelaPagamento : public QDialog
{
    Q_OBJECT

public:
    explicit TelaPagamento(int idReserva, QWidget *parent = nullptr);
    ~TelaPagamento() override;

private slots:
    void on_pushButtonPagar_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaPagamento *ui;
    ControladorReservas *controlador;
    int idReserva;
};

#endif // TELAPAGAMENTO_H

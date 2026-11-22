#ifndef TELAPAGAMENTO_H
#define TELAPAGAMENTO_H

#include <QDialog>
#include "ControladorReservas.h"

namespace Ui {
class TelaPagamento;
}

class TelaPagamento : public QDialog
{
    Q_OBJECT

public:
    explicit TelaPagamento(QWidget *parent = nullptr);
    ~TelaPagamento() override;

private slots:
    void on_pushButtonPagar_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaPagamento *ui;
    ControladorReservas *controlador;
    void atualizarLista();
};

#endif // TELAPAGAMENTO_H

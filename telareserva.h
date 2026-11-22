#ifndef TELARESERVA_H
#define TELARESERVA_H

#include <QDialog>
#include <vector>
#include "Atendente.h"
#include "ControladorReservas.h"
#include "DescontoStrategy.h"

namespace Ui {
class TelaReserva;
}

class TelaReserva : public QDialog
{
    Q_OBJECT

public:
    explicit TelaReserva(Atendente atendente, QWidget *parent = nullptr);
    ~TelaReserva() override;

private slots:
    void on_pushButtonReservar_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaReserva *ui;
    ControladorReservas *controlador;
    Atendente atendenteAtual;
    std::vector<DescontoStrategy*> descontos;
};

#endif // TELARESERVA_H

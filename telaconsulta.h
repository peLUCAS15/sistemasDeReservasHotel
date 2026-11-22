#ifndef TELACONSULTA_H
#define TELACONSULTA_H

#include <QDialog>
#include "ControladorReservas.h"

namespace Ui {
class TelaConsulta;
}

class TelaConsulta : public QDialog
{
    Q_OBJECT

public:
    explicit TelaConsulta(QWidget *parent = nullptr);
    ~TelaConsulta() override;

private slots:
    void on_pushButtonConsultar_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaConsulta *ui;
    ControladorReservas *controlador;
};

#endif // TELACONSULTA_H

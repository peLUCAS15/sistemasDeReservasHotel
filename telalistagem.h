#ifndef TELALISTAGEM_H
#define TELALISTAGEM_H

#include <QDialog>
#include "ControladorReservas.h"

namespace Ui {
class TelaListagem;
}

class TelaListagem : public QDialog
{
    Q_OBJECT

public:
    explicit TelaListagem(QWidget *parent = nullptr);
    ~TelaListagem() override;

private slots:
    void on_pushButtonGerarArquivo_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaListagem *ui;
    ControladorReservas *controlador;
};

#endif // TELALISTAGEM_H

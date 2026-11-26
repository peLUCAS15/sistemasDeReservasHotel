#ifndef TELALISTAGEM_H
#define TELALISTAGEM_H

#include <QDialog>
#include "ControladorReservas.h"
#include "ObservadorReservas.h"

namespace Ui {
class TelaListagem;
}

// A listagem é um Observer: se alguma reserva mudar (pagamento, cancelamento), a tabela se atualiza sozinha

class TelaListagem : public QDialog, public ObservadorReservas
{
    Q_OBJECT

public:
    explicit TelaListagem(QWidget *parent = nullptr);
    ~TelaListagem() override;

    void reservasAlteradas() override;

private slots:
    void on_tableWidgetReservas_itemSelectionChanged();
    void on_pushButtonPagar_clicked();
    void on_pushButtonGerarArquivo_clicked();
    void on_pushButtonVoltar_clicked();

private:
    Ui::TelaListagem *ui;
    ControladorReservas *controlador;

    int getIdSelecionado();
    void carregarTabela();
};

#endif // TELALISTAGEM_H

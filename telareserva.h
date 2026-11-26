#ifndef TELARESERVA_H
#define TELARESERVA_H

#include <QDialog>
#include <QDate>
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

    // Usado pela tela de consulta para já abrir com os dados escolhidos

    void preencher(const QString &localidade, const QString &tipoQuarto, const QDate &checkin, int diarias);

private slots:
    void on_pushButtonReservar_clicked();
    void on_pushButtonVoltar_clicked();
    void on_lineEditCpf_textChanged(const QString &texto);
    void atualizarPrevia(); // Recalcula disponibilidade e valores sempre que um campo muda

private:
    Ui::TelaReserva *ui;
    ControladorReservas *controlador;
    Atendente atendenteAtual;
    std::vector<DescontoStrategy*> descontos; // Estratégias de desconto (quem cria e guarda é o controlador)

    std::string getTipoSelecionado();
    DescontoStrategy* getDescontoSelecionado();
    void limparCliente();
    void pagarEntrada(int id);
};

#endif // TELARESERVA_H

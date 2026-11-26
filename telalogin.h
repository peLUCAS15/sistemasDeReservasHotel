#ifndef TELALOGIN_H
#define TELALOGIN_H

#include <QDialog>
#include "Atendente.h"
#include "CadastroAtendentes.h"

namespace Ui {
class TelaLogin;
}

class TelaLogin : public QDialog
{
    Q_OBJECT

public:
    explicit TelaLogin(QWidget *parent = nullptr);
    ~TelaLogin() override;

    Atendente getAtendenteLogado() const;

private slots:
    void on_pushButtonEntrar_clicked();
    void on_checkBoxMostrarSenha_toggled(bool marcado);

private:
    Ui::TelaLogin *ui;
    CadastroAtendentes cadastro;
    Atendente atendenteLogado;
};

#endif // TELALOGIN_H

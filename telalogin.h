#ifndef TELALOGIN_H
#define TELALOGIN_H

#include <QDialog>
#include <vector>
#include "Atendente.h"

namespace Ui {
class TelaLogin;
}

class TelaLogin : public QDialog
{
    Q_OBJECT

public:
    explicit TelaLogin(QWidget *parent = nullptr);
    ~TelaLogin() override;

    Atendente getAtendenteLogado();

private slots:
    void on_pushButtonEntrar_clicked();

private:
    Ui::TelaLogin *ui;
    std::vector<Atendente> atendentes;
    Atendente atendenteLogado;
};

#endif // TELALOGIN_H

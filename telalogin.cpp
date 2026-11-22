#include "telalogin.h"
#include "ui_telalogin.h"
#include <QMessageBox>

TelaLogin::TelaLogin(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaLogin)
{
    ui->setupUi(this);

    // Mesmos atendentes cadastrados no Main.c++ original
    atendentes.push_back(Atendente("atendente1", "senha1"));
    atendentes.push_back(Atendente("atendente2", "senha2"));
    atendentes.push_back(Atendente("atendente3", "senha3"));
    atendentes.push_back(Atendente("atendente4", "senha4"));
}

TelaLogin::~TelaLogin()
{
    delete ui;
}

Atendente TelaLogin::getAtendenteLogado()
{
    return atendenteLogado;
}

void TelaLogin::on_pushButtonEntrar_clicked()
{
    std::string login = ui->lineEditLogin->text().trimmed().toStdString();
    std::string senha = ui->lineEditSenha->text().toStdString();

    int total = atendentes.size();

    for (int i = 0; i < total; i++){
        if (atendentes[i].autenticar(login, senha)){
            atendenteLogado = atendentes[i];
            QMessageBox::information(this, "Bem-vindo(a)",
                "Bem-vindo(a), " + QString::fromStdString(login) + "!");
            accept();
            return;
        }
    }

    ui->labelMensagemErro->setText("Login ou senha incorretos!");
    QMessageBox::warning(this, "Erro de Autenticacao", "Login ou senha incorretos!");
}

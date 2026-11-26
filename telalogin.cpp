#include "telalogin.h"
#include "ui_telalogin.h"
#include <QMessageBox>
#include <QLineEdit>

TelaLogin::TelaLogin(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TelaLogin)
{
    ui->setupUi(this);
    ui->lineEditLogin->setFocus();
}

TelaLogin::~TelaLogin()
{
    delete ui;
}

Atendente TelaLogin::getAtendenteLogado() const
{
    return atendenteLogado;
}

void TelaLogin::on_checkBoxMostrarSenha_toggled(bool marcado)
{
    if (marcado){
        ui->lineEditSenha->setEchoMode(QLineEdit::Normal);
    } else {
        ui->lineEditSenha->setEchoMode(QLineEdit::Password);
    }
}

void TelaLogin::on_pushButtonEntrar_clicked()
{
    std::string login = ui->lineEditLogin->text().trimmed().toStdString();
    std::string senha = ui->lineEditSenha->text().toStdString();

    // Campos obrigatórios

    if (login.empty() || senha.empty()){
        ui->labelMensagemErro->setText("Preencha o usuário e a senha.");
        QMessageBox::warning(this, "Campos obrigatórios", "Preencha o usuário e a senha para entrar.");

        if (login.empty()){
            ui->lineEditLogin->setFocus();
        } else {
            ui->lineEditSenha->setFocus();
        }
        return;
    }

    Atendente logado;

    if (cadastro.autenticar(login, senha, logado)){
        atendenteLogado = logado;
        accept();
        return;
    }

    ui->labelMensagemErro->setText("Usuário ou senha incorretos. Tente novamente.");
    QMessageBox::warning(this, "Erro de autenticação", "Usuário ou senha incorretos.\n\nConfira os dados e tente novamente.");

    ui->lineEditSenha->clear();
    ui->lineEditSenha->setFocus();
}

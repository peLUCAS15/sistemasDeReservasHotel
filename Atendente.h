#ifndef ATENDENTE_H
#define ATENDENTE_H

#include <string>
#include "Pessoa.h"

class Atendente : public Pessoa{

    private:

        std::string login;
        std::string senha;

    public:

        Atendente();
        Atendente(std::string login, std::string senha, std::string nome);

        std::string getLogin() const;

        bool autenticar(std::string login, std::string senha) const;

        std::string getPapel() const override;

        std::string getIdentificacao() const override;

};

#endif

#ifndef CADASTROATENDENTES_H
#define CADASTROATENDENTES_H

#include <string>
#include <vector>
#include "Atendente.h"

// Guarda os atendentes cadastrados (4 contas de teste)

class CadastroAtendentes{

    private:

        std::vector<Atendente> atendentes;

    public:

        CadastroAtendentes();

        // Devolve true e preenche "logado" se o login e a senha baterem

        bool autenticar(std::string login, std::string senha, Atendente& logado) const;

        bool buscarPorLogin(std::string login, Atendente& encontrado) const;

};

#endif

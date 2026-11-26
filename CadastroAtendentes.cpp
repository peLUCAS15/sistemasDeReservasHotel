#include "CadastroAtendentes.h"

// Construtor

CadastroAtendentes::CadastroAtendentes(){

    atendentes.push_back(Atendente("atendente1", "senha1", "Atendente 1"));
    atendentes.push_back(Atendente("atendente2", "senha2", "Atendente 2"));
    atendentes.push_back(Atendente("atendente3", "senha3", "Atendente 3"));
    atendentes.push_back(Atendente("atendente4", "senha4", "Atendente 4"));

}

bool CadastroAtendentes::autenticar(std::string login, std::string senha, Atendente& logado) const{

    int total = atendentes.size();

    for (int i = 0; i < total; i++){

        if (atendentes[i].autenticar(login, senha)){

            logado = atendentes[i];
            return true;
        }
    }

    return false;

}

bool CadastroAtendentes::buscarPorLogin(std::string login, Atendente& encontrado) const{

    int total = atendentes.size();

    for (int i = 0; i < total; i++){

        if (atendentes[i].getLogin() == login){

            encontrado = atendentes[i];
            return true;
        }
    }

    return false;

}

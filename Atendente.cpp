#include "Atendente.h"

// Construtores

Atendente::Atendente() : Pessoa(){

    this->login = "";
    this->senha = "";

}

Atendente::Atendente(std::string login, std::string senha, std::string nome) : Pessoa(nome){

    this->login = login;
    this->senha = senha;

}

std::string Atendente::getLogin() const{
    return login;
}

bool Atendente::autenticar(std::string login, std::string senha) const{

    return this->login == login && this->senha == senha;

}

std::string Atendente::getPapel() const{
    return "Atendente";
}

std::string Atendente::getIdentificacao() const{
    return "login " + login;
}

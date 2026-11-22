#include "Atendente.h"

// Construtores

Atendente::Atendente(){

    this->login = "";
    this->senha = "";

}

Atendente::Atendente(std::string login, std::string senha){

    this->login = login;
    this->senha = senha;

}

std::string Atendente::getLogin(){
    return login;
}

bool Atendente::autenticar(std::string login, std::string senha){

    return this->login == login && this->senha == senha;

}

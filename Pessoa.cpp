#include "Pessoa.h"

// Construtores

Pessoa::Pessoa(){

    this->nome = "";

}

Pessoa::Pessoa(std::string nome){

    this->nome = nome;

}

std::string Pessoa::getNome() const{
    return nome;
}

void Pessoa::setNome(std::string nome){
    this->nome = nome;
}

std::string Pessoa::descrever() const{

    return getPapel() + ": " + nome + " (" + getIdentificacao() + ")";

}

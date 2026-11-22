#include "Quarto.h"

// Construtor

Quarto::Quarto(std::string tipo, std::string descricao, double valorDiaria){

    this->tipo = tipo;
    this->descricao = descricao;
    this->valorDiaria = valorDiaria;

}

std::string Quarto::getTipo(){
    return tipo;
}

std::string Quarto::getDescricao(){
    return descricao;
}

double Quarto::getValorDiaria(){
    return valorDiaria;
}

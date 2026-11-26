#include "Quarto.h"

// Construtor

Quarto::Quarto(std::string tipo, std::string descricao, double valorDiaria){

    this->tipo = tipo;
    this->descricao = descricao;
    this->valorDiaria = valorDiaria;

}

std::string Quarto::getTipo() const{
    return tipo;
}

std::string Quarto::getDescricao() const{
    return descricao;
}

double Quarto::getValorDiaria() const{
    return valorDiaria;
}

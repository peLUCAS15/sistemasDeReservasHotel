#include "DescontoStrategy.h"

// Sem desconto

double SemDesconto::calcularDesconto(double valor){
    return valor * 0;
}

std::string SemDesconto::getNome(){
    return "Sem desconto";
}

// Cliente VIP

double DescontoVIP::calcularDesconto(double valor){
    return valor * 0.10;
}

std::string DescontoVIP::getNome(){
    return "Cliente VIP (10%)";
}

// Baixa temporada

double DescontoBaixaTemporada::calcularDesconto(double valor){
    return valor * 0.20;
}

std::string DescontoBaixaTemporada::getNome(){
    return "Baixa temporada (20%)";
}

// Feriado

double DescontoFeriado::calcularDesconto(double valor){
    return valor * 0.15;
}

std::string DescontoFeriado::getNome(){
    return "Promocao de feriado (15%)";
}

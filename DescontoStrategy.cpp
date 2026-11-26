#include "DescontoStrategy.h"

// Sem desconto

double SemDesconto::calcularDesconto(double valor) const{
    return valor * 0;
}

std::string SemDesconto::getNome() const{
    return "Sem desconto (0%)";
}

// Cliente VIP

double DescontoVIP::calcularDesconto(double valor) const{
    return valor * 0.10;
}

std::string DescontoVIP::getNome() const{
    return "Cliente VIP (10%)";
}

// Baixa temporada

double DescontoBaixaTemporada::calcularDesconto(double valor) const{
    return valor * 0.20;
}

std::string DescontoBaixaTemporada::getNome() const{
    return "Baixa temporada (20%)";
}

// Feriado

double DescontoFeriado::calcularDesconto(double valor) const{
    return valor * 0.15;
}

std::string DescontoFeriado::getNome() const{
    return "Promoção de feriados (15%)";
}

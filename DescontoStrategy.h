#ifndef DESCONTOSTRATEGY_H
#define DESCONTOSTRATEGY_H

#include <string>

// Padrão Strategy 
// um ponteiro pra classe base. Pra criar um desconto novo é só criar outra filha.

class DescontoStrategy{ // Classe abstrata

    public:

        virtual ~DescontoStrategy() {}

        virtual double calcularDesconto(double valor) = 0;

        virtual std::string getNome() = 0;

};

// Sem desconto

class SemDesconto : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) override;

        std::string getNome() override;

};

// Desconto VIP

class DescontoVIP : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) override;

        std::string getNome() override;

};

// Desconto baixa temporada

class DescontoBaixaTemporada : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) override;

        std::string getNome() override;

};

// Desconto feriado

class DescontoFeriado : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) override;

        std::string getNome() override;

};

#endif

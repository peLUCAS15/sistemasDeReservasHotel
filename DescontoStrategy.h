#ifndef DESCONTOSTRATEGY_H
#define DESCONTOSTRATEGY_H

#include <string>

// Padrão Strategy
// A reserva só conhece um ponteiro pra classe base. Pra criar um desconto novo é só criar outra filha
// e cadastrar no controlador, sem mexer na lógica de reserva.

class DescontoStrategy{ // Classe abstrata

    public:

        virtual ~DescontoStrategy() {}

        virtual double calcularDesconto(double valor) const = 0;

        virtual std::string getNome() const = 0;

};

// Sem desconto

class SemDesconto : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) const override;

        std::string getNome() const override;

};

// Desconto VIP

class DescontoVIP : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) const override;

        std::string getNome() const override;

};

// Desconto baixa temporada

class DescontoBaixaTemporada : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) const override;

        std::string getNome() const override;

};

// Desconto feriado

class DescontoFeriado : public DescontoStrategy{

    public:

        double calcularDesconto(double valor) const override;

        std::string getNome() const override;

};

#endif

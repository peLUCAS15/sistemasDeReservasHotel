#ifndef QUARTO_H
#define QUARTO_H

#include <string>

class Quarto{

    private:

        std::string tipo;
        std::string descricao;
        double valorDiaria;

    public:

        Quarto(std::string tipo, std::string descricao, double valorDiaria);

        // Getters

        std::string getTipo() const;
        std::string getDescricao() const;
        double getValorDiaria() const;

};

#endif

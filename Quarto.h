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
        
        std::string getTipo();
        std::string getDescricao();
        double getValorDiaria();

};

#endif

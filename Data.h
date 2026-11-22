#ifndef DATA_H
#define DATA_H

#include <fstream>
#include <string>

class Data{

    private:

        int dia;
        int mes;
        int ano;

        bool bissexto();

        int diasDoMes(int m);

    public:

        Data();
        Data(int dia, int mes, int ano);

        // Getters
        
        int getDia();
        int getMes();
        int getAno();

        bool valida();

        int emDias(); // Transforma a data em número de dias pra poder comparar

        std::string formatar(); // Retorna a data como string (DD/MM/AAAA) para a interface

        void exibir();

        void escrever(std::ofstream& arquivo);

};

#endif

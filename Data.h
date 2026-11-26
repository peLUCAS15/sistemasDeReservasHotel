#ifndef DATA_H
#define DATA_H

#include <string>

class Data{

    private:

        int dia;
        int mes;
        int ano;

        bool bissexto() const;

        int diasDoMes(int m) const;

    public:

        Data();
        Data(int dia, int mes, int ano);

        // Getters

        int getDia() const;
        int getMes() const;
        int getAno() const;

        bool valida() const;

        int emDias() const; // Transforma a data em número de dias pra poder comparar

        int diasNoMes() const; // Quantos dias tem o mês dessa data

        Data somarDias(int quantidade) const; // Ex: check-in + diárias = check-out

        Data somarMeses(int quantidade) const; // Sempre cai no dia 1 do mês de destino

        Data primeiroDiaDoMes() const;

        Data ultimoDiaDoMes() const;

        std::string formatar() const; // Retorna a data como string (DD/MM/AAAA) para a interface

        static Data hoje(); // Data do computador

        static Data deTexto(std::string texto, bool& ok); // Lê "DD/MM/AAAA" (usado ao carregar o arquivo)

};

#endif

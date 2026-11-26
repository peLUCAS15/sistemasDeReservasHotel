#ifndef PESSOA_H
#define PESSOA_H

#include <string>

// Classe base (abstrata): o atendente e o cliente são pessoas, então os dois herdam daqui

class Pessoa{

    private:

        std::string nome;

    public:

        Pessoa();
        Pessoa(std::string nome);

        virtual ~Pessoa() {}

        // Getters e setters

        std::string getNome() const;

        void setNome(std::string nome);

        // Cada filha define o seu jeito (polimorfismo)

        virtual std::string getPapel() const = 0; // "Atendente" ou "Cliente"

        virtual std::string getIdentificacao() const = 0; // login do atendente ou CPF do cliente

        std::string descrever() const; // Ex: "Cliente: Maria Silva (CPF 529.982.247-25)"

};

#endif

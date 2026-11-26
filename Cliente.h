#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
#include "Pessoa.h"

class Cliente : public Pessoa{

    private:

        std::string cpf; // Sempre guardado formatado (000.000.000-00)

    public:

        Cliente(std::string nome, std::string cpf);

        // Getters

        std::string getCpf() const;

        std::string getPapel() const override;

        std::string getIdentificacao() const override;

        // Validações (não dependem de nenhum objeto, por isso são static)

        static std::string apenasDigitos(std::string texto);

        static bool cpfValido(std::string cpf); // Confere os 11 dígitos e os dois dígitos verificadores

        static std::string formatarCpf(std::string cpf); // 52998224725 -> 529.982.247-25

        static bool nomeValido(std::string nome); // Pelo menos nome e sobrenome, só letras

};

#endif

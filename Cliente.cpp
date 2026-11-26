#include "Cliente.h"
#include <cctype>

// Construtor

Cliente::Cliente(std::string nome, std::string cpf) : Pessoa(nome){

    this->cpf = cpf;

}

std::string Cliente::getCpf() const{
    return cpf;
}

std::string Cliente::getPapel() const{
    return "Cliente";
}

std::string Cliente::getIdentificacao() const{
    return "CPF " + cpf;
}

// Deixa só os números (tira pontos, traço e espaços)

std::string Cliente::apenasDigitos(std::string texto){

    std::string digitos = "";
    int total = texto.size();

    for (int i = 0; i < total; i++){

        if (texto[i] >= '0' && texto[i] <= '9'){

            digitos += texto[i];
        }
    }

    return digitos;

}

bool Cliente::cpfValido(std::string cpf){

    std::string d = apenasDigitos(cpf);

    if (d.size() != 11){

        return false;
    }

    // 111.111.111-11, 222.222.222-22... passam na conta mas não existem

    bool todosIguais = true;

    for (int i = 1; i < 11; i++){

        if (d[i] != d[0]){

            todosIguais = false;
        }
    }

    if (todosIguais){

        return false;
    }

    // Dois dígitos verificadores

    for (int posicao = 9; posicao <= 10; posicao++){

        int soma = 0;

        for (int i = 0; i < posicao; i++){

            soma = soma + (d[i] - '0') * (posicao + 1 - i);
        }

        int digito = (soma * 10) % 11;

        if (digito == 10){

            digito = 0;
        }

        if (digito != d[posicao] - '0'){

            return false;
        }
    }

    return true;

}

std::string Cliente::formatarCpf(std::string cpf){

    std::string d = apenasDigitos(cpf);

    if (d.size() != 11){

        return cpf;
    }

    return d.substr(0, 3) + "." + d.substr(3, 3) + "." + d.substr(6, 3) + "-" + d.substr(9, 2);

}

bool Cliente::nomeValido(std::string nome){

    int palavras = 0;
    bool dentroDePalavra = false;
    int total = nome.size();

    for (int i = 0; i < total; i++){

        unsigned char c = nome[i];

        if (c == ' '){

            dentroDePalavra = false;

        }else if (std::isalpha(c) || c >= 128 || c == '\'' || c == '-' || c == '.'){ // c >= 128: letras com acento (UTF-8)

            if (!dentroDePalavra){

                palavras++;
                dentroDePalavra = true;
            }

        }else{

            return false; // número, ponto e vírgula, etc.
        }
    }

    return palavras >= 2;

}

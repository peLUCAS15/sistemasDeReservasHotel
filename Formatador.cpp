#include "Formatador.h"

std::string Formatador::decimal(double valor){

    long long centavos = (long long)(valor * 100 + 0.5);

    std::string reais = std::to_string(centavos / 100);
    int resto = centavos % 100;

    std::string texto = reais + ",";

    if (resto < 10){

        texto += "0";
    }

    texto += std::to_string(resto);

    return texto;

}

std::string Formatador::moeda(double valor){

    long long centavos = (long long)(valor * 100 + 0.5);

    std::string reais = std::to_string(centavos / 100);
    int resto = centavos % 100;

    // Põe o ponto dos milhares (1260 -> 1.260)

    std::string comPontos = "";
    int total = reais.size();

    for (int i = 0; i < total; i++){

        comPontos += reais[i];

        int faltam = total - 1 - i;

        if (faltam > 0 && faltam % 3 == 0){

            comPontos += ".";
        }
    }

    std::string texto = "R$ " + comPontos + ",";

    if (resto < 10){

        texto += "0";
    }

    texto += std::to_string(resto);

    return texto;

}

std::string Formatador::limparCampoCsv(std::string texto){

    int total = texto.size();

    for (int i = 0; i < total; i++){

        if (texto[i] == ';' || texto[i] == '\n' || texto[i] == '\r'){

            texto[i] = ' ';
        }
    }

    return texto;

}

std::string Formatador::aparar(std::string texto){

    size_t inicio = texto.find_first_not_of(" \t\r\n");

    if (inicio == std::string::npos){

        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\r\n");

    return texto.substr(inicio, fim - inicio + 1);

}

#include "Data.h"
#include <ctime>

// Construtores

Data::Data(){

    this->dia = 1;
    this->mes = 1;
    this->ano = 2026;

}

Data::Data(int dia, int mes, int ano){

    this->dia = dia;
    this->mes = mes;
    this->ano = ano;

}

int Data::getDia() const{
    return dia;
}

int Data::getMes() const{
    return mes;
}

int Data::getAno() const{
    return ano;
}

bool Data::bissexto() const{

    return (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;

}

int Data::diasDoMes(int m) const{

    if (m == 2){

        if (bissexto()){
            return 29;
        }

        return 28;
    }

    if (m == 4 || m == 6 || m == 9 || m == 11){

        return 30;
    }

    return 31;

}

bool Data::valida() const{

    if (ano < 1 || mes < 1 || mes > 12){

        return false;
    }

    return dia >= 1 && dia <= diasDoMes(mes);

}

int Data::emDias() const{

    int anterior = ano - 1;

    // Dias de todos os anos anteriores

    int total = anterior * 365 + anterior / 4 - anterior / 100 + anterior / 400;

    for (int m = 1; m < mes; m++){

        total = total + diasDoMes(m);
    }

    total = total + dia;

    return total;

}

int Data::diasNoMes() const{

    return diasDoMes(mes);

}

Data Data::somarDias(int quantidade) const{

    Data resultado(dia, mes, ano);

    for (int i = 0; i < quantidade; i++){

        resultado.dia++;

        if (resultado.dia > resultado.diasDoMes(resultado.mes)){

            resultado.dia = 1;
            resultado.mes++;

            if (resultado.mes > 12){

                resultado.mes = 1;
                resultado.ano++;
            }
        }
    }

    return resultado;

}

Data Data::somarMeses(int quantidade) const{

    int indice = (ano * 12 + (mes - 1)) + quantidade; // Conta os meses desde o ano 0

    return Data(1, indice % 12 + 1, indice / 12);

}

Data Data::primeiroDiaDoMes() const{

    return Data(1, mes, ano);

}

Data Data::ultimoDiaDoMes() const{

    return Data(diasDoMes(mes), mes, ano);

}

std::string Data::formatar() const{

    std::string texto = "";

    if (dia < 10){
        texto += "0";
    }

    texto += std::to_string(dia) + "/";

    if (mes < 10){
        texto += "0";
    }

    texto += std::to_string(mes) + "/" + std::to_string(ano);

    return texto;

}

Data Data::hoje(){

    std::time_t agora = std::time(nullptr);
    std::tm* local = std::localtime(&agora);

    return Data(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);

}

Data Data::deTexto(std::string texto, bool& ok){

    ok = false;

    // Formato fixo: DD/MM/AAAA (10 caracteres)

    if (texto.size() != 10 || texto[2] != '/' || texto[5] != '/'){

        return Data();
    }

    for (int i = 0; i < 10; i++){

        if (i != 2 && i != 5 && (texto[i] < '0' || texto[i] > '9')){

            return Data();
        }
    }

    Data lida(std::stoi(texto.substr(0, 2)), std::stoi(texto.substr(3, 2)), std::stoi(texto.substr(6, 4)));

    ok = lida.valida();

    return lida;

}

#include "Data.h"
#include <iostream>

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

int Data::getDia(){
    return dia;
}

int Data::getMes(){
    return mes;
}

int Data::getAno(){
    return ano;
}

bool Data::bissexto(){

    return (ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0;

}

int Data::diasDoMes(int m){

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

bool Data::valida(){

    if (ano < 1 || mes < 1 || mes > 12){

        return false;
    }

    return dia >= 1 && dia <= diasDoMes(mes);

}

int Data::emDias(){

    int anterior = ano - 1;

    // Dias de todos os anos anteriores 

    int total = anterior * 365 + anterior / 4 - anterior / 100 + anterior / 400;

    for (int m = 1; m < mes; m++){

        total = total + diasDoMes(m);
    }

    total = total + dia;

    return total;

}

std::string Data::formatar(){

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

void Data::exibir(){

    if (dia < 10){
        std::cout << "0";
    }

    std::cout << dia << "/";

    if (mes < 10){
        std::cout << "0";
    }

    std::cout << mes << "/" << ano;

}

void Data::escrever(std::ofstream& arquivo){

    if (dia < 10){
        arquivo << "0";
    }

    arquivo << dia << "/";

    if (mes < 10){
        arquivo << "0";
    }

    arquivo << mes << "/" << ano;

}

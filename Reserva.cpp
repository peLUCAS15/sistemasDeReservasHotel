#include "Reserva.h"
#include <iostream>
#include <sstream>

// Construtor

Reserva::Reserva(int id, Atendente atendente, Cliente cliente, std::string localidade, Quarto quarto, Data dataCheckin, int numeroDiarias, DescontoStrategy* desconto) : atendente(atendente), cliente(cliente), quarto(quarto), dataCheckin(dataCheckin){

    this->id = id;
    this->localidade = localidade;
    this->numeroDiarias = numeroDiarias;
    this->desconto = desconto;

    valorSemDesconto = quarto.getValorDiaria() * numeroDiarias;
    valorDesconto = arredondar(desconto->calcularDesconto(valorSemDesconto)); // Cada desconto calcula do seu jeito
    valorTotal = valorSemDesconto - valorDesconto;
    valorEntrada = arredondar(valorTotal / 3);

    confirmada = false; // Começa pendente
    cancelada = false;

}

// Arredonda pra 2 casas (ex: 66.6666 -> 66.67)

double Reserva::arredondar(double valor){

    return (int)(valor * 100 + 0.5) / 100.0;

}

// Getters

int Reserva::getId(){
    return id;
}

Atendente Reserva::getAtendente(){
    return atendente;
}

Cliente Reserva::getCliente(){
    return cliente;
}

std::string Reserva::getLocalidade(){
    return localidade;
}

Quarto Reserva::getQuarto(){
    return quarto;
}

Data Reserva::getDataCheckin(){
    return dataCheckin;
}

int Reserva::getNumeroDiarias(){
    return numeroDiarias;
}

DescontoStrategy* Reserva::getDesconto(){
    return desconto;
}

double Reserva::getValorSemDesconto(){
    return valorSemDesconto;
}

double Reserva::getValorDesconto(){
    return valorDesconto;
}

double Reserva::getValorTotal(){
    return valorTotal;
}

double Reserva::getValorEntrada(){
    return valorEntrada;
}

bool Reserva::getConfirmada(){
    return confirmada;
}

bool Reserva::getCancelada(){
    return cancelada;
}

std::string Reserva::getStatus(){

    if (cancelada){

        return "Cancelada";
    }

    if (confirmada){

        return "Confirmada";
    }

    return "Pendente de confirmacao";

}

void Reserva::confirmar(){
    confirmada = true;
}

void Reserva::cancelar(){
    cancelada = true;
}

// Vê se essa reserva usa o mesmo quarto, no mesmo hotel, em algum dia do período

bool Reserva::ocupaQuarto(std::string localidade, std::string tipoQuarto, Data checkin, int diarias){

    if (this->localidade != localidade || quarto.getTipo() != tipoQuarto){

        return false;
    }

    int inicioEsta = dataCheckin.emDias();
    int fimEsta = inicioEsta + numeroDiarias;

    int inicioOutra = checkin.emDias();
    int fimOutra = inicioOutra + diarias;

    return inicioEsta < fimOutra && inicioOutra < fimEsta;

}

std::string Reserva::gerarResumo(){

    std::ostringstream texto;

    texto << "========================================================\n";
    texto << "                 RESUMO DA RESERVA #" << id << "\n";
    texto << "========================================================\n";
    texto << " Atendente:  " << atendente.getLogin() << "\n";
    texto << " Cliente:    " << cliente.getNome() << "\n";
    texto << " CPF:        " << cliente.getCpf() << "\n";
    texto << " Localidade: " << localidade << "\n";
    texto << " Quarto:     " << quarto.getTipo() << " (R$ " << quarto.getValorDiaria() << " a diaria)\n";
    texto << " Check-in:   " << dataCheckin.formatar() << "\n";
    texto << " Diarias:    " << numeroDiarias << "\n";
    texto << " Desconto:   " << desconto->getNome() << "\n";
    texto << "--------------------------------------------------------\n";
    texto << " Valor sem desconto: R$ " << valorSemDesconto << "\n";
    texto << " Desconto:           R$ " << valorDesconto << "\n";
    texto << " Valor total:        R$ " << valorTotal << "\n";
    texto << " Entrada (1/3):      R$ " << valorEntrada << "\n";
    texto << " Status:             " << getStatus() << "\n";
    texto << "========================================================";

    return texto.str();

}

void Reserva::exibirResumo(){

    std::cout << "\n========================================================" << std::endl;
    std::cout << "                 RESUMO DA RESERVA #" << id << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << " Atendente:  " << atendente.getLogin() << std::endl;
    std::cout << " Cliente:    " << cliente.getNome() << std::endl;
    std::cout << " CPF:        " << cliente.getCpf() << std::endl;
    std::cout << " Localidade: " << localidade << std::endl;
    std::cout << " Quarto:     " << quarto.getTipo() << " (R$ " << quarto.getValorDiaria() << " a diaria)" << std::endl;
    std::cout << " Check-in:   ";
    dataCheckin.exibir();
    std::cout << std::endl;
    std::cout << " Diarias:    " << numeroDiarias << std::endl;
    std::cout << " Desconto:   " << desconto->getNome() << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;
    std::cout << " Valor sem desconto: R$ " << valorSemDesconto << std::endl;
    std::cout << " Desconto:           R$ " << valorDesconto << std::endl;
    std::cout << " Valor total:        R$ " << valorTotal << std::endl;
    std::cout << " Entrada (1/3):      R$ " << valorEntrada << std::endl;
    std::cout << " Status:             " << getStatus() << std::endl;
    std::cout << "========================================================" << std::endl;

}

void Reserva::salvarNoArquivo(std::ofstream& arquivo){

    arquivo << "Reserva #" << id << std::endl;
    arquivo << "  Atendente:     " << atendente.getLogin() << std::endl;
    arquivo << "  Cliente:       " << cliente.getNome() << std::endl;
    arquivo << "  CPF:           " << cliente.getCpf() << std::endl;
    arquivo << "  Localidade:    " << localidade << std::endl;
    arquivo << "  Quarto:        " << quarto.getTipo() << " (R$ " << quarto.getValorDiaria() << " a diaria)" << std::endl;
    arquivo << "  Check-in:      ";
    dataCheckin.escrever(arquivo);
    arquivo << std::endl;
    arquivo << "  Diarias:       " << numeroDiarias << std::endl;
    arquivo << "  Desconto:      " << desconto->getNome() << std::endl;
    arquivo << "  Valor total:   R$ " << valorTotal << std::endl;
    arquivo << "  Entrada (1/3): R$ " << valorEntrada << std::endl;
    arquivo << "  Status:        " << getStatus() << std::endl;
    arquivo << "--------------------------------------------------------" << std::endl;

}

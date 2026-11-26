#include "Reserva.h"
#include "Formatador.h"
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

double Reserva::arredondar(double valor) const{

    return (long long)(valor * 100 + 0.5) / 100.0;

}

// Getters

int Reserva::getId() const{
    return id;
}

Atendente Reserva::getAtendente() const{
    return atendente;
}

Cliente Reserva::getCliente() const{
    return cliente;
}

std::string Reserva::getLocalidade() const{
    return localidade;
}

Quarto Reserva::getQuarto() const{
    return quarto;
}

Data Reserva::getDataCheckin() const{
    return dataCheckin;
}

Data Reserva::getDataCheckout() const{
    return dataCheckin.somarDias(numeroDiarias);
}

int Reserva::getNumeroDiarias() const{
    return numeroDiarias;
}

DescontoStrategy* Reserva::getDesconto() const{
    return desconto;
}

double Reserva::getValorSemDesconto() const{
    return valorSemDesconto;
}

double Reserva::getValorDesconto() const{
    return valorDesconto;
}

double Reserva::getValorTotal() const{
    return valorTotal;
}

double Reserva::getValorEntrada() const{
    return valorEntrada;
}

bool Reserva::getConfirmada() const{
    return confirmada;
}

bool Reserva::getCancelada() const{
    return cancelada;
}

bool Reserva::getPendente() const{
    return !confirmada && !cancelada;
}

std::string Reserva::getStatus() const{

    if (cancelada){

        return "Cancelada";
    }

    if (confirmada){

        return "Confirmada";
    }

    return "Pendente de confirmação";

}

void Reserva::confirmar(){
    confirmada = true;
}

void Reserva::cancelar(){
    cancelada = true;
}

// Vê se essa reserva usa o mesmo quarto, no mesmo hotel, em algum dia do período
// O dia do check-out não conta (o quarto fica livre pra quem entra nesse dia)

bool Reserva::ocupaQuarto(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    if (this->localidade != localidade || quarto.getTipo() != tipoQuarto){

        return false;
    }

    int inicioEsta = dataCheckin.emDias();
    int fimEsta = inicioEsta + numeroDiarias;

    int inicioOutra = checkin.emDias();
    int fimOutra = inicioOutra + diarias;

    return inicioEsta < fimOutra && inicioOutra < fimEsta;

}

std::string Reserva::gerarResumo() const{

    std::ostringstream texto;

    texto << "RESERVA #" << id << "\n";
    texto << "------------------------------------------------\n";
    texto << "Atendente:   " << atendente.getNome() << " (" << atendente.getLogin() << ")\n";
    texto << "Cliente:     " << cliente.getNome() << "\n";
    texto << "CPF:         " << cliente.getCpf() << "\n";
    texto << "Localidade:  " << localidade << "\n";
    texto << "Quarto:      " << quarto.getTipo() << " (" << Formatador::moeda(quarto.getValorDiaria()) << " a diária)\n";
    texto << "Check-in:    " << dataCheckin.formatar() << "\n";
    texto << "Check-out:   " << getDataCheckout().formatar() << "\n";
    texto << "Diárias:     " << numeroDiarias << "\n";
    texto << "Desconto:    " << desconto->getNome() << "\n";
    texto << "------------------------------------------------\n";
    texto << "Valor sem desconto:  " << Formatador::moeda(valorSemDesconto) << "\n";
    texto << "Desconto aplicado:   " << Formatador::moeda(valorDesconto) << "\n";
    texto << "Valor total:         " << Formatador::moeda(valorTotal) << "\n";
    texto << "Entrada (1/3):       " << Formatador::moeda(valorEntrada) << "\n";
    texto << "------------------------------------------------\n";
    texto << "Status:      " << getStatus();

    return texto.str();

}

std::string Reserva::gerarCabecalhoCsv(){

    return "id;atendente;cliente;cpf;localidade;quarto;checkin;checkout;diarias;desconto;valor_sem_desconto;valor_desconto;valor_total;entrada;status";

}

std::string Reserva::gerarLinhaCsv() const{

    std::ostringstream linha;

    linha << id << ";";
    linha << Formatador::limparCampoCsv(atendente.getLogin()) << ";";
    linha << Formatador::limparCampoCsv(cliente.getNome()) << ";";
    linha << cliente.getCpf() << ";";
    linha << localidade << ";";
    linha << quarto.getTipo() << ";";
    linha << dataCheckin.formatar() << ";";
    linha << getDataCheckout().formatar() << ";";
    linha << numeroDiarias << ";";
    linha << desconto->getNome() << ";";
    linha << Formatador::decimal(valorSemDesconto) << ";";
    linha << Formatador::decimal(valorDesconto) << ";";
    linha << Formatador::decimal(valorTotal) << ";";
    linha << Formatador::decimal(valorEntrada) << ";";
    linha << getStatus();

    return linha.str();

}

#include "ControladorReservas.h"
#include <iostream>
#include <fstream>
#include <sstream>

ControladorReservas* ControladorReservas::instancia = nullptr;

// Construtor

ControladorReservas::ControladorReservas(){

    proximoId = 1;

    localidades.push_back("Jericoacoara");
    localidades.push_back("Canoa Quebrada");
    localidades.push_back("Cumbuco");

    // Todos os hotéis têm a mesma estrutura (um quarto de cada tipo)

    quartos.push_back(Quarto("Solteiro", "Ideal para viajantes individuais", 200.0));
    quartos.push_back(Quarto("Duplo", "Duas camas separadas, para amigos ou colegas", 300.0));
    quartos.push_back(Quarto("Casal", "Uma cama de casal, ideal para casais ou familias pequenas", 350.0));
    quartos.push_back(Quarto("Triplo", "Tres camas (uma de casal + uma de solteiro ou tres solteiras)", 450.0));
    quartos.push_back(Quarto("Quadruplo", "Quatro camas (duas de casal ou quatro solteiras)", 550.0));

}

ControladorReservas* ControladorReservas::getInstancia(){

    if (instancia == nullptr){ // Só cria na primeira vez

        instancia = new ControladorReservas();
    }

    return instancia;

}

std::vector<std::string> ControladorReservas::getLocalidades(){
    return localidades;
}

std::vector<Quarto> ControladorReservas::getQuartos(){
    return quartos;
}

std::vector<Reserva> ControladorReservas::getReservas(){
    return reservas;
}

// Retorna a posição da reserva no vector (ou -1 se não achar)

int ControladorReservas::buscarReserva(int id){

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getId() == id){

            return i;
        }
    }

    return -1;

}

bool ControladorReservas::temReservaConfirmada(std::string localidade, std::string tipoQuarto, Data checkin, int diarias){

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (!reservas[i].getCancelada() && reservas[i].getConfirmada() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            return true;
        }
    }

    return false;

}

bool ControladorReservas::temReservaPendente(std::string localidade, std::string tipoQuarto, Data checkin, int diarias){

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (!reservas[i].getCancelada() && !reservas[i].getConfirmada() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            return true;
        }
    }

    return false;

}

// Só fica indisponível quando alguém já pagou (reserva confirmada)
bool ControladorReservas::verificarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias){

    return !temReservaConfirmada(localidade, tipoQuarto, checkin, diarias);

}

std::string ControladorReservas::consultarDisponibilidade(std::string localidade, Data checkin, int diarias){

    std::ostringstream resultado;

    resultado << "--- Disponibilidade em " << localidade << " a partir de " << checkin.formatar() << " (" << diarias << " diarias) ---\n";

    int total = quartos.size();

    for (int i = 0; i < total; i++){

        resultado << " " << quartos[i].getTipo() << " (R$ " << quartos[i].getValorDiaria() << "): ";

        if (!verificarDisponibilidade(localidade, quartos[i].getTipo(), checkin, diarias)){

            resultado << "OCUPADO\n";

        }else if (temReservaPendente(localidade, quartos[i].getTipo(), checkin, diarias)){

            resultado << "DISPONIVEL (tem reserva pendente, quem pagar primeiro fica)\n";

        }else{

            resultado << "DISPONIVEL\n";
        }
    }

    std::cout << "\n" << resultado.str();

    return resultado.str();

}

int ControladorReservas::realizarReserva(Atendente atendente, Cliente cliente, std::string localidade, Quarto quarto, Data checkin, int diarias, DescontoStrategy* desconto){

    if (!verificarDisponibilidade(localidade, quarto.getTipo(), checkin, diarias)){

        std::cout << "\n Quarto " << quarto.getTipo() << " indisponivel em " << localidade << " nesse periodo!" << std::endl;
        return -1;
    }

    if (temReservaPendente(localidade, quarto.getTipo(), checkin, diarias)){

        std::cout << "\n AVISO : ja existe reserva pendente pra esse quarto. Quem pagar a entrada primeiro fica com ele." << std::endl;
    }

    Reserva nova(proximoId, atendente, cliente, localidade, quarto, checkin, diarias, desconto);

    reservas.push_back(nova);
    proximoId++;

    nova.exibirResumo();

    return nova.getId();

}

std::string ControladorReservas::confirmarPagamento(int id){

    std::ostringstream resultado;

    int pos = buscarReserva(id);

    if (pos == -1){

        resultado << "Reserva #" << id << " nao encontrada!";
        std::cout << "\n " << resultado.str() << std::endl;
        return resultado.str();
    }

    if (reservas[pos].getCancelada()){

        resultado << "A reserva #" << id << " foi cancelada, outra pessoa pagou antes.";
        std::cout << "\n " << resultado.str() << std::endl;
        return resultado.str();
    }

    if (reservas[pos].getConfirmada()){

        resultado << "A reserva #" << id << " ja esta confirmada!";
        std::cout << "\n " << resultado.str() << std::endl;
        return resultado.str();
    }

    std::string localidade = reservas[pos].getLocalidade();
    std::string tipoQuarto = reservas[pos].getQuarto().getTipo();
    Data checkin = reservas[pos].getDataCheckin();
    int diarias = reservas[pos].getNumeroDiarias();

    reservas[pos].confirmar();

    resultado << "Entrada de R$ " << reservas[pos].getValorEntrada() << " paga! Reserva #" << id << " confirmada.\n";

    // Cancela as reservas pendentes do mesmo quarto que ninguém pagou

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (i != pos && !reservas[i].getCancelada() && !reservas[i].getConfirmada() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            reservas[i].cancelar();

            resultado << "AVISO : a reserva #" << reservas[i].getId() << " de " << reservas[i].getCliente().getNome() << " nao foi paga e foi CANCELADA, pois outra pessoa reservou e pagou!\n";
        }
    }

    std::cout << "\n " << resultado.str();
    reservas[pos].exibirResumo();

    resultado << "\n" << reservas[pos].gerarResumo();

    return resultado.str();

}

std::string ControladorReservas::listarReservas(){

    std::ostringstream resultado;
    int total = reservas.size();

    resultado << "* RESERVAS *\n";

    if (total == 0){

        resultado << "Nenhuma reserva feita ainda.\n";
        std::cout << "\n " << resultado.str();
        return resultado.str();
    }

    for (int i = 0; i < total; i++){

        resultado << " #" << reservas[i].getId() << " | " << reservas[i].getLocalidade() << " | " << reservas[i].getQuarto().getTipo() << " | " << reservas[i].getDataCheckin().formatar() << " | " << reservas[i].getNumeroDiarias() << " diarias | " << reservas[i].getCliente().getNome() << " | " << reservas[i].getStatus() << "\n";
    }

    std::cout << "\n " << resultado.str();

    return resultado.str();

}

bool ControladorReservas::gerarArquivo(std::string nomeArquivo){

    std::vector<Reserva> ordenadas = reservas;
    int total = ordenadas.size();

    // Bubble sort (Usado em ED2) pela data de check-in (mais próxima primeiro)

    for (int i = 0; i < total - 1; i++){

        for (int j = 0; j < total - 1 - i; j++){

            if (ordenadas[j].getDataCheckin().emDias() > ordenadas[j + 1].getDataCheckin().emDias()){

                Reserva aux = ordenadas[j];
                ordenadas[j] = ordenadas[j + 1];
                ordenadas[j + 1] = aux;
            }
        }
    }

    std::ofstream arquivo;
    arquivo.open(nomeArquivo);

    if (!arquivo.is_open()){

        std::cout << "\n ---> Erro ao criar o arquivo " << nomeArquivo << std::endl;
        return false;
    }

    arquivo << "========================================================" << std::endl;
    arquivo << "        REDE DE HOTEIS PARADISE - RESERVAS" << std::endl;
    arquivo << "        (Ordem pela data de check-in)" << std::endl;
    arquivo << "========================================================" << std::endl;

    if (total == 0){

        arquivo << "Nenhuma reserva realizada." << std::endl;
    }

    for (int i = 0; i < total; i++){

        ordenadas[i].salvarNoArquivo(arquivo);
    }

    arquivo.close();

    std::cout << "\n ---> Arquivo " << nomeArquivo << " gerado com " << total << " reserva(s)." << std::endl;

    return true;

}

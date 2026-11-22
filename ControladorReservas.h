#ifndef CONTROLADORRESERVAS_H
#define CONTROLADORRESERVAS_H

#include <string>
#include <vector>
#include "Atendente.h"
#include "Cliente.h"
#include "Quarto.h"
#include "Data.h"
#include "DescontoStrategy.h"
#include "Reserva.h"

// Padrão Singleton 

class ControladorReservas{

    private:

        static ControladorReservas* instancia; // Instância única (compartilhada com todos)

        std::vector<std::string> localidades;
        std::vector<Quarto> quartos;
        std::vector<Reserva> reservas;
        int proximoId;

        ControladorReservas(); // Construtor privado

        bool temReservaConfirmada(std::string localidade, std::string tipoQuarto, Data checkin, int diarias);

    public:

        static ControladorReservas* getInstancia();

        // Getters
        
        std::vector<std::string> getLocalidades();
        std::vector<Quarto> getQuartos();
        std::vector<Reserva> getReservas();

        int buscarReserva(int id);

        bool temReservaPendente(std::string localidade, std::string tipoQuarto, Data checkin, int diarias);

        bool verificarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias);

        std::string consultarDisponibilidade(std::string localidade, Data checkin, int diarias);

        int realizarReserva(Atendente atendente, Cliente cliente, std::string localidade, Quarto quarto, Data checkin, int diarias, DescontoStrategy* desconto);

        std::string confirmarPagamento(int id);

        std::string listarReservas();

        bool gerarArquivo(std::string nomeArquivo);

};

#endif

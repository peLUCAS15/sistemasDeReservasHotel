#ifndef RESERVA_H
#define RESERVA_H

#include <string>
#include "Atendente.h"
#include "Cliente.h"
#include "Quarto.h"
#include "Data.h"
#include "DescontoStrategy.h"

class Reserva{

    private:

        int id;
        Atendente atendente;
        Cliente cliente;
        std::string localidade;
        Quarto quarto;
        Data dataCheckin;
        int numeroDiarias;
        DescontoStrategy* desconto; // Ponteiro pra classe base (Strategy)

        double valorSemDesconto;
        double valorDesconto;
        double valorTotal;
        double valorEntrada;

        bool confirmada; // Só fica true depois de pagar a entrada
        bool cancelada;

        double arredondar(double valor) const;

    public:

        Reserva(int id, Atendente atendente, Cliente cliente, std::string localidade, Quarto quarto, Data dataCheckin, int numeroDiarias, DescontoStrategy* desconto);

        // Getters

        int getId() const;
        Atendente getAtendente() const;
        Cliente getCliente() const;
        std::string getLocalidade() const;
        Quarto getQuarto() const;
        Data getDataCheckin() const;
        Data getDataCheckout() const; // Check-in + número de diárias
        int getNumeroDiarias() const;
        DescontoStrategy* getDesconto() const;
        double getValorSemDesconto() const;
        double getValorDesconto() const;
        double getValorTotal() const;
        double getValorEntrada() const;
        bool getConfirmada() const;
        bool getCancelada() const;
        bool getPendente() const;
        std::string getStatus() const;

        void confirmar();
        void cancelar();

        bool ocupaQuarto(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        std::string gerarResumo() const; // Resumo completo da reserva para mostrar na interface

        std::string gerarLinhaCsv() const; // Uma linha do arquivo reservas.csv

        static std::string gerarCabecalhoCsv();

};

#endif

#ifndef RESERVA_H
#define RESERVA_H

#include <string>
#include <fstream>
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

        double arredondar(double valor);

    public:

        Reserva(int id, Atendente atendente, Cliente cliente, std::string localidade, Quarto quarto, Data dataCheckin, int numeroDiarias, DescontoStrategy* desconto);

        // Getters
        
        int getId();
        Atendente getAtendente();
        Cliente getCliente();
        std::string getLocalidade();
        Quarto getQuarto();
        Data getDataCheckin();
        int getNumeroDiarias();
        DescontoStrategy* getDesconto();
        double getValorSemDesconto();
        double getValorDesconto();
        double getValorTotal();
        double getValorEntrada();
        bool getConfirmada();
        bool getCancelada();
        std::string getStatus();

        void confirmar();
        void cancelar();

        bool ocupaQuarto(std::string localidade, std::string tipoQuarto, Data checkin, int diarias);

        std::string gerarResumo(); // Retorna o resumo como string para exibir na interface gráfica

        void exibirResumo();

        void salvarNoArquivo(std::ofstream& arquivo);

};

#endif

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
#include "RepositorioClientes.h"
#include "ObservadorReservas.h"

// Situação de um quarto em um período

enum class SituacaoQuarto{

    Disponivel,
    DisponivelComPendencia, // Livre, mas já existe reserva pendente (quem pagar primeiro fica)
    Ocupado // Existe reserva confirmada em alguma diária

};

// O que aconteceu quando um pagamento foi registrado

class ResultadoPagamento{

    private:

        int idConfirmada;
        std::vector<std::string> avisos; // Um aviso para cada reserva pendente que foi cancelada

    public:

        ResultadoPagamento(int idConfirmada, std::vector<std::string> avisos);

        int getIdConfirmada() const;
        std::vector<std::string> getAvisos() const;
        bool temAvisos() const;

};

// Padrão Singleton
// Existe uma única instância do controlador. Todas as telas pegam ela por getInstancia(),
// então a disponibilidade e as reservas são as mesmas em qualquer lugar do sistema.

class ControladorReservas{

    private:

        static ControladorReservas* instancia; // Instância única (compartilhada com todos)

        std::vector<std::string> localidades;
        std::vector<Quarto> quartos;
        std::vector<DescontoStrategy*> descontos; // Estratégias de desconto (Strategy)
        std::vector<Reserva> reservas;
        std::vector<ObservadorReservas*> observadores; // Observer
        RepositorioClientes repositorioClientes;
        std::string arquivoReservas;
        int proximoId;
        bool ultimaGravacaoOk; // false se o último salvamento do reservas.csv falhou

        ControladorReservas(); // Construtor privado

        ControladorReservas(const ControladorReservas&) = delete; // Impede criar cópias
        ControladorReservas& operator=(const ControladorReservas&) = delete;

        ~ControladorReservas();

        int buscarIndice(int id) const;

        void validarLocalidade(std::string localidade) const;

        void validarPeriodo(Data checkin, int diarias) const;

        const Reserva* buscarConflitoConfirmado(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        int contarPendentesConflitantes(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        void notificarObservadores();

        void carregarReservas();

    public:

        static ControladorReservas* getInstancia();

        static void destruirInstancia(); // Chamada no final do programa

        // Getters

        std::vector<std::string> getLocalidades() const;
        std::vector<Quarto> getQuartos() const;
        std::vector<DescontoStrategy*> getDescontos() const;
        std::vector<Reserva> getReservas() const;
        std::vector<Reserva> getReservasOrdenadas() const; // Da data de check-in mais próxima para a mais distante

        Reserva getReserva(int id) const;
        Quarto buscarQuarto(std::string tipo) const;

        // Período em que o sistema aceita reservas: de hoje até o fim do mês daqui a 12 meses

        Data getInicioPeriodo() const;
        Data getFimPeriodo() const;

        // Disponibilidade

        SituacaoQuarto verificarSituacao(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        bool verificarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        std::string consultarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const;

        // Reservas

        Reserva simularReserva(Atendente atendente, std::string localidade, std::string tipoQuarto, Data checkin, int diarias, DescontoStrategy* desconto) const; // Só calcula os valores, não registra

        int realizarReserva(Atendente atendente, std::string nomeCliente, std::string cpfCliente, std::string localidade, std::string tipoQuarto, Data checkin, int diarias, DescontoStrategy* desconto);

        std::vector<int> getPendentesConflitantes(int id) const; // Reservas pendentes que seriam canceladas se a reserva "id" fosse paga

        ResultadoPagamento confirmarPagamento(int id);

        int contarConfirmadas() const;
        int contarPendentes() const;
        int contarCanceladas() const;

        // Clientes

        bool buscarCliente(std::string cpf, Cliente& encontrado) const;

        // Observer

        void adicionarObservador(ObservadorReservas* observador);
        void removerObservador(ObservadorReservas* observador);

        // Arquivos

        bool gerarArquivo(); // Reescreve o reservas.csv inteiro, ordenado por check-in (nunca duplica)

        std::string getArquivoReservas() const;

        bool getUltimaGravacaoOk() const;

};

#endif

#include "ControladorReservas.h"
#include "CadastroAtendentes.h"
#include "Excecoes.h"
#include "Formatador.h"
#include <fstream>
#include <sstream>
#include <cstdio>

// Resultado do pagamento

ResultadoPagamento::ResultadoPagamento(int idConfirmada, std::vector<std::string> avisos){

    this->idConfirmada = idConfirmada;
    this->avisos = avisos;

}

int ResultadoPagamento::getIdConfirmada() const{
    return idConfirmada;
}

std::vector<std::string> ResultadoPagamento::getAvisos() const{
    return avisos;
}

bool ResultadoPagamento::temAvisos() const{
    return !avisos.empty();
}

// Controlador (Singleton)

ControladorReservas* ControladorReservas::instancia = nullptr;

// Construtor

ControladorReservas::ControladorReservas() : repositorioClientes("clientes.csv"), arquivoReservas("reservas.csv"){

    proximoId = 1;
    ultimaGravacaoOk = true;

    localidades.push_back("Jericoacoara");
    localidades.push_back("Canoa Quebrada");
    localidades.push_back("Cumbuco");

    // Todos os hotéis têm a mesma estrutura (um quarto de cada tipo)

    quartos.push_back(Quarto("Solteiro", "Ideal para viajantes individuais", 200.0));
    quartos.push_back(Quarto("Duplo", "Duas camas separadas, para amigos ou colegas", 300.0));
    quartos.push_back(Quarto("Casal", "Uma cama de casal, ideal para casais ou famílias pequenas", 350.0));
    quartos.push_back(Quarto("Triplo", "Três camas (uma de casal e uma de solteiro, ou três de solteiro)", 450.0));
    quartos.push_back(Quarto("Quádruplo", "Quatro camas (duas de casal ou quatro de solteiro)", 550.0));

    // Políticas de desconto (Strategy). Para criar uma nova é só cadastrar aqui

    descontos.push_back(new SemDesconto());
    descontos.push_back(new DescontoVIP());
    descontos.push_back(new DescontoBaixaTemporada());
    descontos.push_back(new DescontoFeriado());

    // Se já existirem arquivos de uma execução anterior, carrega

    repositorioClientes.carregar();
    carregarReservas();

}

ControladorReservas::~ControladorReservas(){

    int total = descontos.size();

    for (int i = 0; i < total; i++){

        delete descontos[i];
    }

}

ControladorReservas* ControladorReservas::getInstancia(){

    if (instancia == nullptr){ // Só cria na primeira vez

        instancia = new ControladorReservas();
    }

    return instancia;

}

void ControladorReservas::destruirInstancia(){

    delete instancia;
    instancia = nullptr;

}

// Getters

std::vector<std::string> ControladorReservas::getLocalidades() const{
    return localidades;
}

std::vector<Quarto> ControladorReservas::getQuartos() const{
    return quartos;
}

std::vector<DescontoStrategy*> ControladorReservas::getDescontos() const{
    return descontos;
}

std::vector<Reserva> ControladorReservas::getReservas() const{
    return reservas;
}

std::string ControladorReservas::getArquivoReservas() const{
    return arquivoReservas;
}

bool ControladorReservas::getUltimaGravacaoOk() const{
    return ultimaGravacaoOk;
}

// Insertion sort (estável) pela data de check-in (mais próxima primeiro). Se a data for igual, fica a mais antiga primeiro

std::vector<Reserva> ControladorReservas::getReservasOrdenadas() const{

    std::vector<Reserva> ordenadas = reservas;
    int total = ordenadas.size();

    for (int i = 1; i < total; i++){

        Reserva atual = ordenadas[i];
        int j = i - 1;

        while (j >= 0 && ordenadas[j].getDataCheckin().emDias() > atual.getDataCheckin().emDias()){

            ordenadas[j + 1] = ordenadas[j];
            j--;
        }

        ordenadas[j + 1] = atual;
    }

    return ordenadas;

}

// Retorna a posição da reserva no vector (ou -1 se não achar)

int ControladorReservas::buscarIndice(int id) const{

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getId() == id){

            return i;
        }
    }

    return -1;

}

Reserva ControladorReservas::getReserva(int id) const{

    int pos = buscarIndice(id);

    if (pos == -1){

        throw ErroValidacao("Reserva #" + std::to_string(id) + " não encontrada.");
    }

    return reservas[pos];

}

Quarto ControladorReservas::buscarQuarto(std::string tipo) const{

    int total = quartos.size();

    for (int i = 0; i < total; i++){

        if (quartos[i].getTipo() == tipo){

            return quartos[i];
        }
    }

    throw ErroValidacao("Tipo de quarto inválido: " + tipo + ".");

}

// Período de reservas: de hoje (datas que já passaram não valem) até o último dia do mês daqui a 12 meses

Data ControladorReservas::getInicioPeriodo() const{

    return Data::hoje();

}

Data ControladorReservas::getFimPeriodo() const{

    return Data::hoje().somarMeses(12).ultimoDiaDoMes();

}

// Validações

void ControladorReservas::validarLocalidade(std::string localidade) const{

    int total = localidades.size();

    for (int i = 0; i < total; i++){

        if (localidades[i] == localidade){

            return;
        }
    }

    throw ErroValidacao("Localidade inválida: " + localidade + ".");

}

void ControladorReservas::validarPeriodo(Data checkin, int diarias) const{

    if (!checkin.valida()){

        throw ErroValidacao("Data de check-in inválida. Use o formato DD/MM/AAAA.");
    }

    Data inicio = getInicioPeriodo();
    Data fim = getFimPeriodo();

    if (checkin.emDias() < inicio.emDias() || checkin.emDias() > fim.emDias()){

        throw ErroValidacao("Check-in fora do período de reservas. Escolha uma data de " + inicio.formatar() + " (hoje) até " + fim.formatar() + ".");
    }

    if (diarias < 1 || diarias > 30){

        throw ErroValidacao("O número de diárias deve estar entre 1 e 30.");
    }

}

// Disponibilidade

// Procura uma reserva CONFIRMADA que use o mesmo quarto em qualquer diária do período (só essas bloqueiam o quarto)

const Reserva* ControladorReservas::buscarConflitoConfirmado(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getConfirmada() && !reservas[i].getCancelada() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            return &reservas[i];
        }
    }

    return nullptr;

}

int ControladorReservas::contarPendentesConflitantes(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    int quantidade = 0;
    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getPendente() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            quantidade++;
        }
    }

    return quantidade;

}

SituacaoQuarto ControladorReservas::verificarSituacao(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    if (buscarConflitoConfirmado(localidade, tipoQuarto, checkin, diarias) != nullptr){

        return SituacaoQuarto::Ocupado;
    }

    if (contarPendentesConflitantes(localidade, tipoQuarto, checkin, diarias) > 0){

        return SituacaoQuarto::DisponivelComPendencia;
    }

    return SituacaoQuarto::Disponivel;

}

bool ControladorReservas::verificarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    return verificarSituacao(localidade, tipoQuarto, checkin, diarias) != SituacaoQuarto::Ocupado;

}

std::string ControladorReservas::consultarDisponibilidade(std::string localidade, std::string tipoQuarto, Data checkin, int diarias) const{

    validarLocalidade(localidade);
    buscarQuarto(tipoQuarto); // Só pra validar o tipo
    validarPeriodo(checkin, diarias);

    std::string periodo = checkin.formatar() + " a " + checkin.somarDias(diarias).formatar() + " (" + std::to_string(diarias) + (diarias == 1 ? " diária)" : " diárias)");

    const Reserva* conflito = buscarConflitoConfirmado(localidade, tipoQuarto, checkin, diarias);

    if (conflito != nullptr){

        return "Quarto " + tipoQuarto + " INDISPONÍVEL em " + localidade + " no período " + periodo + ". Já existe a reserva confirmada #" + std::to_string(conflito->getId()) + " de " + conflito->getDataCheckin().formatar() + " a " + conflito->getDataCheckout().formatar() + ".";
    }

    int pendentes = contarPendentesConflitantes(localidade, tipoQuarto, checkin, diarias);

    if (pendentes > 0){

        return "Quarto " + tipoQuarto + " DISPONÍVEL em " + localidade + " no período " + periodo + ", mas há " + std::to_string(pendentes) + (pendentes == 1 ? " reserva pendente" : " reservas pendentes") + " para o mesmo período. Quem pagar a entrada primeiro fica com o quarto.";
    }

    return "Quarto " + tipoQuarto + " DISPONÍVEL em " + localidade + " para todo o período " + periodo + ".";

}

// Reservas

Reserva ControladorReservas::simularReserva(Atendente atendente, std::string localidade, std::string tipoQuarto, Data checkin, int diarias, DescontoStrategy* desconto) const{

    Quarto quarto = buscarQuarto(tipoQuarto);

    return Reserva(0, atendente, Cliente("Simulação", ""), localidade, quarto, checkin, diarias, desconto);

}

int ControladorReservas::realizarReserva(Atendente atendente, std::string nomeCliente, std::string cpfCliente, std::string localidade, std::string tipoQuarto, Data checkin, int diarias, DescontoStrategy* desconto){

    validarLocalidade(localidade);

    Quarto quarto = buscarQuarto(tipoQuarto);

    if (desconto == nullptr){

        throw ErroValidacao("Selecione uma política de desconto.");
    }

    validarPeriodo(checkin, diarias);

    nomeCliente = Formatador::aparar(nomeCliente);
    cpfCliente = Formatador::aparar(cpfCliente);

    if (nomeCliente.empty()){

        throw ErroValidacao("O nome do cliente é obrigatório.");
    }

    if (!Cliente::nomeValido(nomeCliente)){

        throw ErroValidacao("Informe o nome completo do cliente (nome e sobrenome, somente letras).");
    }

    if (cpfCliente.empty()){

        throw ErroValidacao("O CPF do cliente é obrigatório.");
    }

    if (!Cliente::cpfValido(cpfCliente)){

        throw ErroValidacao("CPF inválido. Confira os 11 dígitos informados.");
    }

    const Reserva* conflito = buscarConflitoConfirmado(localidade, tipoQuarto, checkin, diarias);

    if (conflito != nullptr){

        throw QuartoIndisponivel("Quarto " + tipoQuarto + " indisponível em " + localidade + " no período solicitado (" + checkin.formatar() + " a " + checkin.somarDias(diarias).formatar() + "). Já existe a reserva confirmada #" + std::to_string(conflito->getId()) + " de " + conflito->getDataCheckin().formatar() + " a " + conflito->getDataCheckout().formatar() + ".");
    }

    Cliente cliente(nomeCliente, Cliente::formatarCpf(cpfCliente));

    repositorioClientes.cadastrar(cliente);
    repositorioClientes.salvar();

    Reserva nova(proximoId, atendente, cliente, localidade, quarto, checkin, diarias, desconto);

    reservas.push_back(nova);
    proximoId++;

    ultimaGravacaoOk = gerarArquivo();
    notificarObservadores();

    return nova.getId();

}

std::vector<int> ControladorReservas::getPendentesConflitantes(int id) const{

    std::vector<int> ids;
    int pos = buscarIndice(id);

    if (pos == -1){

        return ids;
    }

    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (i != pos && reservas[i].getPendente() && reservas[i].ocupaQuarto(reservas[pos].getLocalidade(), reservas[pos].getQuarto().getTipo(), reservas[pos].getDataCheckin(), reservas[pos].getNumeroDiarias())){

            ids.push_back(reservas[i].getId());
        }
    }

    return ids;

}

ResultadoPagamento ControladorReservas::confirmarPagamento(int id){

    int pos = buscarIndice(id);

    if (pos == -1){

        throw ErroValidacao("Reserva #" + std::to_string(id) + " não encontrada.");
    }

    if (reservas[pos].getCancelada()){

        throw ErroValidacao("A reserva #" + std::to_string(id) + " foi cancelada (outra reserva do mesmo quarto foi paga antes) e não pode ser confirmada.");
    }

    if (reservas[pos].getConfirmada()){

        throw ErroValidacao("A reserva #" + std::to_string(id) + " já está confirmada.");
    }

    std::string localidade = reservas[pos].getLocalidade();
    std::string tipoQuarto = reservas[pos].getQuarto().getTipo();
    Data checkin = reservas[pos].getDataCheckin();
    int diarias = reservas[pos].getNumeroDiarias();

    if (buscarConflitoConfirmado(localidade, tipoQuarto, checkin, diarias) != nullptr){

        throw QuartoIndisponivel("O quarto dessa reserva já foi ocupado por outra reserva confirmada.");
    }

    reservas[pos].confirmar();

    // Cancela as reservas pendentes do mesmo quarto e período que ninguém pagou

    std::vector<std::string> avisos;
    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (i != pos && reservas[i].getPendente() && reservas[i].ocupaQuarto(localidade, tipoQuarto, checkin, diarias)){

            reservas[i].cancelar();

            avisos.push_back("A reserva #" + std::to_string(reservas[i].getId()) + " de " + reservas[i].getCliente().getNome() + " (check-in " + reservas[i].getDataCheckin().formatar() + ") estava pendente e foi CANCELADA, pois a reserva #" + std::to_string(id) + " foi paga e confirmada para o mesmo quarto e período.");
        }
    }

    ultimaGravacaoOk = gerarArquivo();
    notificarObservadores();

    return ResultadoPagamento(id, avisos);

}

int ControladorReservas::contarConfirmadas() const{

    int quantidade = 0;
    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getConfirmada() && !reservas[i].getCancelada()){

            quantidade++;
        }
    }

    return quantidade;

}

int ControladorReservas::contarPendentes() const{

    int quantidade = 0;
    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getPendente()){

            quantidade++;
        }
    }

    return quantidade;

}

int ControladorReservas::contarCanceladas() const{

    int quantidade = 0;
    int total = reservas.size();

    for (int i = 0; i < total; i++){

        if (reservas[i].getCancelada()){

            quantidade++;
        }
    }

    return quantidade;

}

bool ControladorReservas::buscarCliente(std::string cpf, Cliente& encontrado) const{

    return repositorioClientes.buscar(cpf, encontrado);

}

// Observer

void ControladorReservas::adicionarObservador(ObservadorReservas* observador){

    observadores.push_back(observador);

}

void ControladorReservas::removerObservador(ObservadorReservas* observador){

    int total = observadores.size();

    for (int i = 0; i < total; i++){

        if (observadores[i] == observador){

            observadores.erase(observadores.begin() + i);
            return;
        }
    }

}

void ControladorReservas::notificarObservadores(){

    std::vector<ObservadorReservas*> copia = observadores; // Cópia: uma tela pode se remover durante o aviso
    int total = copia.size();

    for (int i = 0; i < total; i++){

        copia[i]->reservasAlteradas();
    }

}

// Arquivos

// Grava num arquivo temporário e só depois troca pelo definitivo. Como o arquivo é refeito por inteiro
// a partir das reservas em memória, nunca perde nem duplica registro.

bool ControladorReservas::gerarArquivo(){

    std::vector<Reserva> ordenadas = getReservasOrdenadas();
    std::string temporario = arquivoReservas + ".tmp";

    std::ofstream arquivo(temporario);

    if (!arquivo.is_open()){

        return false;
    }

    arquivo << "\xEF\xBB\xBF"; // BOM: o Excel abre os acentos certinho
    arquivo << Reserva::gerarCabecalhoCsv() << "\n";

    int total = ordenadas.size();

    for (int i = 0; i < total; i++){

        arquivo << ordenadas[i].gerarLinhaCsv() << "\n";
    }

    arquivo.close();

    if (arquivo.fail()){

        return false;
    }

    std::remove(arquivoReservas.c_str());

    return std::rename(temporario.c_str(), arquivoReservas.c_str()) == 0;

}

// Lê o reservas.csv da execução anterior

void ControladorReservas::carregarReservas(){

    std::ifstream arquivo(arquivoReservas);

    if (!arquivo.is_open()){

        return; // Primeira execução: ainda não existe arquivo
    }

    CadastroAtendentes cadastro;
    std::string linha;
    bool primeira = true;
    int ignoradas = 0; // Linhas que não deu pra ler

    while (std::getline(arquivo, linha)){

        if (primeira){ // Cabeçalho

            primeira = false;
            continue;
        }

        if (!linha.empty() && linha[linha.size() - 1] == '\r'){

            linha.erase(linha.size() - 1);
        }

        // Separa os campos pelo ';'

        std::vector<std::string> campos;
        std::stringstream leitor(linha);
        std::string campo;

        while (std::getline(leitor, campo, ';')){

            campos.push_back(campo);
        }

        if (campos.size() < 15){

            ignoradas++;
            continue; // Linha quebrada, ignora
        }

        try{

            int id = std::stoi(campos[0]);
            int diarias = std::stoi(campos[8]);

            bool dataOk = false;
            Data checkin = Data::deTexto(campos[6], dataOk);

            if (!dataOk || diarias < 1){

                ignoradas++;
                continue;
            }

            Atendente atendente;

            if (!cadastro.buscarPorLogin(campos[1], atendente)){

                atendente = Atendente(campos[1], "", campos[1]);
            }

            DescontoStrategy* desconto = descontos[0];

            for (int i = 0; i < (int)descontos.size(); i++){

                if (descontos[i]->getNome() == campos[9]){

                    desconto = descontos[i];
                }
            }

            Reserva lida(id, atendente, Cliente(campos[2], campos[3]), campos[4], buscarQuarto(campos[5]), checkin, diarias, desconto);

            if (campos[14] == "Confirmada"){

                lida.confirmar();

            }else if (campos[14] == "Cancelada"){

                lida.cancelar();
            }

            reservas.push_back(lida);

            if (id >= proximoId){

                proximoId = id + 1;
            }

        }catch (const std::exception&){

            ignoradas++;
            continue; // Linha com número ou quarto inválido, ignora
        }
    }

    arquivo.close();

    // Como o arquivo é reescrito por inteiro, guarda uma cópia do original para não perder as linhas quebradas

    if (ignoradas > 0){

        std::ifstream origem(arquivoReservas, std::ios::binary);
        std::ofstream copia(arquivoReservas + ".bak", std::ios::binary);

        copia << origem.rdbuf();
    }

}

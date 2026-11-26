#include "RepositorioClientes.h"
#include "Formatador.h"
#include <fstream>
#include <cstdio>

// Construtor

RepositorioClientes::RepositorioClientes(std::string nomeArquivo){

    this->nomeArquivo = nomeArquivo;

}

std::vector<Cliente> RepositorioClientes::getClientes() const{
    return clientes;
}

int RepositorioClientes::buscarPosicao(std::string cpf) const{

    std::string procurado = Cliente::apenasDigitos(cpf);
    int total = clientes.size();

    for (int i = 0; i < total; i++){

        if (Cliente::apenasDigitos(clientes[i].getCpf()) == procurado){

            return i;
        }
    }

    return -1;

}

bool RepositorioClientes::buscar(std::string cpf, Cliente& encontrado) const{

    int pos = buscarPosicao(cpf);

    if (pos == -1){

        return false;
    }

    encontrado = clientes[pos];

    return true;

}

void RepositorioClientes::cadastrar(Cliente cliente){

    int pos = buscarPosicao(cliente.getCpf());

    if (pos == -1){

        clientes.push_back(cliente);

    }else{

        clientes[pos] = cliente;
    }

}

void RepositorioClientes::carregar(){

    clientes.clear();

    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open()){

        return; // Primeira execução: ainda não existe arquivo
    }

    std::string linha;
    bool primeira = true;

    while (std::getline(arquivo, linha)){

        if (primeira){ // Pula o cabeçalho (e o BOM do UTF-8, se tiver)

            primeira = false;
            continue;
        }

        if (!linha.empty() && linha[linha.size() - 1] == '\r'){

            linha.erase(linha.size() - 1);
        }

        size_t separador = linha.find(';');

        if (separador == std::string::npos){

            continue; // Linha quebrada, ignora
        }

        std::string cpf = linha.substr(0, separador);
        std::string nome = linha.substr(separador + 1);

        if (Cliente::cpfValido(cpf) && !nome.empty()){

            cadastrar(Cliente(nome, Cliente::formatarCpf(cpf)));
        }
    }

}

// Grava num arquivo temporário e só depois troca pelo definitivo (se der erro no meio, o arquivo antigo continua inteiro)

bool RepositorioClientes::salvar() const{

    std::string temporario = nomeArquivo + ".tmp";

    std::ofstream arquivo(temporario);

    if (!arquivo.is_open()){

        return false;
    }

    arquivo << "\xEF\xBB\xBF"; // BOM: o Excel abre os acentos certinho
    arquivo << "cpf;nome\n";

    int total = clientes.size();

    for (int i = 0; i < total; i++){

        arquivo << clientes[i].getCpf() << ";" << Formatador::limparCampoCsv(clientes[i].getNome()) << "\n";
    }

    arquivo.close();

    if (arquivo.fail()){

        return false;
    }

    std::remove(nomeArquivo.c_str());

    return std::rename(temporario.c_str(), nomeArquivo.c_str()) == 0;

}

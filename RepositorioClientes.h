#ifndef REPOSITORIOCLIENTES_H
#define REPOSITORIOCLIENTES_H

#include <string>
#include <vector>
#include "Cliente.h"

// Cadastro de clientes guardado em arquivo (clientes.csv)

class RepositorioClientes{

    private:

        std::string nomeArquivo;
        std::vector<Cliente> clientes;

        int buscarPosicao(std::string cpf) const;

    public:

        RepositorioClientes(std::string nomeArquivo);

        std::vector<Cliente> getClientes() const;

        bool buscar(std::string cpf, Cliente& encontrado) const;

        void cadastrar(Cliente cliente); // Se o CPF já existe, só atualiza o nome (não duplica)

        void carregar();

        bool salvar() const;

};

#endif

#ifndef EXCECOES_H
#define EXCECOES_H

#include <stdexcept>
#include <string>

// Exceções do sistema. A interface só captura (catch) e mostra a mensagem em uma caixa de aviso.

// Dado inválido: data fora do período, CPF errado, campo vazio, reserva que não existe...

class ErroValidacao : public std::runtime_error{

    public:

        ErroValidacao(const std::string& mensagem) : std::runtime_error(mensagem) {}

};

// O quarto já está ocupado (reserva confirmada) em alguma diária do período

class QuartoIndisponivel : public std::runtime_error{

    public:

        QuartoIndisponivel(const std::string& mensagem) : std::runtime_error(mensagem) {}

};

#endif

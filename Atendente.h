#ifndef ATENDENTE_H
#define ATENDENTE_H

#include <string>

class Atendente{

    private:

        std::string login;
        std::string senha;

    public:

        Atendente();
        Atendente(std::string login, std::string senha);

        std::string getLogin();

        bool autenticar(std::string login, std::string senha);

};

#endif

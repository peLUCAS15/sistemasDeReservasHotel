#ifndef FORMATADOR_H
#define FORMATADOR_H

#include <string>

// Só métodos static: formata valores do mesmo jeito na tela, no resumo e no arquivo

class Formatador{

    public:

        static std::string decimal(double valor); // 1260 -> "1260,00" (usado no .csv)

        static std::string moeda(double valor); // 1260 -> "R$ 1.260,00"

        static std::string aparar(std::string texto); // Tira os espaços do começo e do fim

        static std::string limparCampoCsv(std::string texto); // Tira ';' e quebra de linha pra não bagunçar o arquivo

};

#endif

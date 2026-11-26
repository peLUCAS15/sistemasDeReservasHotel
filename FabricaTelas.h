#ifndef FABRICATELAS_H
#define FABRICATELAS_H

#include <QDialog>
#include "Atendente.h"

// Padrão Factory Method
// A tela principal só conhece a classe abstrata FabricaTela. Cada fábrica filha decide
// qual janela criar. Para ter uma tela nova é só criar outra fábrica, sem mexer na tela principal.

class FabricaTela{

    public:

        virtual ~FabricaTela() {}

        virtual QDialog* criarTela(const Atendente& atendente, QWidget* pai) const = 0; // O factory method

};

class FabricaTelaConsulta : public FabricaTela{

    public:

        QDialog* criarTela(const Atendente& atendente, QWidget* pai) const override;

};

class FabricaTelaReserva : public FabricaTela{

    public:

        QDialog* criarTela(const Atendente& atendente, QWidget* pai) const override;

};

class FabricaTelaListagem : public FabricaTela{

    public:

        QDialog* criarTela(const Atendente& atendente, QWidget* pai) const override;

};

#endif

#include "FabricaTelas.h"
#include "telaconsulta.h"
#include "telareserva.h"
#include "telalistagem.h"

QDialog* FabricaTelaConsulta::criarTela(const Atendente& atendente, QWidget* pai) const{

    return new TelaConsulta(atendente, pai);

}

QDialog* FabricaTelaReserva::criarTela(const Atendente& atendente, QWidget* pai) const{

    return new TelaReserva(atendente, pai);

}

QDialog* FabricaTelaListagem::criarTela(const Atendente& atendente, QWidget* pai) const{

    (void)atendente; // A listagem não precisa saber quem é o atendente

    return new TelaListagem(pai);

}

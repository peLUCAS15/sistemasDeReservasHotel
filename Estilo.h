#ifndef ESTILO_H
#define ESTILO_H

#include <QApplication>
#include <QString>
#include <QWidget>
#include <QTableWidgetItem>
#include <QDate>
#include <QDateEdit>
#include "Data.h"

// Visual do sistema (cores, fontes, bordas) e pequenos conversores usados pelas telas.
// Só tem métodos static: as telas não precisam saber nada de CSS.

class Estilo{

    public:

        static void aplicar(QApplication& aplicacao); // Chamado uma vez no main

        // Troca a "cor" de um QLabel/QPushButton (propriedade usada pelo estilo): "ok", "aviso" ou "erro"

        static void definirEstado(QWidget* widget, const QString& estado);

        // Pinta a célula de uma tabela conforme o estado: "ok", "aviso", "erro" ou "neutro"

        static void colorirItem(QTableWidgetItem* item, const QString& estado);

        static void estilizarCalendario(QDateEdit* campo); // Calendário do campo de data

        // Conversão entre a Data do domínio e o QDate do Qt (o domínio não conhece o Qt)

        static QDate paraQDate(const Data& data);

        static Data paraData(const QDate& data);

};

#endif

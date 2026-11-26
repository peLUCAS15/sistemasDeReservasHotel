#ifndef OBSERVADORRESERVAS_H
#define OBSERVADORRESERVAS_H

// Padrão Observer
// Quem quiser ser avisado quando as reservas mudarem (nova reserva, pagamento, cancelamento)
// herda desta classe e se cadastra no ControladorReservas. As telas usam isso pra se atualizar sozinhas.

class ObservadorReservas{

    public:

        virtual ~ObservadorReservas() {}

        virtual void reservasAlteradas() = 0;

};

#endif

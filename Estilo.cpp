#include "Estilo.h"
#include <QStyleFactory>
#include <QStyleHints>
#include <QFont>
#include <QColor>
#include <QBrush>
#include <QPalette>
#include <QStyle>
#include <QCalendarWidget>
#include <QTextCharFormat>
#include <QLocale>

void Estilo::aplicar(QApplication& aplicacao){

    // Fusion deixa o visual igual em qualquer computador

    aplicacao.setStyle(QStyleFactory::create("Fusion"));

#if QT_VERSION >= QT_VERSION_CHECK(6, 8, 0)
    aplicacao.styleHints()->setColorScheme(Qt::ColorScheme::Light); // Ignora o modo escuro do Windows
#endif

    QFont fonte("Segoe UI", 10);
    fonte.setStyleHint(QFont::SansSerif);
    aplicacao.setFont(fonte);

    // Paleta: branco, preto, laranja e amarelo. Sem ela, a seleção do calendário e do checkbox
    // usa a cor de destaque do sistema (roxo, em alguns computadores)

    QPalette paleta;

    paleta.setColor(QPalette::Window, QColor("#F4F4F4"));
    paleta.setColor(QPalette::WindowText, QColor("#1A1A1A"));
    paleta.setColor(QPalette::Base, QColor("#FFFFFF"));
    paleta.setColor(QPalette::AlternateBase, QColor("#FAFAFA"));
    paleta.setColor(QPalette::Text, QColor("#1A1A1A"));
    paleta.setColor(QPalette::Button, QColor("#FFFFFF"));
    paleta.setColor(QPalette::ButtonText, QColor("#1A1A1A"));
    paleta.setColor(QPalette::BrightText, QColor("#FFFFFF"));
    paleta.setColor(QPalette::Highlight, QColor("#F28C00"));
    paleta.setColor(QPalette::HighlightedText, QColor("#1A1A1A"));
    paleta.setColor(QPalette::Link, QColor("#C25E00"));
    paleta.setColor(QPalette::ToolTipBase, QColor("#FFF4CC"));
    paleta.setColor(QPalette::ToolTipText, QColor("#1A1A1A"));
    paleta.setColor(QPalette::PlaceholderText, QColor("#8A8A8A"));

    paleta.setColor(QPalette::Disabled, QPalette::WindowText, QColor("#9A9A9A"));
    paleta.setColor(QPalette::Disabled, QPalette::Text, QColor("#9A9A9A"));
    paleta.setColor(QPalette::Disabled, QPalette::ButtonText, QColor("#9A9A9A"));

    aplicacao.setPalette(paleta);

    aplicacao.setStyleSheet(R"CSS(

        QWidget{ color:#1A1A1A; font-size:10pt; }
        QDialog, QMainWindow, QWidget#centralwidget{ background:#F4F4F4; }
        QLabel{ background:transparent; }

        /* ---------- Textos ---------- */

        QLabel#labelTitulo{ font-size:20pt; font-weight:700; color:#1A1A1A; }
        QLabel#labelSubtitulo{ color:#555555; font-size:10.5pt; }
        QLabel[papel="dica"]{ color:#555555; }
        QLabel[papel="secao"]{ font-weight:700; color:#1A1A1A; font-size:11pt; border-left:4px solid #F28C00; padding-left:8px; }
        QLabel[papel="erro"]{ color:#B42318; font-weight:600; }
        QLabel[papel="destaque"]{ font-size:13pt; font-weight:700; color:#C25E00; }
        QLabel[papel="aviso"]{ color:#5C4300; background:#FFF4CC; border:1px solid #FFC20E; border-radius:6px; padding:8px 10px; }

        QLabel[papel="resultado"]{ background:#FFFFFF; border:1px solid #D9D9D9; border-radius:6px; padding:10px 12px; }
        QLabel[papel="resultado"][estado="ok"]{ background:#E8F5E9; border:1px solid #A5D6A7; color:#1B5E20; }
        QLabel[papel="resultado"][estado="aviso"]{ background:#FFF4CC; border:1px solid #FFC20E; color:#5C4300; }
        QLabel[papel="resultado"][estado="erro"]{ background:#FDECEA; border:1px solid #F5B7B1; color:#8A1C13; }

        /* ---------- Cabeçalho da tela principal ---------- */

        QFrame[papel="cabecalho"]{ background:#1A1A1A; border-bottom:5px solid #F28C00; }
        QFrame[papel="cabecalho"] QLabel#labelTitulo{ color:#FFFFFF; font-size:22pt; }
        QLabel[papel="cabecalhoTexto"]{ color:#FFC20E; font-size:11pt; }

        /* ---------- Campos ---------- */

        QLineEdit, QComboBox, QDateEdit, QSpinBox{ background:#FFFFFF; border:1px solid #BDBDBD; border-radius:6px; padding:6px 10px; min-height:22px; selection-background-color:#F28C00; selection-color:#1A1A1A; }
        QLineEdit:focus, QComboBox:focus, QDateEdit:focus, QSpinBox:focus{ border:1px solid #F28C00; }
        QComboBox, QDateEdit{ padding-right:34px; }
        QComboBox::drop-down, QDateEdit::drop-down{ subcontrol-origin:padding; subcontrol-position:center right; width:32px; border:none; background:transparent; }
        QComboBox::down-arrow, QDateEdit::down-arrow{ image:url(:/recursos/recursos/seta_baixo.png); width:12px; height:12px; }
        QSpinBox{ padding-right:34px; }
        QSpinBox::up-button{ subcontrol-origin:padding; subcontrol-position:top right; width:30px; border:none; background:transparent; }
        QSpinBox::down-button{ subcontrol-origin:padding; subcontrol-position:bottom right; width:30px; border:none; background:transparent; }
        QSpinBox::up-arrow{ image:url(:/recursos/recursos/seta_cima.png); width:10px; height:10px; }
        QSpinBox::down-arrow{ image:url(:/recursos/recursos/seta_baixo.png); width:10px; height:10px; }
        QComboBox QAbstractItemView{ background:#FFFFFF; border:1px solid #BDBDBD; selection-background-color:#FFE7A3; selection-color:#1A1A1A; outline:0; }

        QCheckBox{ spacing:8px; color:#333333; }
        QCheckBox::indicator{ width:18px; height:18px; border:2px solid #1A1A1A; border-radius:4px; background:#FFFFFF; }
        QCheckBox::indicator:hover{ border:2px solid #F28C00; }
        QCheckBox::indicator:checked{ background:#F28C00; border:2px solid #F28C00; image:url(:/recursos/recursos/check.png); }

        /* ---------- Cartões ---------- */

        QGroupBox{ background:#FFFFFF; border:1px solid #D9D9D9; border-radius:8px; margin-top:14px; font-weight:700; color:#C25E00; }
        QGroupBox::title{ subcontrol-origin:margin; left:16px; padding:0 8px; }
        QGroupBox QLabel, QGroupBox QLineEdit, QGroupBox QComboBox, QGroupBox QDateEdit, QGroupBox QSpinBox{ font-weight:400; }
        QGroupBox QLabel[papel="destaque"]{ font-weight:700; }

        /* ---------- Botões ---------- */

        QPushButton{ background:#FFFFFF; border:1px solid #8C8C8C; border-radius:6px; padding:9px 18px; font-weight:600; min-height:20px; }
        QPushButton:hover{ background:#FFF4CC; border:1px solid #F28C00; }
        QPushButton:pressed{ background:#FFE7A3; }
        QPushButton[papel="primario"], QPushButton[papel="sucesso"]{ background:#F28C00; color:#1A1A1A; border:1px solid #D97A00; }
        QPushButton[papel="primario"]:hover, QPushButton[papel="sucesso"]:hover{ background:#FFC20E; border:1px solid #D9A400; }
        QPushButton[papel="primario"]:pressed, QPushButton[papel="sucesso"]:pressed{ background:#E0A000; }
        QPushButton[papel="perigo"]{ background:#FFFFFF; color:#1A1A1A; border:1px solid #1A1A1A; }
        QPushButton[papel="perigo"]:hover{ background:#1A1A1A; color:#FFFFFF; border:1px solid #1A1A1A; }
        QPushButton[papel="grande"]{ font-size:12pt; padding:18px 22px; text-align:left; color:#1A1A1A; border:1px solid #D9D9D9; border-left:6px solid #F28C00; }
        QPushButton[papel="grande"]:hover{ background:#FFF4CC; border:1px solid #F28C00; border-left:6px solid #F28C00; }
        QPushButton:disabled{ background:#E6E6E6; color:#9A9A9A; border:1px solid #D9D9D9; }

        /* ---------- Tabelas e textos longos ---------- */

        QTableWidget{ background:#FFFFFF; alternate-background-color:#FAFAFA; border:1px solid #D9D9D9; border-radius:6px; gridline-color:#E6E6E6; selection-background-color:#FFE7A3; selection-color:#1A1A1A; }
        QTableWidget::item{ padding:4px 8px; }
        QHeaderView::section{ background:#1A1A1A; color:#FFFFFF; padding:8px 10px; border:none; border-right:1px solid #3A3A3A; font-weight:600; }
        QTextEdit{ background:#FFFFFF; border:1px solid #D9D9D9; border-radius:6px; padding:8px; font-family:Consolas, "DejaVu Sans Mono", monospace; font-size:9pt; }

        /* ---------- Calendário, mensagens e barra de status ---------- */

        QCalendarWidget QWidget#qt_calendar_navigationbar{ background:#FFC20E; }
        QCalendarWidget QToolButton{ color:#1A1A1A; background:transparent; border:none; padding:4px 8px; font-weight:600; icon-size:16px; }
        QCalendarWidget QToolButton#qt_calendar_prevmonth{ qproperty-icon:url(:/recursos/recursos/seta_esq.png); }
        QCalendarWidget QToolButton#qt_calendar_nextmonth{ qproperty-icon:url(:/recursos/recursos/seta_dir.png); }
        QCalendarWidget QToolButton:hover{ background:#F28C00; }
        QCalendarWidget QSpinBox{ background:#FFFFFF; color:#1A1A1A; selection-background-color:#F28C00; selection-color:#1A1A1A; }
        QCalendarWidget QMenu{ background:#FFFFFF; color:#1A1A1A; }
        QCalendarWidget QMenu::item:selected{ background:#FFE7A3; color:#1A1A1A; }
        QCalendarWidget QAbstractItemView:enabled{ background:#FFFFFF; color:#1A1A1A; selection-background-color:#F28C00; selection-color:#1A1A1A; }
        QCalendarWidget QAbstractItemView:disabled{ color:#B0B0B0; }
        QMessageBox QPushButton{ min-width:90px; }
        QStatusBar{ color:#555555; background:transparent; }

    )CSS");

}

void Estilo::definirEstado(QWidget* widget, const QString& estado){

    widget->setProperty("estado", estado);

    // Força o Qt a reaplicar o estilo com a propriedade nova

    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();

}

void Estilo::colorirItem(QTableWidgetItem* item, const QString& estado){

    if (estado == "ok"){

        item->setBackground(QBrush(QColor("#DDF3E4")));
        item->setForeground(QBrush(QColor("#14532D")));

    }else if (estado == "aviso"){

        item->setBackground(QBrush(QColor("#FFF1CC")));
        item->setForeground(QBrush(QColor("#7A4B00")));

    }else if (estado == "erro"){

        item->setBackground(QBrush(QColor("#FBE0DD")));
        item->setForeground(QBrush(QColor("#8A1C13")));
    }

    QFont fonte = item->font();
    fonte.setBold(true);
    item->setFont(fonte);

}

// O calendário que abre no campo de data: em português e com o fim de semana em laranja escuro

void Estilo::estilizarCalendario(QDateEdit* campo){

    QCalendarWidget* calendario = campo->calendarWidget();

    if (calendario == nullptr){

        return;
    }

    // Dias fora do período (como os que já passaram) ficam desabilitados e não dá pra clicar neles
    calendario->setMinimumDate(campo->minimumDate());
    calendario->setMaximumDate(campo->maximumDate());

    // Os dias que já passaram aparecem em cinza claro
    QTextCharFormat diaPassado;
    diaPassado.setForeground(QBrush(QColor("#C4C4C4")));

    for (int i = 1; i <= 800; i++){

        calendario->setDateTextFormat(campo->minimumDate().addDays(-i), diaPassado);
    }

    calendario->setLocale(QLocale(QLocale::Portuguese, QLocale::Brazil));
    calendario->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);

    QTextCharFormat fimDeSemana;
    fimDeSemana.setForeground(QBrush(QColor("#C25E00")));

    calendario->setWeekdayTextFormat(Qt::Saturday, fimDeSemana);
    calendario->setWeekdayTextFormat(Qt::Sunday, fimDeSemana);

}

QDate Estilo::paraQDate(const Data& data){

    return QDate(data.getAno(), data.getMes(), data.getDia());

}

Data Estilo::paraData(const QDate& data){

    return Data(data.day(), data.month(), data.year());

}

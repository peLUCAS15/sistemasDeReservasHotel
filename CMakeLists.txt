cmake_minimum_required(VERSION 3.19)
project(sistemasDeReservaHotel LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON) # Compila o recursos.qrc (setas dos campos)

qt_add_executable(sistemasDeReservaHotel
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    telalogin.cpp
    telalogin.h
    telalogin.ui
    telaconsulta.cpp
    telaconsulta.h
    telaconsulta.ui
    telareserva.cpp
    telareserva.h
    telareserva.ui
    telapagamento.cpp
    telapagamento.h
    telapagamento.ui
    telalistagem.cpp
    telalistagem.h
    telalistagem.ui
    recursos.qrc
    Estilo.h
    Estilo.cpp
    FabricaTelas.h
    FabricaTelas.cpp
    Pessoa.h
    Pessoa.cpp
    Atendente.h
    Atendente.cpp
    Cliente.h
    Cliente.cpp
    CadastroAtendentes.h
    CadastroAtendentes.cpp
    RepositorioClientes.h
    RepositorioClientes.cpp
    Data.h
    Data.cpp
    Quarto.h
    Quarto.cpp
    DescontoStrategy.h
    DescontoStrategy.cpp
    Formatador.h
    Formatador.cpp
    Excecoes.h
    ObservadorReservas.h
    Reserva.h
    Reserva.cpp
    ControladorReservas.h
    ControladorReservas.cpp
)

target_link_libraries(sistemasDeReservaHotel
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS sistemasDeReservaHotel
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET sistemasDeReservaHotel
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

# Rede de Hotéis Paradise — Sistema de Reservas e Atendimento

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=c%2B%2B&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6.5%2B-41CD52?style=flat-square&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.19%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)
![Design Patterns](https://img.shields.io/badge/Architecture-GoF%20Design%20Patterns-F28C00?style=flat-square)

Aplicação desktop em **C++ e Qt 6** desenvolvida para estruturar e automatizar o fluxo de atendimento da **Rede de Hotéis Paradise** (unidades de *Jericoacoara*, *Canoa Quebrada* e *Cumbuco*). O sistema substitui controles manuais por telefone por um motor centralizado de disponibilidade por período, precificação dinâmica, resolução automática de conflitos de reserva e persistência em arquivos CSV.

Mais do que entregar uma interface funcional, este projeto foi construído como um **estudo prático de Engenharia de Software e Orientação a Objetos**: o principal desafio técnico foi sair de um código sequencial de terminal e evoluir para uma arquitetura desacoplada, orientada a eventos e sustentada por **Padrões de Projeto (GoF)**.

---

## O Desafio de Engenharia e Aprendizado

Na primeira versão do projeto, o fluxo rodava inteiramente em console (`std::cin` / `std::cout`). Ao migrar para uma aplicação gráfica com múltiplas janelas em **Qt Creator**, ficou evidente que apenas mover regras de negócio para dentro de eventos de clique geraria alto acoplamento, duplicação de estado e dificuldade de manutenção.

Superar essa barreira exigiu estudar e aplicar na prática conceitos que conectam teoria de POO com problemas reais de software em produção:

* **De fluxo linear para arquitetura reativa (Observer):** Em um terminal, você controla exatamente a ordem das telas; em uma GUI, janelas coexistem e estados mudam a qualquer instante. Aprender o padrão **Observer** resolveu a sincronização automática entre o resumo da janela principal, a listagem de reservas e os fluxos de pagamento sem criar dependências circulares entre telas.
* **Regras comerciais abertas à evolução (Strategy):** Em vez de espalhar `if/else` de descontos dentro da entidade `Reserva`, aplicar o padrão **Strategy** ensinou na prática o *Princípio Aberto/Fechado (SOLID)* — permitindo adicionar novas políticas promocionais sem tocar no cálculo central da hospedagem.
* **Consistência de estado e concorrência (Singleton):** Com 6 janelas operando sobre o mesmo inventário de quartos, implementar o **Singleton** garantiu uma fonte única de verdade para disponibilidade e cancelamento automático de reservas conflitantes.
* **Desacoplamento na navegação (Factory Method):** Aprender **Factory Method** permitiu que o menu principal criasse e gerenciasse diálogos através de uma abstração polimórfica, isolando detalhes de instanciação.
* **Domínio 100% independente de framework:** Todas as classes de negócio foram escritas em C++ puro (sem nenhum `#include` do Qt). Isso significa que o mesmo núcleo de regras poderia alimentar uma **API REST**, um **microsserviço** ou um **agente conversacional/chatbot de atendimento** sem reescrever a lógica de reservas.

---

## Arquitetura do Sistema

O código é organizado em três camadas com direção única de dependência (`Interface Qt` → `Controlador` → `Domínio`):

```mermaid
flowchart TD
    subgraph UI["Camada de Apresentação (Qt 6 Widgets)"]
        Login["TelaLogin"]
        Main["MainWindow (Observer)"]
        Consulta["TelaConsulta"]
        ReservaUI["TelaReserva"]
        Listagem["TelaListagem (Observer)"]
        Pagamento["TelaPagamento"]
        Fabrica["FabricaTela (Factory Method)"]
        Estilo["Estilo (Design System QSS)"]
    end

    subgraph App["Camada de Aplicação / Orquestração"]
        Ctrl["ControladorReservas (Singleton)"]
        RepoCli["RepositorioClientes (clientes.csv)"]
        CadAtend["CadastroAtendentes"]
    end

    subgraph Domain["Camada de Domínio (C++ Puro)"]
        Pessoa["Pessoa (Abstrata)"]
        Atendente["Atendente"]
        Cliente["Cliente"]
        Reserva["Reserva"]
        Quarto["Quarto"]
        Data["Data"]
        Strategy["DescontoStrategy (Abstrata)"]
        Excecoes["ErroValidacao | QuartoIndisponivel"]
    end

    Login --> CadAtend
    Main --> Fabrica
    Fabrica -.->|instancia| Consulta & ReservaUI & Listagem
    Listagem --> Pagamento
    Main & Consulta & ReservaUI & Listagem & Pagamento --> Ctrl
    Ctrl -.->|notifica via Observer| Main & Listagem
    Ctrl --> RepoCli
    Ctrl --> Reserva & Quarto & Data & Strategy & Excecoes
    Atendente & Cliente -->|herdam de| Pessoa
```

---

## Padrões de Projeto e Pilares de POO Aplicados

| Padrão / Conceito | Onde foi aplicado | Problema real resolvido no projeto |
| :--- | :--- | :--- |
| **Singleton** *(Criacional)* | `ControladorReservas` | Garante instância única (`getInstancia()`), construtor privado e cópia bloqueada (`= delete`), impedindo divergência de disponibilidade entre janelas. |
| **Strategy** *(Comportamental)* | `DescontoStrategy` e subclasses (`SemDesconto`, `DescontoVIP`, `DescontoBaixaTemporada`, `DescontoFeriado`) | Encapsula algoritmos de precificação (0%, 10%, 20%, 15%) selecionáveis em tempo de execução sem alterar a classe `Reserva`. |
| **Observer** *(Comportamental)* | `ObservadorReservas` implementado por `MainWindow` e `TelaListagem` | Notifica automaticamente as telas inscritas (`reservasAlteradas()`) após novas reservas, pagamentos ou cancelamentos em cascata. |
| **Factory Method** *(Criacional)* | `FabricaTela` e fábricas concretas (`FabricaTelaConsulta`, `FabricaTelaReserva`, `FabricaTelaListagem`) | Desacopla a `MainWindow` das classes concretas de cada diálogo, padronizando o ciclo de criação e liberação de memória. |
| **Herança e Polimorfismo** | `Pessoa` → `Atendente`, `Cliente` | Contrato abstrato com métodos virtuais puros (`getPapel()`, `getIdentificacao()`), evitando condicionais baseadas em tipo. |
| **Exceções Customizadas** | `ErroValidacao` e `QuartoIndisponivel` (`Excecoes.h`) | Separa detecção de erro (no domínio via `throw`) da apresentação ao usuário (na UI via `try/catch` e `QMessageBox`). |

```mermaid
classDiagram
    class Pessoa {
        <<abstract>>
        -string nome
        +getNome() string
        +getPapel()* string
        +getIdentificacao()* string
        +descrever() string
    }
    class Atendente {
        -string login
        -string senha
        +autenticar(login, senha) bool
        +getPapel() string
        +getIdentificacao() string
    }
    class Cliente {
        -string cpf
        +cpfValido(cpf)$ bool
        +formatarCpf(cpf)$ string
        +getPapel() string
        +getIdentificacao() string
    }
    class DescontoStrategy {
        <<abstract>>
        +calcularDesconto(valor)* double
        +getNome()* string
    }
    class SemDesconto
    class DescontoVIP
    class DescontoBaixaTemporada
    class DescontoFeriado

    Pessoa <|-- Atendente
    Pessoa <|-- Cliente
    DescontoStrategy <|-- SemDesconto
    DescontoStrategy <|-- DescontoVIP
    DescontoStrategy <|-- DescontoBaixaTemporada
    DescontoStrategy <|-- DescontoFeriado
```

---

## Regras de Negócio e Integridade de Dados

1. **Verificação de Disponibilidade por Intervalo Completo:**
   Cada unidade possui um quarto de cada categoria (*Solteiro*, *Duplo*, *Casal*, *Triplo* e *Quádruplo*). A classe `Data` converte datas em contagem contínua de dias (`emDias()`, tratando anos bissextos) para validar interseção em **todas as diárias** da hospedagem (`inicioA < fimB && inicioB < fimA`), respeitando a janela operacional de até 12 meses à frente.
2. **Controle de Disputa e Cancelamento Atômico:**
   Uma reserva recém-criada nasce como *Pendente de confirmação* e só bloqueia definitivamente o quarto após o pagamento da entrada (**1/3 do valor total**). Caso existam reservas pendentes concorrendo por diárias sobrepostas do mesmo quarto, a confirmação do pagamento da primeira **cancela automaticamente** as demais e retorna avisos estruturados (`ResultadoPagamento`) ao atendente.
3. **Validação e Sanitização de Entradas:**
   * Validação matemática dos **11 dígitos e dígitos verificadores oficiais do CPF** (`Cliente::cpfValido`), além de formatação automática e exigência de nome completo.
   * Autocomplete inteligente: ao informar um CPF já existente em `clientes.csv`, o sistema recupera e preenche os dados do hóspede automaticamente.
   * Sanitização de strings (`Formatador::limparCampoCsv`) para impedir quebra de colunas ou injeção de delimitadores na persistência.
4. **Persistência Ordenada e Consistente:**
   As reservas são gravadas em `reservas.csv` ordenadas cronologicamente pela data de check-in (da mais próxima para a mais distante), preservando histórico entre execuções sem duplicar registros.

---

## Interface Gráfica e Experiência de Uso (Qt 6)

* **Design System Centralizado (`Estilo.h` / `Estilo.cpp`):** Identidade visual unificada via Qt Style Sheets (QSS), `QPalette` e propriedades dinâmicas (`papel` e `estado`) para feedback semântico imediato (*verde = disponível/confirmada*, *amarelo = pendência concorrente*, *vermelho = ocupado/cancelada*).
* **Fluxo Orientado a Eventos (`Signals & Slots`):**
  * **Login (`TelaLogin`):** Autenticação de atendente com alternância de visibilidade de senha e validação de credenciais.
  * **Menu Principal (`MainWindow`):** Painel com identificação do atendente logado e contadores atualizados em tempo real via *Observer*.
  * **Consulta (`TelaConsulta`):** Visão consolidada dos 5 tipos de quarto no período selecionado e transição direta para reserva com preenchimento automático dos filtros.
  * **Reserva (`TelaReserva`):** Simulação instantânea de valores (`simularReserva`) recalculada a cada mudança de quarto, diárias ou estratégia de desconto.
  * **Listagem e Pagamento (`TelaListagem` & `TelaPagamento`):** Tabela ordenada por check-in, inspeção de resumo detalhado e confirmação de pagamento com alerta prévio de reservas pendentes impactadas.

---

## Estrutura de Arquivos

```text
sistemasDeReservasHotel/
├── CMakeLists.txt                  # Configuração de build CMake + Qt6 (AutoMOC, AutoUIC, AutoRCC)
├── main.cpp                        # Ponto de entrada, tema global e ciclo de autenticação
│
├── # Camada de Domínio e Padrões
├── Pessoa.h / .cpp                 # Classe base abstrata (Herança e Polimorfismo)
├── Atendente.h / .cpp              # Credenciais e autenticação do operador
├── Cliente.h / .cpp                # Dados do hóspede e validação algorítmica de CPF
├── Quarto.h / .cpp                 # Categorias de acomodação e tarifas
├── Data.h / .cpp                   # Aritmética de datas, bissextos e janelas de período
├── DescontoStrategy.h / .cpp       # Padrão Strategy (políticas de desconto)
├── Reserva.h / .cpp                # Entidade central de reserva, cálculos e serialização CSV
├── ObservadorReservas.h            # Interface do Padrão Observer
├── Excecoes.h                      # Hierarquia de exceções de domínio
│
├── # Orquestração e Persistência
├── ControladorReservas.h / .cpp    # Padrão Singleton, regras de negócio e reservas.csv
├── RepositorioClientes.h / .cpp    # Persistência e busca de clientes (clientes.csv)
├── CadastroAtendentes.h / .cpp     # Repositório de operadores autorizados
├── Formatador.h / .cpp             # Formatação monetária (BRL) e sanitização CSV
│
└── # Camada de Interface Gráfica (Qt Widgets)
    ├── FabricaTelas.h / .cpp       # Padrão Factory Method para criação de diálogos
    ├── Estilo.h / .cpp             # Tema Fusion customizado, QSS e adaptadores Data <-> QDate
    ├── recursos.qrc / recursos/    # Ícones embutidos no binário
    ├── telalogin.h / .cpp / .ui
    ├── mainwindow.h / .cpp / .ui
    ├── telaconsulta.h / .cpp / .ui
    ├── telareserva.h / .cpp / .ui
    ├── telalistagem.h / .cpp / .ui
    └── telapagamento.h / .cpp / .ui
```

---

## Como Compilar e Executar

### Pré-requisitos
* Compilador C++ compatível com **C++17** (MinGW 64-bit, GCC, Clang ou MSVC)
* **Qt 6.5+** (módulos `Core` e `Widgets`)
* **CMake 3.19+**

### Opção 1: Via Qt Creator (Recomendado)
1. Clone o repositório:
   ```bash
   git clone https://github.com/peLUCAS15/sistemasDeReservasHotel.git
   ```
2. No **Qt Creator**, acesse **File → Open File or Project...** e selecione o arquivo `CMakeLists.txt`.
3. Configure o kit Desktop Qt 6 e pressione **Ctrl + R** (*Run*).

### Opção 2: Via Linha de Comando (CMake)
```bash
cmake -B build -S .
cmake --build build
```

### Credenciais de Teste
| Usuário | Senha |
| :--- | :--- |
| `atendente1` | `senha1` |
| `atendente2` | `senha2` |
| `atendente3` | `senha3` |
| `atendente4` | `senha4` |

---

## Autores

Projeto desenvolvido na disciplina de **Programação Orientada a Objetos** na **UTFPR** *(Universidade Tecnológica Federal do Paraná)*:

* **Lucas Peluca**
 - Linkedin: https://www.linkedin.com/in/lucaspeluca/
 - Github: https://github.com/peLUCAS15
* **Matheus Pardinho**
 - Linkedin: https://www.linkedin.com/in/matheus-oliveira-pardinho-10bb81226/
 - Github: https://github.com/matheusopardinho2006

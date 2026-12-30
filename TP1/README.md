<p align="center">
  <sub>BR  |  US<sub>
</p>

## Português

# TP1 - Análise Dinâmica de Carteiras de Ações

Trabalho prático 1 da disciplina de Estruturas de Dados (ED) da UFMG, cursada por mim no semestre 2026/1.

### Sobre o trabalho

O trabalho simula um sistema que acompanha ações e as carteiras de clientes de uma corretora. Ao longo da execução, o programa recebe novas cotações das ações e operações de compra e venda feitas pelos clientes, e precisa responder perguntas como: "quais são as melhores e as piores ações da carteira deste cliente agora?".

Para decidir o que é uma ação "boa" ou "ruim", o programa usa algumas métricas calculadas a partir das últimas cotações de cada ação:

- **RET**: quanto a ação rendeu no período.
- **AVGRET**: o rendimento médio entre uma cotação e a seguinte.
- **STAB**: o quão estável é o preço da ação (quanto menos ela oscila, maior a nota).
- **CONS**: com que frequência a ação subiu de uma cotação para a outra.

Cada métrica gera um ranking com todas as ações. Em uma consulta, dá para combinar mais de uma métrica, cada uma com um peso, e o resultado final é filtrado para mostrar só as ações que o cliente tem na carteira naquele momento.

### O que foi estudado

A parte principal do trabalho é comparar duas formas de manter esses rankings:

- atualizar os rankings toda vez que chega uma nova cotação.
- deixar para montar os rankings só quando alguém faz uma consulta.

A primeira deixa as consultas mais rápidas, mas cada cotação fica mais cara. A segunda faz o contrário. A análise experimental testa as duas implementações diferentes em vários cenários (mais ou menos ações, clientes, cotações e consultas) para ver qual compensa em cada caso.

O trabalho foi feito em C++ e, por regra da disciplina, sem usar estruturas prontas da biblioteca padrão. Todas as estruturas de dados foram implementadas do zero.

### Organização

```
TP/
├── src/        código-fonte
├── include/    cabeçalhos
├── obj/        arquivos objeto
├── bin/        executável
└── Makefile
```

### Como rodar

```
make all
./bin/tp1.out < entrada.txt
```

Os detalhes da implementação, a análise de complexidade e os resultados dos experimentos estão na documentação que está nesta pasta.

## Autoria

O trabalho realizado foi feito interamente por mim (Gabriel Gonzaga Rocha). Assim como descrito nas especificações do trabalho, o uso de Inteligencia Artificial para geração de código foi vetado, sendo utilizada apenas como ferramenta de pesquisa e orientação.

---

## English

# TP1 - Dynamic Stock Portfolio Analysis

Practical assignment 1 for the Data Structures course at UFMG, completed by me in the 2026/1 semester.

### About the assignment

The assignment simulates a system that keeps track of stocks and the portfolios of a brokerage's clients. While running, the program receives new stock prices and buy and sell operations made by clients, and it has to answer questions like: "which are the best and the worst stocks in this client's portfolio right now?".

To decide what makes a stock "good" or "bad", the program uses a few metrics calculated from the latest prices of each stock:

- **RET**: how much the stock gained over the period.
- **AVGRET**: the average gain from one price to the next.
- **STAB**: how stable the stock's price is (the less it moves, the higher the score).
- **CONS**: how often the stock went up from one price to the next.

Each metric produces a ranking of all stocks. A query can combine more than one metric, each with a weight, and the final result is filtered to show only the stocks the client holds at that moment.

### What was studied

The main part of the assignment is comparing two ways of keeping these rankings:

- updating the rankings every time a new price arrives.
- building the rankings only when someone makes a query.

The first makes queries faster, but each price update becomes more expensive. The second does the opposite. The experimental analysis tests these two different implementations in several scenarios (more or fewer stocks, clients, prices and queries) to see which one pays off in each case.

The assignment was written in C++ and, as required by the course, without using ready-made structures from the standard library. All data structures were implemented from scratch.

### Structure

```
TP/
├── src/        source code
├── include/    headers
├── obj/        object files
├── bin/        executable
└── Makefile
```

### How to run

```
make all
./bin/tp1.out < input.txt
```

Implementation details, complexity analysis and experiment results are in the documentation included in this folder.

## Authorship

The work presented here was carried out entirely by me (Gabriel Gonzaga Rocha). As per the project specifications, the use of artificial intelligence for code generation was prohibited; AI was used solely as a tool for research and guidance.
<p align="center">
  <sub>BR  |  US<sub>
</p>

## Português

# TP2 - Modelagem de Redes Sociais Acadêmicas

Trabalho prático 2 da disciplina de Estruturas de Dados da UFMG, cursado por mim no semestre 2026/1.

### Sobre o trabalho

O trabalho simula uma rede social acadêmica. Nela existem usuários, que podem seguir uns aos outros, e temas, que podem ser acadêmicos ou pessoais. No momento do cadastro, cada usuário informa os temas pelos quais se interessa.

Para representar essas informações, o programa usa dois grafos:

- **Grafo de temas**: liga cada usuário aos temas de interesse dele. É um grafo não direcionado, com usuários de um lado e temas do outro.
- **Grafo social**: guarda quem segue quem. É um grafo direcionado, então se Ana segue Bruno existe uma aresta de Ana para Bruno. Quando os dois se seguem, eles são considerados amigos.

Durante a execução, o programa recebe cadastros de temas e usuários, operações de seguir e deixar de seguir, e consultas como:

- quais são os temas de um usuário.
- quem segue um usuário e quem ele segue.
- quem são os amigos de um usuário.
- qual é a relação entre dois usuários (nenhuma, um segue o outro ou os dois se seguem).
- se um usuário tem interesse em um tema.
- quantos usuários se interessam por um tema.

### O que foi estudado

Um grafo pode ser guardado na memória de duas formas comuns: com listas de adjacência ou com uma matriz de adjacência. Cada uma tem vantagens. A matriz responde rápido se existe uma ligação entre dois vértices, mas ocupa muito espaço. As listas economizam memória quando há poucas ligações, mas algumas consultas ficam mais lentas.

Por isso, o programa permite trocar a forma de armazenamento dos grafos no meio da execução, sem perder nenhum dado. A análise experimental compara as duas formas em cenários com mais atualizações ou mais consultas, variando o número de usuários, de temas e de conexões, e observando o tempo das operações e o uso de memória.

O trabalho foi feito em C++ e, por regra da disciplina, sem usar estruturas prontas da biblioteca padrão. Todas as estruturas de dados foram implementadas do zero.

### Organização

```
TP/
├── src/        código-fonte
├── include/    cabeçalhos
├── obj/        arquivos objeto (gerados na compilação)
├── bin/        executável (gerado na compilação)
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

# TP2 - Modeling Academic Social Networks

Practical assignment 2 for the Data Structures course at UFMG, completed by me in the 2026/1 semester.

### About the assignment

The assignment simulates an academic social network. It has users, who can follow each other, and topics, which can be academic or personal. When signing up, each user lists the topics they are interested in.

To represent this information, the program uses two graphs:

- **Topic graph**: connects each user to their topics of interest. It is an undirected graph, with users on one side and topics on the other.
- **Social graph**: stores who follows whom. It is a directed graph, so if Ana follows Bruno there is an edge from Ana to Bruno. When both follow each other, they are considered friends.

While running, the program receives topic and user sign-ups, follow and unfollow operations, and queries such as:

- which topics a user has.
- who follows a user and who they follow.
- who a user's friends are.
- what the relationship between two users is (none, one follows the other, or both follow each other).
- whether a user is interested in a topic.
- how many users are interested in a topic.

### What was studied

A graph can be stored in memory in two common ways: with adjacency lists or with an adjacency matrix. Each one has its advantages. The matrix quickly answers whether two vertices are connected, but takes up a lot of space. The lists save memory when there are few connections, but some queries become slower.

Because of this, the program allows switching the way the graphs are stored in the middle of the execution, without losing any data. The experimental analysis compares both options in scenarios with more updates or more queries, varying the number of users, topics and connections, and looking at operation times and memory usage.

The assignment was written in C++ and, as required by the course, without using ready-made structures from the standard library. All data structures were implemented from scratch.

### Structure

```
TP/
├── src/        source code
├── include/    headers
├── obj/        object files (generated at build time)
├── bin/        executable (generated at build time)
└── Makefile
```

### How to run

```
make all
./bin/tp1.out < input.txt
```

Implementation details, complexity analysis and experiment results are in the documentation included in this folder.

## Authorship

The work presented here was carried out entirely by me (Gabriel Gonzaga Rocha). As per the project specifications, the use of artificial intelligence for code generation was prohibited. AI was used solely as a tool for research and guidance.
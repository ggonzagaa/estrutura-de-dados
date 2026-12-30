<p align="center">
  <sub>BR  |  US<sub>
</p>


# Estruturas de Dados
 
*Versão em inglês mais abaixo / English version below.*

## Português

Repositório com os trabalhos que fiz na disciplina de Estruturas de Dados da UFMG, no semestre 2026/1.

### Sobre a disciplina

A disciplina trata de como organizar dados na memória para que um programa consiga trabalhar com eles de forma eficiente. Boa parte do curso gira em torno de duas perguntas: quanto custa um algoritmo e qual estrutura é a mais adequada para cada tipo de problema.

Ao longo do semestre, vimos:

- análise de complexidade e notação assintótica, incluindo recursão e o Teorema Mestre.
- algoritmos de ordenação, dos mais simples (bolha, inserção, seleção) aos mais eficientes (merge sort, quicksort, heapsort, radix sort, entre outros).
- listas, pilhas e filas, implementadas com vetores e com ponteiros.
- heaps e filas de prioridade.
- matrizes esparsas.
- grafos e árvores.
- estruturas para conjuntos disjuntos.
- tabelas hash.
- árvores balanceadas (AVL e rubro-negras) e árvores Binárias.
- memória externa, ordenação externa e localidade de referência.

Toda a parte prática foi feita em C++ e, por regra da disciplina, sem usar estruturas prontas da biblioteca padrão. Ou seja, cada lista, árvore ou grafo usado nos trabalhos foi implementado do zero.

### Trabalhos

- **TP1 - Análise Dinâmica de Carteiras de Ações**: um sistema que acompanha ações e carteiras de clientes e monta rankings das melhores e piores ações de cada carteira. O foco foi comparar manter os rankings sempre atualizados com montá-los só quando chega uma consulta.
- **TP2 - Modelagem de Redes Sociais Acadêmicas**: uma rede social com usuários, temas de interesse e relações de quem segue quem, representada por dois grafos. O foco foi comparar o armazenamento dos grafos em listas de adjacência e em matriz de adjacência.

Cada trabalho tem sua própria pasta, com um README descrevendo o enunciado do trabalho, o código, e a documentação completa, feitos por mim e entregue na disciplina.

### Organização

```
Estruturas-de-Dados/
├── TP1/
└── TP2/
```

---

## English

Repository with the assignments i did for the Data Structures course at UFMG, in the 2026/1 semester.

### About the course

The course is about how to organize data in memory so that a program can work with it efficiently. Most of it revolves around two questions: how much an algorithm costs and which structure is the best fit for each kind of problem.

Throughout the semester, we covered:

- complexity analysis and asymptotic notation, including recursion and the Master Theorem.
- sorting algorithms, from the simplest ones (bubble, insertion, selection) to the more efficient ones (merge sort, quicksort, heapsort, radix sort, among others).
- lists, stacks and queues, implemented with arrays and with pointers.
- heaps and priority queues.
- sparse matrices.
- graphs and trees.
- disjoint set structures.
- hash tables.
- balanced trees (AVL and red-black) and Binary trees.
- external memory, external sorting and locality of reference.

All the practical work was done in C++ and, as required by the course, without using ready-made structures from the standard library. In other words, every list, tree or graph used in the assignments was implemented from scratch.

### Assignments

- **TP1 - Dynamic Stock Portfolio Analysis**: a system that keeps track of stocks and client portfolios and builds rankings of the best and worst stocks in each portfolio. The focus was comparing keeping the rankings always up to date with building them only when a query arrives.
- **TP2 - Academic Social Network Modeling**: a social network with users, topics of interest and who-follows-whom relationships, represented by two graphs. The focus was comparing storing the graphs as adjacency lists and as an adjacency matrix.

Each assignment has its own folder, containing a README that describes the assignment prompt, the code, and the complete documentation, produced by me and submitted for the course.

### Structure

```
Estruturas-de-Dados/
├── TP1/
└── TP2/
```

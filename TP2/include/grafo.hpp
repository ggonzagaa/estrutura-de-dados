#ifndef GRAFO_HPP
#define GRAFO_HPP

#include<iostream>
#include "vetor.hpp"

class No {
private:
    int _id;                ///< Representa o identificador único do no
    int _tipo;              ///< Representa o tipo do no, sendo 0 um no de usuario e 1 um no de tipo
    int _pos_global;        ///< Representa o posição global de um no no grafo

public:
    /**
     * @brief Construtor com parametros para a classe no
     * @param id identificador do no
     * @param tipo tipo do no
     * @param pos_global posição global do no em um grafo
     */
    No(int id, int tipo, int pos_global);

    /**
     * @brief Construtor padrão de um no
     */
    No();

//GETTERS--------------------------------------

    /**
     * @brief getter de id
     * @return identificador do no
     */
    int get_id();

    /**
     * @brief getter de tipo
     * @return tipo do no
     */
    int get_tipo();

    /**
     * @brief getter de pos_global
     * @return posição global do no em um grafo
     */
    int get_pos_global();

//---------------------------------------------
};

class grafo{
    private:
    int _num_vertices;                      ///< Representa o numero de vertices de um grafo
    char _tipo;                             ///< Representa o tipo de um grafo, podendo ser social ou de temas
    vetor<No*> _vertices_do_grafo;          ///< Representa o conjunto de vertices que um grafo possui na posição que são criados

    vetor<vetor<No*>> _listas;              ///< Representação do grafo por listas de adjacência
    vetor<vetor<int>> _matriz;              ///< Representação do grafo por matriz de adjacência
    
    public:
    /**
     * @brief Construtor padrão de grafo
     */
    grafo();

    /**
     * @brief Construtor com parametros de grafo
     * @param tipo tipo do grafo a ser gerado
     */
    grafo(char tipo);

    /**
     * @brief Destrutor padrão de grafo
     */
    ~grafo();

    /**
     * @brief getter do número de vértices
     * @return número de vértices do grafo
     */
    int get_num_vertices();

    /**
     * @brief Obtem o conjunto de nos a que um no aponta
     * @param no no que se deseja obter os seguidos
     * @return vetor de nos seguidos pelo no
     */
    vetor<No*> retorna_nos_seguidos(No* no);

    /**
     * @brief Obtem o conjunto de nos que apontam para um no
     * @param no no que se deseja obter os seguidores
     * @return vetor de nos que seguem o no
     */
    vetor<No*> retorna_nos_seguidores(No* no);

    /**
     * @brief troca o tipo representação do grafo, transfere as informações de um tipo de representação
     * para o outro e limpa da memória a representação antiga que estava sendo utilizada
     * @param tipo novo tipo que se deseja representar o grafo
     * @param direcionado informa se o grafo é direcionado ou não
     */
    void troca_representacao(char tipo, bool direcionado);

    /**
     * @brief cria um vértice no grafo
     * @param novo_no representa o no que se deseja cadastrar no grafo
     * @return posição global do no adicionado no grafo
     */
    int cadastrar_vertice(No* novo_no);

    /**
     * @brief adiciona uma aresta entre dois vertices no grafo
     * @param origem no de origem que aponta para o destino
     * @param destino no a que se deseja apontar
     * @param direcionado informa se o grafo é direcionado ou não
     */
    void adicionar_aresta(No* origem, No* destino, bool direcionado);

    /**
     * @brief remove uma aresta entre dois vertices no grafo
     * @param origem no de origem que aponta para o destino
     * @param destino no a que se deseja remover aresta
     * @param direcionado informa se o grafo é direcionado ou não
     */
    void remover_aresta(No* origem, No* destino, bool direcionado);

    /**
     * @brief verifica a relação entre dois vertices, para informar o nivel de interação entre eles
     * @param no_1 primeiro no
     * @param no_2 segundo no
     * @return numero que representa o nível de relação entre os nos analisados
     */
    int verifica_relacao(No* no_1, No* no_2);
};

#endif
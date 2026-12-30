/**
 * @file cliente.hpp
 * @brief Classe responsável por representar um cliente no programa
 * @author Gabriel Gonzaga Rocha
 * @version 1.0
 * 
 * Essa classe armazena os atributos e métodos que compõem cliente, seu identificador no sistema
 * e o conjunto de ações que possui
 */

#include "acao.hpp"
#include "vetor.hpp"
#ifndef CLIENTE_HPP
#define CLIENTE_HPP


class cliente{
    private:
    int _id;                    ///< identificador do cliente

    vetor<acao*> _acoes;        ///< vetor de ações que compõe a carteira de um cliente

    public:

    /**
     * @brief Construtor de cliente
     * @param id identificador do cliente
     */
    cliente(int id);

    /**
     * @brief getter de id
     * @return retorna o identificador do cliente
     */
    int get_id();

    /**
     * @brief getter do vetor de ações do cliente
     * @return endereço do vetor de ações do cliente
     */
    vetor<acao*>& get_acoes();

    /**
     * @brief adiciona uma ação na carteira do cliente
     * @param new_acao acao que se deseja adicionar ao vetor de ações
     */
    void buy_acao(acao* new_acao);

    /**
     * @brief remove uma ação da carteira do cliente
     * @param removed_acao acao que se deseja remover do vetor de ações
     */
    void sell_acao(acao* removed_acao);
};

#endif
#ifndef SISTEMA_HPP
#define SISTEMA_HPP

#include <iostream>
#include "grafo.hpp"
#include "dicionario.hpp"

class sistema{
    private:
    grafo _grafo_temas;                 ///< Representa o grafo de temas do sistema
    grafo _grafo_social;                ///< Representa o grafo social do sistema
    dicionario _dicionario;             ///< Representa o dicionario do sistema

    public:
    /**
    * @brief Construtor padrão da classe sistema
    */
    sistema();

    /**
    * @brief Destrutor da classe sistema
    */
    ~sistema();

    /**
    * @brief preenche o vetor de ponteiros de temas de um usuário a partir de uma lista de ids informada
    * @param temas_user referência para o vetor de temas do usuário que será modificado diretamente
    * @param id_temas vetor contendo os identificadores dos temas de interesse
    */
    void preenche_temas_usuario(vetor<tema*>& temas_user, vetor<int> id_temas);

    /**
    * @brief cadastra um novo tema no sistema e o adiciona como um vértice no grafo de temas
    * @param nome nome do tema a ser cadastrado
    * @param tipo_tema define o tipo do tema ('A' para acadêmico e 'P' para pessoal)
    */
    void cadastra_tema(std::string nome, char tipo_tema);

    /**
    * @brief cadastra um novo usuario no sistema, associa seus temas de interesse e o registra nas estruturas do sistema
    * @param nome nome do usuario
    * @param idade idade do usuario
    * @param id_temas vetor contendo os ids dos temas em que o usuario possui interesse
    */
    void cadastra_usuario(std::string nome, int idade, vetor<int> id_temas);

    /**
    * @brief estabelece uma relação direcionada de seguimento, onde o usuario 1 passa a seguir o usuário 2
    * @param id_user_1 identificador do usuario que vai seguir
    * @param id_user_2 identificador do usuario que será seguido
    */
    void seguir(int id_user_1, int id_user_2);

    /**
    * @brief remove uma relação direcionada de seguimento entre dois usuários
    * @param id_user_1 identificador do usuario que deixará de seguir
    * @param id_user_2 identificador do usuário que deixará de ser seguido
    */
    void remover_seguimento(int id_user_1, int id_user_2);

    /**
    * @brief Altera a representação dos grafos do sistema no programa
    * @param tipo_representacao tipo da nova estrutura ('L' para Lista de Adjacência ou 'M' para Matriz de Adjacência)
    */
    void trocar_representacao(char tipo_representacao);

    /**
    * @brief consulta e imprime a lista de temas de interesse associados a um usuario
    * @param id_user identificador do usuario consultado
    */
    void consultar_temas(int id_user);

    /**
    * @brief consulta e imprime a lista de todos os usuarios que seguem o usuario informado
    * @param id_user Identificador do usuario a ser consultado
    */
    void consultar_seguidores(int id_user);

    /**
    * @brief consulta e imprime a lista de todos os usuarios que o usuario informado está seguindo
    * @param id_user identificador do usuario a ser consultado
    */
    void consultar_seguidos(int id_user);

    /**
    * @brief consulta e imprime a lista de amigos de um usuario
    * @param id_user identificador do usuario consultado
    */
    void consultar_amigos(int id_user);

    /**
    * @brief avalia e imprime o status de seguimento entre dois usuarios e exibe o valor correspondente à relação
    * @param id_user_1 identificador do primeiro usuario da consulta
    * @param id_user_2 identificador do segundo usuario da consulta
    */
    void consultar_relacao(int id_user_1, int id_user_2);

    /**
    * @brief verifica e imprime se um determinado usuario possui vínculo de interesse com um tema
    * @param id_user identificador do usuario
    * @param id_tema identificador do tema avaliado
    */
    void consultar_interesse(int id_user, int id_tema);

    /**
    * @brief contabiliza e imprime a popularidade de um tema com base no número total de usuarios interessados nele
    * @param id_tema identificador do tema avaliado
    */
    void consultar_popularidade(int id_tema);

    /**
     * @brief metodos de comparação passados para o algoritmo de ordenação
     * utilizado para ordenar o vetor com base nos ids
     */
    static bool compara_id_usuario(user* user_1, user* user_2);
    static bool compara_id_tema(tema* tema_1, tema* tema_2);
};

#endif
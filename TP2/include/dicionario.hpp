#ifndef DICIONARIO_HPP
#define DICIONARIO_HPP

#include<iostream>
#include"user.hpp"
#include"grafo.hpp"
#include"vetor.hpp"

class dicionario{
    private:
    vetor<user*> _users;                    ///< Vetor que representa o conjunto de usuarios que compõem o sistema
    vetor<tema*> _temas;                    ///< Vetor que representa o conjunto de temas que compõem o sistema
    vetor<No*> _nos_users_grafo_social;     ///< Vetor que representa o conjunto de nos dos usuarios no grafo social
    vetor<No*> _nos_users_grafo_temas;      ///< Vetor que representa o conjunto de nos dos usuarios no grafo temas
    vetor<No*> _nos_temas_grafo_temas;      ///< Vetor que representa o conjunto de nos dos temas no grafo temas

    public:
    /**
     * @brief Construtor padrão de dicionario, invoca os construtores dos vetores que o compõem
     */
    dicionario();

    /**
     * @brief Destrutor padrão de dicionario, desaloca a memória consumida pelos vetores que o compõem
     */
    ~dicionario();

//GETTERS--------------------------------------
    /**
     * @brief getter de user
     * @param id id do usuario a ser obtido
     * @return usuario associado ao id
     */
    user* get_user(int id);

    /**
     * @brief getter de tema
     * @param id id do tema a ser obtido
     * @return tema associado ao id
     */
    tema* get_tema(int id);

    /**
     * @brief getter do no de um user no grafo social
     * @param id id do usuario a ser obtido
     * @return no do usuario associado ao id
     */
    No* get_user_grafo_social(int id);

    /**
     * @brief getter do no de um user no grafo temas
     * @param id id do usuario a ser obtido
     * @return no do usuario associado ao id
     */
    No* get_user_grafo_temas(int id);

    /**
     * @brief getter do no de um tema no grafo temas
     * @param id id do tema a ser obtido
     * @return no do tema associado ao id
     */
    No* get_tema_grafo_temas(int id);

//---------------------------------------------

    /**
     * @brief adiciona um tema no vetor de temas do dicionario
     * @param tema a ser adicionado
     */
    void add_tema(tema* tema);

    /**
     * @brief adiciona um usuario no vetor de usuarios do dicionario
     * @param user usuario a ser adicionado
     */
    void add_user(user* user);

    /**
     * @brief adiciona um no de usuario no vetor de nos do usuario do dicionario
     * @param user_social no do usuario a ser adicionado
     */
    void add_no_user_grafo_social(No* user_social);

    /**
     * @brief adiciona um tema no vetor de temas do dicionario
     * @param user_tema no do usuario a ser adicionado
     */
    void add_no_user_grafo_temas(No* user_tema);

    /**
     * @brief adiciona um tema no vetor de temas do dicionario
     * @param tema_grafo_temas no do tema a ser adicionado
     */
    void add_no_tema_grafo_temas(No* tema_grafo_temas);
};

#endif
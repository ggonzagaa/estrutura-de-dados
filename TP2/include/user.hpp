#ifndef USER_HPP
#define USER_HPP

#include <iostream>
#include "vetor.hpp"
#include "tema.hpp"

class user{
    private:
    static int prox_id;             ///< Representa o atributo que incrementa os ids sequenciamente
    int _id;                        ///< Representa o identificador do usuario

    int _idade;                     ///< Representa a idade do usuario
    std::string _nome;              ///< Representa o nome do usuario
    vetor<tema*> _temas;            ///< Representa o conjunto de temas do usuario

    public:
    /**
     * @brief construtor padrão de user
     */
    user();

    /**
     * @brief construtor com parâmetros de user
     * @param nome nome do usuario
     * @param idade idade do usuario
     */
    user(std::string nome, int idade);

//GETTERS--------------------------------------

    /**
     * @brief getter de id
     * @return identificador do usuario
     */
    int get_id();

    /**
     * @brief getter de idade
     * @return idade do usuario
     */
    int get_idade();

    /**
     * @brief getter de temas
     * @return conjunto de temas que um usuario possui
     */
    vetor<tema*>& get_temas();

    /**
     * @brief getter de nome
     * @return nome do usuario
     */
    std::string get_nome();

//---------------------------------------------
    /**
     * @brief reinicia o contador estatico de ids para experimentos independentes.
     */
    static void resetar_ids();
};

#endif
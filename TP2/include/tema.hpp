#ifndef TEMA_HPP
#define TEMA_HPP
#include<iostream>

class tema{
    private:
    static int prox_id;             ///< Representa o atributo que incrementa os ids sequenciamente
    int _id;                        ///< Representa o identificador do tema

    std::string _nome;              ///< Representa o nome do tema
    char _tipo;                     ///< Representa o tipo do tema, podendo ser academico ou pessoal (A ou P)

    public:
    /**
     * @brief construtor com parametros de tema
     * @param nome nome do tema
     * @param tipo tipo do tema
     */
    tema(std::string nome, char tipo);

    /**
     * @brief construtor padrão de tema
     */
    tema();

//GETTERS--------------------------------------

    /**
     * @brief getter de id
     * @return identificador do tema
     */
    int get_id();

    /**
     * @brief getter de nome
     * @return nome do tema
     */
    std::string get_nome();

    /**
     * @brief getter de tipo
     * @return tipo do tema
     */
    char get_tipo();

//---------------------------------------------

    /**
     * @brief reinicia o contador estatico de ids para experimentos independentes.
     */
    static void resetar_ids();
};

#endif
/**
 * @file acao.hpp
 * @brief Classe responsável por representar uma ação no programa
 * @author Gabriel Gonzaga Rocha
 * @version 1.0
 * 
 * Essa classe armazena os atributos e métodos que compõem ação, suas cotações, métricas relacionadas
 * e pontuação global. 
 */

#ifndef ACAO_HPP
#define ACAO_HPP

class acao{
    private:
    int _id;                        ///< identificador da ação

    int _count_quotations;          ///< número de cotações adicionadas à ação até o momento
    float* _quotations;             ///< vetor dinamico de cotações, cujo tamanho é definido por w na entrada <stdin>
    
    float _global_score;            ///< pontuação global da ação, calculada pelas métricas

    public:

    static int _w_parameter;        ///< parametro que define o numero de cotações ação terá

    /** 
     * @brief Construtor com parâmetro de ação
     * @param id identificador da ação
     * @param w numero de cotações que ação deve possuir
     */
    acao(int id, int w);


    /**
     * @brief Construtor padrão de ação
     */
    acao();

    /**
     * @brief Destrutor padrão de ação, responsável por destruir o vetor de cotações
     */
    ~acao();

    /**
     * @brief getter de id
     * @return retorna o identificador da ação
     */
    int get_id();

    /**
     * @brief getter da pontuação global
     * @return retorna a pontuação global da ação
     */
    float get_global_score();

    /**
     * @brief define a pontuação global da ação
     * @param global_score pontuação global da ação
     */
    void set_global_score(float global_score);
    
    /**
     * @brief adiciona pontos à pontuação global da ação
     * @param pontos numero de pontos a ser adicionado
     */
    void add_global_score(float pontos);

    /**
     * getter de uma cotação especifica
     * @param quotation_number numero da cotação que se deseja obter, variando de 0 a w
     */
    float get_quotation(int quotation_number);

    /**
     * @brief registra uma cotação no vetor de cotações da ação
     * @param new_quotation valor da cotação que se deseja adicionar
     */
    void register_quotation(float new_quotation);
    
    /**
     * @brief métricas utilizadas para análise e cálculo da pontuação de cada ação na bolsa
     *        cada uma definida por uma função que revela características sobre os valores 
     *        de uma ação
     * @return retorna o valor de uma ação em relação a uma métrica específica
     */
    float RETw();
    float AVGRETw();
    float STABw();
    float CONSw();
};

#endif
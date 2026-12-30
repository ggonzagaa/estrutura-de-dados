/**
 * @file sistema.hpp
 * @brief Classe responsável por representar o sistema do programa
 * @author Gabriel Gonzaga Rocha
 * @version 1.0
 * 
 * Essa classe armazena os atributos e métodos que compõe o sistema, responsável por gerenciar
 * as ações e os clientes que são inclusos no programa, juntamente à todas operações realizadas
 * por eles.
 */
#include "cliente.hpp"
#include <string>
#ifndef sistema_HPP
#define sistema_HPP

class sistema{
    private:

    vetor<cliente*> _clientes;                  ///< vetor de clientes que pertencem ao sistema

    vetor<acao*> _acoes_bolsa;                  ///< vetor de ações que pertencem ao sistema

    vetor<acao*> _acoes_ordenadas_RET;          ///< vetor que contém as mesmas ações de @_acoes_bolsa, ordenadas pela metrica RET
    vetor<acao*> _acoes_ordenadas_AVGRET;       ///< vetor que contém as mesmas ações de @_acoes_bolsa, ordenadas pela metrica AVGRET
    vetor<acao*> _acoes_ordenadas_STAB;         ///< vetor que contém as mesmas ações de @_acoes_bolsa, ordenadas pela metrica STAB
    vetor<acao*> _acoes_ordenadas_CONS;         ///< vetor que contém as mesmas ações de @_acoes_bolsa, ordenadas pela metrica CONS

    float _pesos[4];                              ///< array de pesos preenchidos na consulta              
    bool _metricas[4];                          ///< array de métricas preenchidas na consulta

    /**
     * @brief Para execução do programa, foi tomado _estratégia como a variável que identifica qual estratégia
     * de ordenação será utilizada. Dessa forma, o valor 0 representa Estratégia imediata e 1 representa
     * Estratégia sob demanda, a serem avaliados na Análise Experimental.
     */
    int _estrategia;

    /**
     * @brief funções de comparação são passadas como parâmetro para o algoritmo de ordenação,
     *        são responsáveis por informar ao algoritmo a partir de qual atributo cada vetor
     *        deve ser ordenado
     * @param acao1 primeira ação a ser comparada
     * @param acao2 segunda ação a ser comparada
     * @return retorna se uma ação é maior do que a outra no atributo em questão
     */
    static bool compara_id_acao(acao* acao1, acao* acao2);
    static bool compara_global_score_acao(acao* acao1, acao* acao2);
    static bool compara_score_RET(acao* acao1, acao* acao2);
    static bool compara_score_AVGRET(acao* acao1, acao* acao2);
    static bool compara_score_STAB(acao* acao1, acao* acao2);
    static bool compara_score_CONS(acao* acao1, acao* acao2);


    /**
     * @brief define a pontuação global de todas as ações do sistema com base na ordenação dos vetores
     *        previamente ordenados por métricas
     */    
    void define_global_score_acoes();

    public:

    /**
     * @brief Construtor do sistema, inicializa todas as metricas e pesos com o valor 0
     */
    sistema();

    ~sistema();
    /**
     * @brief getter de cliente no sistema
     * @param id identificador do cliente que se deseja buscar
     * @return retorna o endereço de memória do cliente desejado
     */
    cliente* get_cliente(int id);

    /**
     * @brief getter do vetor de métricas
     * @return retorna o endereço de memória para o array de métricas do sistema
     */
    bool* get_metricas();

    /**
     * @brief adiciona um cliente ao vetor de clientes do sistema
     * @param new_cliente cliente que se deseja adicionar ao sistema
     */
    void add_new_cliente(cliente* new_cliente);

    /**
     * @brief remove um cliente do sistema
     * @param removed_id identificador do usuario a ser removido
     */
    void remove_cliente(int removed_id);

    /**
     * @brief adiciona uma ação ao vetor de ações do sistema
     * @param new_acao ação que se deseja adicionar ao sistema
     */
    void add_acao(acao* new_acao);

    /**
     * @brief adiciona uma cotação a uma das ações que pertencem ao sistema
     * @param id_acao identificador da ação que se deseja adicionar uma cotação
     * @param preco valor da cotação a ser adicionada
     */
    void add_cotacao_acao(int id_acao, float preco);

    /**
     * @brief adiciona uma ação à carteira de um cliente
     * @param id_cliente identificador do cliente a que se deseja atribuir a ação
     * @param id_acao identificador da acao a ser adicionada
     */
    void add_acao_carteira_cliente(int id_cliente, int id_acao);

    /**
     * @brief remove uma ação da carteira do cliente
     * @param id_cliente identificador do cliente que se deseja remover a ação
     * @param id_acao identificador da ação a ser removida da carteira do cliente
     */
    void remove_acao_carteira_cliente(int id_cliente, int id_acao);
    
    /**
     * @brief verifica se a métrica passada para consulta foi adicionada ao sistema
     * @param metrica_inserida metrica inserida para consulta
     * @return 1 caso a métrica exista, 0 caso contrário
     */
    bool checa_existencia_metrica(std::string metrica_inserida);

    /**
     * @brief define quais métricas serão usadas pelo sistema
     * @param metrica métrica a ser adicionada no array de metricas do sistema
     *        sendo métricas aceitas: RET, AVGRET, STAB, CONS
     */
    void define_metricas(std::string metrica);

    /**
     * @brief define o peso relacionado a cada uma das métricas no momento da consulta
     * @param metrica_inserida métrica a ser usada na consulta
     * @param peso peso referente à métrica inserida
     */
    void define_pesos(std::string metrica_inserida, float peso);

    /**
     * @brief redefine todas as posições do array de pesos para o valor 0 para
     *        que seja realizado uma nova consulta
     */
    void zerar_pesos();

    /**
     * @brief ordena os vetores de ações ordenadas com base nas métricas definidas no vetor _metricas 
     */
    void ordena_acoes_metricas();

    /**
     * @brief realiza uma consulta no sistema
     * @param id_consulta identificador da consulta realizada
     * @param id_cliente identificador do cliente que realizou a consulta
     * @param n numero de ações melhores/piores a ser retornado
     * @return retorna as n melhores e n piores ações que um cliente possui em sua carteira
     */
    void executar_consulta(int id_consulta, int id_cliente, int n);

    /**
     * @brief define qual estratégia de interpretação e ordenação das ações será utilizada
     * pelo sistema, sendo imediata quando (estrategia == 0) e sob demanda quando (estrategia == 1)
     * @param estrategia tipo da estratégia a ser usado
     */
    void set_estrategia(int estrategia);

};

#endif
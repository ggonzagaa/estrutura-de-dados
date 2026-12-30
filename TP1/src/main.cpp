#include <iostream>
#include <string>
#include "../include/sistema.hpp"

int main() {

    sistema sis;
    std::string token;

    while (std::cin >> token) {
        
        if (token == "M") {
            int w;
            std::cin >> w;
            acao::_w_parameter = w;
        }
        else if(token == "RET") sis.define_metricas("RET");
        else if(token == "AVGRET") sis.define_metricas("AVGRET");
        else if(token =="STAB") sis.define_metricas("STAB");
        else if(token =="CONS") sis.define_metricas("CONS");
        
        else if (token == "A") {
            int id_acao;
            std::cin >> id_acao;
            
            acao* nova_acao = new acao(id_acao, acao::_w_parameter);
            sis.add_acao(nova_acao);
        }
        
        else if (token == "U") {
            int id_cliente;
            std::cin >> id_cliente;
            
            cliente* novo_cliente = new cliente(id_cliente);
            sis.add_new_cliente(novo_cliente);
        }

//----------------------------------------------------

        else if (token == "P") {
            int id_acao;
            float preco;
            std::cin >> id_acao >> preco;
            sis.add_cotacao_acao(id_acao, preco);

        }
        
        else if (token == "B") {
            int id_cliente, id_acao;
            std::cin >> id_cliente >> id_acao;
            sis.add_acao_carteira_cliente(id_cliente, id_acao);
        }

        else if (token == "V") {
            int id_cliente, id_acao;
            std::cin >> id_cliente >> id_acao;
            
            sis.remove_acao_carteira_cliente(id_cliente, id_acao);
        }
        
        else if (token == "Q") {
            int id_consulta, id_cliente, n, m;
            std::cin >> id_consulta >> id_cliente >> n >> m;

            sis.zerar_pesos();
            for (int i = 0; i < m; i++) {
                std::string metrica;
                float peso;
                std::cin >> metrica >> peso;
                if(sis.checa_existencia_metrica(metrica)) sis.define_pesos(metrica, peso);
            }
            
            sis.executar_consulta(id_consulta, id_cliente, n);
        }
        
        else{
            std::cout<< "O token inserido é invalido" << std::endl;
            continue;
        }
    }


    return 0;
}
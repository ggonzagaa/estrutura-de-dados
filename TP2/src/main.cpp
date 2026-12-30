#include <iostream>
#include <sstream>
#include "../include/sistema.hpp"

int main() {
    sistema sis;
    std::string linha;

    while (std::getline(std::cin, linha)) {
        std::stringstream ss(linha);
        std::string comando;
        ss >> comando;
        if(comando == "A"){
            char tipo_representacao;
            ss >> tipo_representacao;
            sis.trocar_representacao(tipo_representacao);
        }
        else if(comando == "T"){
            std::string nome_tema;
            char tipo_tema;
            ss>>nome_tema>>tipo_tema;
            sis.cadastra_tema(nome_tema,tipo_tema);
        }
        else if (comando == "U"){
            std::string nome;
            int idade;
            ss >> nome >> idade;
            vetor<int> id_temas;
            int id_tema;
            while (ss >> id_tema) {
                id_temas.push_back(id_tema);
            }
            sis.cadastra_usuario(nome, idade, id_temas);
        }
        else if(comando == "S"){
            int id_user_1,id_user_2;
            ss>>id_user_1>>id_user_2;
            sis.seguir(id_user_1,id_user_2);
        }
        else if(comando== "R"){
            int id_user_1,id_user_2;
            ss>>id_user_1>>id_user_2;
            sis.remover_seguimento(id_user_1,id_user_2);
        }
        else if(comando == "LT"){
            int id_usuario;
            ss>>id_usuario;
            sis.consultar_temas(id_usuario);
        }
        else if(comando == "LC"){
            int id_usuario;
            ss>>id_usuario;
            sis.consultar_seguidores(id_usuario);
        }
        else if(comando == "LS"){
            int id_usuario;
            ss>>id_usuario;
            sis.consultar_seguidos(id_usuario);
        }
        else if(comando == "LA"){
            int id_usuario;
            ss>>id_usuario;
            sis.consultar_amigos(id_usuario);
        }
        else if(comando == "Q"){
            int id_user_1,id_user_2;
            ss>>id_user_1>>id_user_2;
            sis.consultar_relacao(id_user_1,id_user_2);
        }
        else if(comando == "G"){
            int id_user,id_tema;
            ss>>id_user>>id_tema;
            sis.consultar_interesse(id_user,id_tema);
        }
        else if(comando == "F"){
            int id_tema;
            ss>>id_tema;
            sis.consultar_popularidade(id_tema);
        }
        else{
            std::cout<<"O comando inserido é invalido"<<std::endl;
        }
    }   
    return 0;
}
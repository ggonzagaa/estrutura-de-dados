#include "../include/sistema.hpp"
#include <cassert>

sistema::sistema(){}
sistema::~sistema(){}

void sistema::preenche_temas_usuario(vetor<tema*>& temas_user, vetor<int> id_temas){

    for(int i=0; i< id_temas.get_size(); i++){
        int id_tema_adicionado = id_temas.get(i);
        tema* tema_adicionado = _dicionario.get_tema(id_tema_adicionado);
        temas_user.push_back(tema_adicionado);
    }
    return;
}
void sistema::cadastra_usuario(std::string nome, int idade, vetor<int> id_temas) {
    assert(!nome.empty() && idade >= 0);

    user* novo_user = new user(nome, idade);
    preenche_temas_usuario(novo_user->get_temas(), id_temas);
    _dicionario.add_user(novo_user);

    int id = novo_user->get_id();

    int pos_social = _grafo_social.get_num_vertices();
    int pos_temas  = _grafo_temas.get_num_vertices();

    No* no_user_grafo_social = new No(id, 0, pos_social);
    No* no_user_grafo_temas  = new No(id, 0, pos_temas);
    _grafo_social.cadastrar_vertice(no_user_grafo_social);
    _grafo_temas.cadastrar_vertice(no_user_grafo_temas);

    _dicionario.add_no_user_grafo_social(no_user_grafo_social);
    _dicionario.add_no_user_grafo_temas(no_user_grafo_temas);

    for (int i = 0; i < id_temas.get_size(); i++) {
    No* no_tema = _dicionario.get_tema_grafo_temas(id_temas.get(i));
    _grafo_temas.adicionar_aresta(no_user_grafo_temas, no_tema, false);
    }

    std::cout<< "U "<< id<< std::endl;
}

void sistema::cadastra_tema(std::string nome, char tipo_tema){
    assert(!nome.empty() && (tipo_tema == 'A'|| tipo_tema == 'P'));
    tema* novo_tema = new tema(nome, tipo_tema);
    _dicionario.add_tema(novo_tema);

    int id_tema = novo_tema->get_id();
    int pos_temas = _grafo_temas.get_num_vertices();
    No* no_tema_grafo_temas = new No(id_tema, 1, pos_temas);

    _grafo_temas.cadastrar_vertice(no_tema_grafo_temas);
    _dicionario.add_no_tema_grafo_temas(no_tema_grafo_temas);

    std::cout<< "T "<< novo_tema->get_id()<< std::endl;
}

void sistema::seguir(int id_user_1, int id_user_2){
    assert(id_user_1 >= 0 && id_user_2 >= 0);

    user* user_1 = _dicionario.get_user(id_user_1);
    user* user_2 = _dicionario.get_user(id_user_2);
    No* no_user_1 = _dicionario.get_user_grafo_social(id_user_1);
    No* no_user_2 = _dicionario.get_user_grafo_social(id_user_2);

    _grafo_social.adicionar_aresta(no_user_1, no_user_2, true);
    std::cout<< "S "<< user_1->get_nome() << " " << user_2->get_nome()<< std::endl;
}

void sistema::remover_seguimento(int id_user_1, int id_user_2){
    assert(id_user_1 >= 0 && id_user_2 >= 0);

    No* no_user_1 = _dicionario.get_user_grafo_social(id_user_1);
    No* no_user_2 = _dicionario.get_user_grafo_social(id_user_2);

    _grafo_social.remover_aresta(no_user_1, no_user_2, true);
    std::cout<< "R "<< _dicionario.get_user(id_user_1)->get_nome()<< " "<< _dicionario.get_user(id_user_2)->get_nome()<<std::endl;
}

void sistema::trocar_representacao(char tipo_representacao){
    assert(tipo_representacao == 'L' || tipo_representacao == 'M');

    _grafo_social.troca_representacao(tipo_representacao, true);
    _grafo_temas.troca_representacao(tipo_representacao, false);

    std::cout<< "A "<< tipo_representacao<< std::endl;
}
void sistema::consultar_temas(int id_user){
    assert(id_user >=0);

    user* user_pesquisado = _dicionario.get_user(id_user);
    vetor<tema*> temas_user;

    std::cout<< "LT " << user_pesquisado->get_nome();

    int num_temas = user_pesquisado->get_temas().get_size(); 
    if(num_temas == 0){
        std::cout<<std::endl;
        return;
    }
    std::cout<< " ";

    for(int i = 0; i < num_temas; i++){
        temas_user.push_back(user_pesquisado->get_temas().get(i));
    } 

    temas_user.insertionsort(compara_id_tema);

    for(int i=0; i< num_temas; i++){
        std::cout<< temas_user.get(i)->get_nome();

        if(i< num_temas - 1){
            std::cout<< " ";
        }
    }
    std::cout<<std::endl;

}
void sistema::consultar_seguidos(int id_user){
    assert(id_user >=0);

    user* usuario_consultado = _dicionario.get_user(id_user);
    No* no_usuario_consultado = _dicionario.get_user_grafo_social(id_user);
    vetor<No*> nos_seguidos_usuario = _grafo_social.retorna_nos_seguidos(no_usuario_consultado);
    vetor<user*> seguidos_usuario;

    std::cout<< "LS " << usuario_consultado->get_nome();

    if(nos_seguidos_usuario.get_size()==0){
        std::cout<<std::endl;
        return;
    }
    std::cout<< " ";

    for(int i = 0; i< nos_seguidos_usuario.get_size(); i++){
        int id_no_seguido = nos_seguidos_usuario.get(i)->get_id();
        seguidos_usuario.push_back(_dicionario.get_user(id_no_seguido));

    }

    seguidos_usuario.insertionsort(compara_id_usuario);

    for(int i = 0; i<seguidos_usuario.get_size(); i++){
        std::cout<< seguidos_usuario.get(i)->get_nome();

        if (i < seguidos_usuario.get_size() - 1){
            std::cout << " ";
        }
    }
    std::cout<<std::endl;

}

void sistema::consultar_seguidores(int id_user){
    assert(id_user >=0);

    user* usuario_consultado = _dicionario.get_user(id_user);
    No* no_usuario_consultado = _dicionario.get_user_grafo_social(id_user);
    vetor<No*> nos_seguidores_usuario = _grafo_social.retorna_nos_seguidores(no_usuario_consultado);
    vetor<user*> seguidores_usuario;

    std::cout<< "LC " << usuario_consultado->get_nome();
    if(nos_seguidores_usuario.get_size()==0){
        std::cout<<std::endl;
        return;
    }
    std::cout<< " ";

    for(int i = 0; i< nos_seguidores_usuario.get_size(); i++){
        int id_no_seguidor = nos_seguidores_usuario.get(i)->get_id();
        seguidores_usuario.push_back(_dicionario.get_user(id_no_seguidor));

    }

    seguidores_usuario.insertionsort(compara_id_usuario);

    for(int i = 0; i<seguidores_usuario.get_size(); i++){
        std::cout<< seguidores_usuario.get(i)->get_nome();

        if (i < seguidores_usuario.get_size() - 1){
            std::cout << " ";
        }
    }
    std::cout<<std::endl;

}

void sistema::consultar_amigos(int id_user){
    assert(id_user >=0);

    user* usuario_consultado = _dicionario.get_user(id_user);
    No* no_usuario_consultado = _dicionario.get_user_grafo_social(id_user);

    vetor<No*> nos_seguidos_usuario = _grafo_social.retorna_nos_seguidos(no_usuario_consultado);
    vetor<No*> nos_seguidores_usuario = _grafo_social.retorna_nos_seguidores(no_usuario_consultado);
    vetor<user*> amigos_usuario;

    for(int i = 0; i < nos_seguidos_usuario.get_size(); i++){
        for(int j = 0; j < nos_seguidores_usuario.get_size(); j++){
            if(nos_seguidos_usuario.get(i)->get_pos_global() == nos_seguidores_usuario.get(j)->get_pos_global()){
                amigos_usuario.push_back(_dicionario.get_user(nos_seguidos_usuario.get(i)->get_id()));
                break;
            }
        }
    }
    std::cout << "LA " << usuario_consultado->get_nome();
    if (amigos_usuario.get_size() == 0){
        std::cout<<std::endl;
        return;
    }
    std::cout<<" ";
    amigos_usuario.insertionsort(compara_id_usuario);

    for(int i = 0; i < amigos_usuario.get_size(); i++){
        std::cout << amigos_usuario.get(i)->get_nome();

        if (i < amigos_usuario.get_size() - 1){
            std::cout << " ";
        }
    }
    std::cout << std::endl; 
}
void sistema::consultar_relacao(int id_user_1, int id_user_2){
    assert(id_user_1 >= 0 && id_user_2 >= 0);

    user* usuario_1 = _dicionario.get_user(id_user_1);
    user* usuario_2 = _dicionario.get_user(id_user_2);
    No* no_usuario_1 = _dicionario.get_user_grafo_social(id_user_1);
    No* no_usuario_2 = _dicionario.get_user_grafo_social(id_user_2);
    int relacao = _grafo_social.verifica_relacao(no_usuario_1, no_usuario_2);

    std::cout<< "Q "<<usuario_1->get_nome()<< " "<< usuario_2->get_nome()<<" "<< relacao<<std::endl;
}

void sistema::consultar_interesse(int id_user, int id_tema){
    assert(id_user >= 0 && id_tema >= 0);

    user* usuario = _dicionario.get_user(id_user);
    tema* tema = _dicionario.get_tema(id_tema);
    No* no_usuario = _dicionario.get_user_grafo_temas(id_user);
    No* no_tema = _dicionario.get_tema_grafo_temas(id_tema);
    int relacao = _grafo_temas.verifica_relacao(no_usuario, no_tema);

    if(relacao == 0){
        std::cout<< "G "<<usuario->get_nome()<<" "<< tema->get_nome()<<" "<< 0 <<std::endl;
    } else{
        std::cout<< "G "<<usuario->get_nome()<<" "<< tema->get_nome()<<" "<< 1 <<std::endl;
    }
}
void sistema::consultar_popularidade(int id_tema){
    assert(id_tema >= 0);

    tema* tema_consultado = _dicionario.get_tema(id_tema);
    No* no_tema_consultado = _dicionario.get_tema_grafo_temas(id_tema);

    vetor<No*> nos_interessados_tema = _grafo_temas.retorna_nos_seguidores(no_tema_consultado);
    int popularidade = nos_interessados_tema.get_size();

    std::cout<< "F "<< tema_consultado->get_nome()<< " "<< popularidade<< std::endl;
}

bool sistema::compara_id_usuario(user* user_1, user* user_2){
    return user_1->get_id() < user_2->get_id();
}
bool sistema::compara_id_tema(tema* tema_1, tema* tema_2) {
    return tema_1->get_id() < tema_2->get_id();
}
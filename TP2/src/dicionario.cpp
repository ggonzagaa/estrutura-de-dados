#include "../include/dicionario.hpp"

dicionario::dicionario(){}

dicionario::~dicionario() {
    for(int i = 0; i < _users.get_size(); i++) {
        delete _users.get(i);
    }
    for(int i = 0; i < _temas.get_size(); i++) {
        delete _temas.get(i);
    }
    for(int i = 0; i < _nos_users_grafo_social.get_size(); i++) {
        delete _nos_users_grafo_social.get(i);
    }
    for(int i = 0; i < _nos_users_grafo_temas.get_size(); i++) {
        delete _nos_users_grafo_temas.get(i);
    }
    for(int i = 0; i < _nos_temas_grafo_temas.get_size(); i++) {
        delete _nos_temas_grafo_temas.get(i);
    }    
}

user* dicionario::get_user(int id){
    return _users.get(id);
}
tema* dicionario::get_tema(int id){
    return _temas.get(id);
}
No* dicionario::get_user_grafo_social(int id){
    return _nos_users_grafo_social.get(id);
}
No* dicionario::get_user_grafo_temas(int id){
    return _nos_users_grafo_temas.get(id);
}
No* dicionario::get_tema_grafo_temas(int id){
    return _nos_temas_grafo_temas.get(id);
}

void dicionario::add_tema(tema* tema){
    _temas.push_back(tema);
}
void dicionario::add_user(user* user){
    _users.push_back(user);
}
void dicionario::add_no_user_grafo_social(No* user_social){
    _nos_users_grafo_social.push_back(user_social);
}
void dicionario::add_no_user_grafo_temas(No* user_tema){
    _nos_users_grafo_temas.push_back(user_tema);
}
void dicionario::add_no_tema_grafo_temas(No* tema_grafo_temas){
    _nos_temas_grafo_temas.push_back(tema_grafo_temas);
}
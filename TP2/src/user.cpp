#include "../include/user.hpp"

int user::prox_id = 0;

user::user(std::string nome, int idade){
    _nome = nome;
    _idade = idade;
    _id = user::prox_id++;
}
user::user(){
    _nome = nullptr;
    _idade = -1;
    _id = -1;
}
int user::get_id(){
    return _id;
}
int user::get_idade(){
    return _idade;
}
std::string user::get_nome(){
    return _nome;
}
vetor<tema*>& user::get_temas(){
    return _temas;
}
void user::resetar_ids(){
    user::prox_id = 0;
}
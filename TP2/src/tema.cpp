#include "../include/tema.hpp"

int tema::prox_id = 0;

tema::tema(std::string nome, char tipo){
    _id = tema::prox_id++;
    _nome = nome;
    _tipo = tipo;
}
tema::tema(){
    _id = -1;
    _nome = "";
    _tipo = -1;
}

int tema::get_id(){
    return _id;
}
std::string tema::get_nome(){
    return _nome;
}
char tema::get_tipo(){
    return _tipo;
}
void tema::resetar_ids(){
    tema::prox_id = 0;
}
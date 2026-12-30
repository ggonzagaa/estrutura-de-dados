#include "../include/cliente.hpp"
#include<iostream>
#include<cmath>

//CONSTRUTORES E DESTRUTORES----------

cliente::cliente(int id){
    _id = id;
}

//-----------------------------------

//GETTERS E SETTERS------------------
vetor<acao*>& cliente::get_acoes(){
    return _acoes;
}
int cliente::get_id(){
    return _id;
}


//-----------------------------------

//OUTROS METODOS---------------------

void cliente::buy_acao(acao* new_acao){
    _acoes.push_back(new_acao);
}
void cliente::sell_acao(acao* removed_acao){
    for(int i = 0; i < _acoes.get_size(); i++){
        if(_acoes.get(i)->get_id() == removed_acao->get_id()){
            _acoes.remove(i);
            break;
        }
    }
}
//-----------------------------------

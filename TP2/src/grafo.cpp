#include <iostream>
#include "../include/grafo.hpp"
#include "../include/dicionario.hpp"

No::No(int id, int tipo, int pos_global){
    _id = id;
    _tipo = tipo;
    _pos_global = pos_global;
}
No::No(){
    _id = -1;
    _tipo = -1;
    _pos_global = -1;
}
int No::get_id(){ 
    return _id; 
}
int No::get_tipo(){
    return _tipo; 
}
int No::get_pos_global(){
    return _pos_global;
}
grafo::grafo() {
    _num_vertices = 0;
    _tipo = ' ';
}
grafo::grafo(char tipo){
    _num_vertices = 0;
    _tipo = tipo;
}
grafo::~grafo(){
}
int grafo::get_num_vertices() {
    return _num_vertices;
}

int grafo::cadastrar_vertice(No* novo_no) {
    int pos_global = _num_vertices;
    _vertices_do_grafo.push_back(novo_no);

    if (_tipo == 'L') { 
        vetor<No*> nova_lista;
        _listas.push_back(nova_lista);
    } 
    else if (_tipo == 'M') { 
        for (int i = 0; i < _num_vertices; i++) {
            _matriz.get(i).push_back(0);
        }
        vetor<int> nova_linha;
        for (int i = 0; i <= _num_vertices; i++) {
            nova_linha.push_back(0);
        }
        _matriz.push_back(nova_linha);
    }

    _num_vertices++;
    return pos_global;
}
void grafo::adicionar_aresta(No* origem, No* destino, bool direcionado){
    int pos_origem = origem->get_pos_global();
    int pos_destino = destino->get_pos_global();

    if (_tipo == 'L') { // LISTA
        _listas.get(pos_origem).push_back(destino);
        if (!direcionado) {
            _listas.get(pos_destino).push_back(origem);
        }
    } 
    else if (_tipo == 'M') { // MATRIZ
        _matriz.get(pos_origem).get(pos_destino) = 1;
        if (!direcionado) {
            _matriz.get(pos_destino).get(pos_origem) = 1;
        }
    }
}
void grafo::remover_aresta(No* origem, No* destino, bool direcionado){
    int pos_origem = origem->get_pos_global();
    int pos_destino = destino->get_pos_global();

    if (_tipo == 'L') { // LISTA
        for (int i = 0; i < _listas.get(pos_origem).get_size(); i++) {
            if (_listas.get(pos_origem).get(i)->get_pos_global() == pos_destino) {
                _listas.get(pos_origem).remove(i);
                break;
            }
        }
        if (!direcionado) {
            vetor<No*>& lista_destino = _listas.get(pos_destino);
            for (int i = 0; i < lista_destino.get_size(); i++) {
                if (lista_destino.get(i)->get_pos_global() == pos_origem) {
                    lista_destino.remove(i);
                    break;
                }
            }
        }
    } 
    else if (_tipo == 'M') { // MATRIZ
        _matriz.get(pos_origem).get(pos_destino) = 0;
        if (!direcionado) {
            _matriz.get(pos_destino).get(pos_origem) = 0;
        }
    }
}
void grafo::troca_representacao(char tipo, bool direcionado){
    if(_tipo == tipo){
        return;
    }
    if(tipo == 'L'){ //matriz para lista
        _tipo = 'L';
        vetor<vetor<No*>> novas_listas;

        for(int i=0; i<_num_vertices; i++){
            vetor<No*> lista_vazia;
            novas_listas.push_back(lista_vazia);
        }
        for(int i=0; i< _num_vertices; i++){
            for(int j=0; j<_num_vertices; j++){
                if(_matriz.get(i).get(j) == 1){
                    No* no_adicionado = _vertices_do_grafo.get(j);
                    novas_listas.get(i).push_back(no_adicionado);
                }
            }
        }
        _listas = novas_listas;
        _matriz.clean();

    } else if(tipo == 'M'){ //lista para matriz
        _tipo = 'M';
        vetor<vetor<int>> nova_matriz;

        for(int i=0; i<_num_vertices; i++){
            vetor<int> nova_linha;
            for(int j=0; j<_num_vertices; j++){
                nova_linha.push_back(0);
            }
            nova_matriz.push_back(nova_linha);
        }
        for(int i = 0; i < _num_vertices; i++){
            vetor<No*>& lista = _listas.get(i);
            for(int j = 0; j < lista.get_size(); j++){
                int pos = lista.get(j)->get_pos_global();
                nova_matriz.get(i).get(pos) = 1;
            }
        }

        _matriz = nova_matriz;
        _listas.clean();
    }
}
vetor<No*> grafo::retorna_nos_seguidos(No* no){
    vetor<No*> nos_seguidos;
    int pos_global = no->get_pos_global();
    if(_tipo == 'L'){
        vetor<No*>& lista = _listas.get(pos_global);
        for(int i = 0; i < lista.get_size(); i++){
            nos_seguidos.push_back(lista.get(i));
        }
    } else if( _tipo == 'M'){
        for(int i = 0; i<_num_vertices; i++){
            if(_matriz.get(pos_global).get(i) == 1){
                No* no_associado = _vertices_do_grafo.get(i);
                nos_seguidos.push_back(no_associado);
            }
        }
    }
    return nos_seguidos;
}
vetor<No*> grafo::retorna_nos_seguidores(No* no){
    vetor<No*> nos_seguidores;
    int pos_global = no->get_pos_global();
    
    if(_tipo == 'L'){
        for(int i=0; i< _listas.get_size(); i++){
            vetor<No*>& lista = _listas.get(i);
            for(int j=0; j<lista.get_size(); j++){
                if(i == pos_global) continue;
                if(lista.get(j)->get_pos_global() == pos_global){
                    nos_seguidores.push_back(_vertices_do_grafo.get(i));
                    break;
                }
            }
        }
    } else if(_tipo == 'M'){
        for(int i = 0; i <  _num_vertices; i++){
            if (_matriz.get(i).get(pos_global) ==1){
                nos_seguidores.push_back(_vertices_do_grafo.get(i));
            }
        }
    }
    return nos_seguidores;
}

int grafo::verifica_relacao(No* no_1, No* no_2){
    int pos_global_1 = no_1->get_pos_global();
    int pos_global_2 = no_2->get_pos_global();

    if(_tipo == 'L'){
        bool seguimento[2];
        seguimento[0] = false;
        seguimento[1] = false;
        vetor<No*>& lista_1 = _listas.get(pos_global_1);
        for(int i=0; i< lista_1.get_size(); i++){
            if(lista_1.get(i)->get_pos_global() == pos_global_2){
                seguimento[0] = true;
                break;
            }
        }
        vetor<No*>& lista_2 = _listas.get(pos_global_2);
        for(int i=0; i< lista_2.get_size(); i++){
            if(lista_2.get(i)->get_pos_global() == pos_global_1){
                seguimento[1] = true;
                break;
            }
        }
        if((seguimento[0]==true)&& seguimento[1]==true) return 3;
        else if(seguimento[0] == true) return 1;
        else if(seguimento[1] == true) return 2;
        else return 0;
    } else if(_tipo == 'M'){
        if((_matriz.get(pos_global_1).get(pos_global_2) == 1)&&(_matriz.get(pos_global_2).get(pos_global_1) == 1)) return 3;
        else if(_matriz.get(pos_global_1).get(pos_global_2) == 1) return 1;
        else if(_matriz.get(pos_global_2).get(pos_global_1) == 1) return 2;
        else return 0;
    }
    return 0;
}
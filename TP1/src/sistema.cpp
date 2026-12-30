#include "../include/sistema.hpp"
#include<iostream>
#include <iomanip>
#include <cassert>
//CONSTRUTORES E DESTRUTORES----------

sistema::sistema(){
    _estrategia = 0;
    for(int i=0; i<4; i++){
        _metricas[i]=0;
        _pesos[i]=0.0f;
    }
}

sistema::~sistema(){
    for (int i = 0; i < _clientes.get_size(); i++) {
        delete _clientes.get(i);
    }

    for (int i = 0; i < _acoes_bolsa.get_size(); i++) {
        delete _acoes_bolsa.get(i);
    }
}
//-----------------------------------

//GETTERS E SETTERS------------------
cliente* sistema::get_cliente(int id){
    assert(id >=0);
    for(int i = 0; i < _clientes.get_size(); i++){
        if(_clientes.get(i)->get_id() == id){
            return _clientes.get(i);
        }
    }
    return nullptr;
}
bool* sistema::get_metricas(){
    return _metricas;
}

//-----------------------------------

//METODOS DE COMPARAÇÃO--------------

bool sistema:: compara_id_acao(acao* acao1, acao* acao2){
    return acao1->get_id() > acao2->get_id();
}
bool sistema::compara_global_score_acao(acao* acao1, acao* acao2){
    if (acao1->get_global_score() == acao2->get_global_score()) {
        return acao1->get_id() < acao2->get_id(); 
    }
    return acao1->get_global_score() > acao2->get_global_score();
}
bool sistema::compara_score_RET(acao* acao1, acao* acao2){
    if (acao1->RETw() == acao2->RETw()) {
        return acao1->get_id() < acao2->get_id(); 
    }
    return acao1->RETw()>acao2->RETw();
}
bool sistema::compara_score_AVGRET(acao* acao1, acao* acao2){
    if (acao1->AVGRETw() == acao2->AVGRETw()) {
        return acao1->get_id() < acao2->get_id(); 
    }
    return acao1->AVGRETw()>acao2->AVGRETw();
}
bool sistema::compara_score_STAB(acao* acao1, acao* acao2){
    if (acao1->STABw() == acao2->STABw()) {
        return acao1->get_id() < acao2->get_id(); 
    }
    return acao1->STABw() > acao2->STABw();
}
bool sistema::compara_score_CONS(acao* acao1, acao* acao2){
    if (acao1->CONSw() == acao2->CONSw()) {
        return acao1->get_id() < acao2->get_id(); 
    }
    return acao1->CONSw()>acao2->CONSw();
}

//-----------------------------------

//CLIENTES---------------------------
void sistema::add_new_cliente(cliente* new_cliente){
    assert(new_cliente != nullptr);

    _clientes.push_back(new_cliente);
}
void sistema::remove_cliente(int removed_id){
    for(int i=0; i<_clientes.get_size(); i++){
        if(_clientes.get(i)->get_id()== removed_id){
            _clientes.remove(i);
            break;
        }
    }
}

//-----------------------------------

//AÇÕES------------------------------

void sistema::add_acao(acao* new_acao){
    assert(new_acao != nullptr);

    _acoes_bolsa.push_back(new_acao);
    if(_metricas[0] == 1) _acoes_ordenadas_RET.push_back(new_acao);
    if(_metricas[1] == 1) _acoes_ordenadas_AVGRET.push_back(new_acao);
    if(_metricas[2] == 1) _acoes_ordenadas_STAB.push_back(new_acao);
    if(_metricas[3] == 1) _acoes_ordenadas_CONS.push_back(new_acao);
}

void sistema::add_cotacao_acao(int id_acao, float preco){
    assert(id_acao >=0);
    assert(preco > 0);
    _acoes_bolsa.get(id_acao)->register_quotation(preco);
    if(_estrategia == 0){
        ordena_acoes_metricas();
    }
}

void sistema::add_acao_carteira_cliente(int id_cliente, int id_acao){
    assert(id_cliente>=0);
    assert(id_acao >=0);

    acao* new_acao = nullptr;

    for(int i=0; i<_acoes_bolsa.get_size(); i++){
        if(_acoes_bolsa.get(i)->get_id() == id_acao){
            new_acao = _acoes_bolsa.get(i);
            break;
        }
    }
    cliente* cliente = get_cliente(id_cliente);
    cliente->buy_acao(new_acao);
}

void sistema::remove_acao_carteira_cliente(int id_cliente, int id_acao){
    assert(id_cliente>=0);
    assert(id_acao >=0);

    cliente* cliente = _clientes.get(id_cliente);
    vetor<acao*>& acoes_cliente = cliente->get_acoes();

    for(int i=0; i<acoes_cliente.get_size(); i++){
        if(acoes_cliente.get(i)->get_id() == id_acao){
            cliente->sell_acao(acoes_cliente.get(i));
            break;
        }
    }
}

//-----------------------------------

//OUTROS MÉTODOS---------------------

void sistema::define_metricas(std::string metrica_inserida){
    assert(!metrica_inserida.empty());

    if(metrica_inserida == "RET") _metricas[0] = 1;
    else if(metrica_inserida == "AVGRET") _metricas[1] = 1;
    else if(metrica_inserida == "STAB") _metricas[2] = 1;
    else if(metrica_inserida == "CONS") _metricas[3] = 1;
    else return;
}

void sistema::zerar_pesos(){
    for(int i=0; i<4; i++){
        _pesos[i] = 0.0f;
    }
}
void sistema::define_pesos(std::string metrica_inserida, float peso){
    assert(!metrica_inserida.empty());
    assert(peso>0.0f);
    if(metrica_inserida == "RET") _pesos[0] = peso;
    else if(metrica_inserida == "AVGRET") _pesos[1] = peso;
    else if(metrica_inserida == "STAB") _pesos[2] = peso;
    else if(metrica_inserida == "CONS") _pesos[3] = peso;
}

bool sistema::checa_existencia_metrica(std::string metrica_inserida){
    assert(!metrica_inserida.empty());

    if(metrica_inserida == "RET" && _metricas[0] == 1) return 1;
    else if(metrica_inserida == "AVGRET" && _metricas[1] == 1) return 1;
    else if(metrica_inserida == "STAB" && _metricas[2] == 1) return 1;
    else if(metrica_inserida == "CONS" && _metricas[3] == 1) return 1;
    else return 0;
}
void sistema::ordena_acoes_metricas(){
    if(_estrategia == 0){
        if(_metricas[0] == 1) _acoes_ordenadas_RET.insertionsort(compara_score_RET);
        if(_metricas[1] == 1) _acoes_ordenadas_AVGRET.insertionsort(compara_score_AVGRET);
        if(_metricas[2] == 1) _acoes_ordenadas_STAB.insertionsort(compara_score_STAB);
        if(_metricas[3] == 1) _acoes_ordenadas_CONS.insertionsort(compara_score_CONS);
    } else if (_estrategia == 1){
        if(_metricas[0] == 1) _acoes_ordenadas_RET.quicksort(compara_score_RET);
        if(_metricas[1] == 1) _acoes_ordenadas_AVGRET.quicksort(compara_score_AVGRET);
        if(_metricas[2] == 1) _acoes_ordenadas_STAB.quicksort(compara_score_STAB);
        if(_metricas[3] == 1) _acoes_ordenadas_CONS.quicksort(compara_score_CONS);
    }

}
void sistema::define_global_score_acoes(){

    int size = _acoes_bolsa.get_size();
        for(int i = 0; i < size; i++) {
            _acoes_bolsa.get(i)->set_global_score(0.0f);
        }

        if (_metricas[0] == 1) { 
            for(int i = 0; i < size; i++) {
                float pontos = (size - i) * _pesos[0];
                _acoes_ordenadas_RET.get(i)->add_global_score(pontos);
            }
        }
        if (_metricas[1] == 1) { 
            for(int i = 0; i < size; i++) {
                float pontos = (size - i) * _pesos[1];
                _acoes_ordenadas_AVGRET.get(i)->add_global_score(pontos);
            }
        }
        if (_metricas[2] == 1) { 
            for(int i = 0; i < size; i++) {
                float pontos = (size - i) * _pesos[2];
                _acoes_ordenadas_STAB.get(i)->add_global_score(pontos);
            }
        }
        if (_metricas[3] == 1) { 
            for(int i = 0; i < size; i++) {
                float pontos = (size - i) * _pesos[3];
                _acoes_ordenadas_CONS.get(i)->add_global_score(pontos);
            }
        }
}

void sistema::executar_consulta(int id_consulta, int id_cliente, int n) {
    assert((_estrategia == 0) || (_estrategia == 1));
    assert(id_cliente >=0);
    assert(id_consulta>= 0);
    assert(n > 0);

    if(_estrategia == 0){
        define_global_score_acoes();
    }
    else if(_estrategia == 1){
        ordena_acoes_metricas();
        define_global_score_acoes();
    }
    

    cliente* cliente = get_cliente(id_cliente);

    vetor<acao*>& acoes_cliente = cliente->get_acoes();

    int size = acoes_cliente.get_size();

    acoes_cliente.quicksort(compara_global_score_acao);

    static bool primeira_impressao = true; 

    std::cout << std::fixed << std::setprecision(2);
    for(int i=0; (i < n) && (i < size); i++){
        if (!primeira_impressao) {
            std::cout << "\r\n"; 
        }
        std::cout << "R " << id_consulta << " M " << i << " "
                  << acoes_cliente.get(i)->get_id() << " " 
                  << acoes_cliente.get(i)->get_global_score();
                  
        primeira_impressao = false;
    }
    for(int j = size - 1; (j >= size - n) && (j >= 0); j--){
        if (!primeira_impressao) {
            std::cout << "\r\n";
        }
        std::cout << "R " << id_consulta << " P " << (size-j-1) << " "
                  << acoes_cliente.get(j)->get_id() << " "
                  << acoes_cliente.get(j)->get_global_score();
                  
        primeira_impressao = false;
    }
}

void sistema::set_estrategia(int estrategia){
    assert(estrategia == 0 || estrategia == 1);
    _estrategia = estrategia;
}

//-----------------------------------
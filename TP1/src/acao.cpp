#include "../include/acao.hpp"
#include<iostream>
#include<cmath>

int acao::_w_parameter = 0;

//CONSTRUTORES E DESTRUTORES----------

acao::acao(int id, int w){
    _id = id;
    _w_parameter = w;
    _quotations = new float[w];
    _count_quotations = 0;
    _global_score = 0;

    for(int i = 0; i < w; i++) {
        _quotations[i] = 0.0;
    }
}
acao::acao(){
    _id = 0;
    _w_parameter = 0;
    _quotations = new float[1];
    _count_quotations = 0;
    _global_score = 0;
}
acao::~acao(){
    delete  []_quotations;
}
//-----------------------------------

//GETTERS E SETTERS------------------

int acao::get_id(){
    return _id;
}

float acao::get_global_score(){
    return _global_score;
}

void acao::set_global_score(float global_score){
    _global_score= global_score;
}
void acao::add_global_score(float pontos){
    _global_score += pontos;
}
float acao::get_quotation(int quotation_number){
    return _quotations[quotation_number];
}

void acao::register_quotation(float new_quotation){
    if(_count_quotations< _w_parameter){
        _quotations[_count_quotations] = new_quotation;
        _count_quotations++;
    } else{
        for(int i=0; i<_w_parameter-1; i++){
            _quotations[i] = _quotations[i+1];
        }
        _quotations[_w_parameter-1] = new_quotation;
    }

}

//-----------------------------------

//MÉTRICAS---------------------------

float acao::RETw(){
    return ((_quotations[_count_quotations-1]/_quotations[0]) - 1);
}

float acao::AVGRETw(){
    float sum = 0.0;

    for(int i=1; i<_count_quotations; i++){
        sum+= ((_quotations[i]/_quotations[i-1])-1);
    }
    
    float avgretw = (1.0f/(_count_quotations-1))*sum;
    return avgretw;
}

float acao::STABw(){
    float sum = 0.0f;
    float avgret = AVGRETw();
    for(int i=1; i<_count_quotations; i++){
        sum+= pow((((_quotations[i]/_quotations[i-1])-1.0f) - avgret),2);
    }

    float volw = sqrt(((1.0f/(_count_quotations-1))*sum));

    return (1.0f/(1.0f+volw));
}

float acao::CONSw(){
    float sum = 0.0f;
    
    for(int i=1; i<_count_quotations; i++){
        if(((_quotations[i]/_quotations[i-1])-1)>0) sum+=1.0f;
        else continue;
    }
    return ((1.0f/(_count_quotations-1))*sum);
}
//-----------------------------------
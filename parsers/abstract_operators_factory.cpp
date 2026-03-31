#include "abstract_operators_factory.h"

AbstractOperatorsFactory::AbstractOperatorsFactory(int queueSize) : m_queueSize{queueSize}{}

AbstractOperatorsFactory::~AbstractOperatorsFactory(){
    if(m_operators){
        for(uint16_t id : m_operators->keys()){
            delete m_operators->value(id);
        }
        delete m_operators;
    }    
}
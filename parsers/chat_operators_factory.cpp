#include "chat_operators_factory.h"

ChatOperatorsFactory::ChatOperatorsFactory(int queueSize) : AbstractOperatorsFactory(queueSize){}

QMap<uint16_t, AbstractAbonentOperator*>* ChatOperatorsFactory::build(){
    if(m_operators == nullptr){
        m_operators = new QMap<uint16_t, AbstractAbonentOperator*>;
        m_operators->insert(1, new ChatAbonentOperator(m_queueSize));
        for(uint16_t i = 0; i < MSG::MAX_USERS; ++i){
            m_operators->insert(i + static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_1), new ChatAbonentOperator(m_queueSize));
        }
    }
    return m_operators;
}
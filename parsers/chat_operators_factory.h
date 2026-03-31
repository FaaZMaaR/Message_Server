#pragma once

#include "abstract_operators_factory.h"
#include "chat_abonent_operator.h"

class ChatOperatorsFactory : public AbstractOperatorsFactory{
public:
    ChatOperatorsFactory(int queueSize);

    QMap<uint16_t, AbstractAbonentOperator*>* build() override;
};
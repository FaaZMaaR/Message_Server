#pragma once

#include "abstract_abonent_operator.h"

class AbstractOperatorsFactory{
protected:
    int m_queueSize;
    QMap<uint16_t, AbstractAbonentOperator*>* m_operators = nullptr;

public:
    AbstractOperatorsFactory(int queueSize);
    virtual ~AbstractOperatorsFactory();

    virtual QMap<uint16_t, AbstractAbonentOperator*>* build() = 0;
};
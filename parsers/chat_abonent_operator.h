#pragma once

#include "abstract_abonent_operator.h"
#include "../protocol/protocol_common.h"

class ChatAbonentOperator : public AbstractAbonentOperator{
Q_OBJECT

public:
    ChatAbonentOperator(int queueSize, QObject* parent = nullptr);

protected slots:
    void slot_readyRead() override;
};
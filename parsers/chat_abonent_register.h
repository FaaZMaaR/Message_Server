#pragma once

#include "abstract_abonent_register.h"
#include "../protocol/protocol_common.h"

class ChatAbonentRegister : public AbstractAbonentRegister{
Q_OBJECT

protected:
    void processMessage(QTcpSocket* socket, QByteArray& message) override;

public:
    ChatAbonentRegister(QObject* parent = nullptr);

    void registerAbonent(QTcpSocket* socket) override;

protected slots:
    void slot_readyRead() override;
};
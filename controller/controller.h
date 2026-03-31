#pragma once

#include <QTcpServer>
#include "../parsers/abstract_abonent_register.h"
#include "../parsers/abstract_operators_factory.h"

class Controller : public QObject{
Q_OBJECT

private:
    int m_port;
    QTcpServer* m_tcpServer;
    AbstractAbonentRegister* m_register = nullptr;
    AbstractOperatorsFactory* m_operatorsFactory = nullptr;
    QMap<uint16_t, AbstractAbonentOperator*>* m_operators;

public:
    Controller(int port, AbstractAbonentRegister* abonentRegister, AbstractOperatorsFactory* operatorsFactory, QObject* parent = nullptr);
    ~Controller();

    void start();

private slots:
    void slot_newMessage(uint16_t id);
};
#include <QCoreApplication>
#include "controller.h"

Controller::Controller(int port, AbstractAbonentRegister* abonentRegister, AbstractOperatorsFactory* operatorsFactory, QObject* parent)
: QObject(parent), m_port{port}, m_register{abonentRegister}, m_operatorsFactory{operatorsFactory}{
    if(m_operatorsFactory){
        m_operators = m_operatorsFactory->build();
        for(uint16_t id : m_operators->keys()){
            connect((*m_operators)[id], &AbstractAbonentOperator::sig_newMessage, this, &Controller::slot_newMessage);
            connect((*m_operators)[id], &AbstractAbonentOperator::sig_abonentDisconnected, m_register, &AbstractAbonentRegister::slot_abonentDisconnected);
        }
    }
}

Controller::~Controller(){
    delete m_register;
    delete m_operatorsFactory;
}

void Controller::start(){
    m_tcpServer = new QTcpServer(this);
    if(m_tcpServer->listen(QHostAddress::Any, m_port)){
        qInfo() << "Server started on port" << m_port;
        connect(m_tcpServer, &QTcpServer::newConnection, this, [&]{
            m_register->registerAbonent(m_tcpServer->nextPendingConnection());
        });
    }
    else{
        qCritical() << "Server has not been started";
        exit(1);
    }

    connect(m_register, &AbstractAbonentRegister::sig_abonentRegistered, this, [&](uint16_t id){
        (*m_operators)[id]->set(id, m_register->getAbonent(id));
        qInfo() << "Abonent" << id << "was registered";
    });
}

void Controller::slot_newMessage(uint16_t id){
    MessageQueue::Message message = (*m_operators)[id]->getMessage();
    for(uint16_t abonent : message.receivers){
        (*m_operators)[abonent]->sendMessage(message.data);
    }
}
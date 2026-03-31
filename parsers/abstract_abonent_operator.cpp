#include "abstract_abonent_operator.h"

AbstractAbonentOperator::AbstractAbonentOperator(int queueSize, QObject* parent) : QObject(parent), m_queue(queueSize){}

void AbstractAbonentOperator::set(uint16_t id, QTcpSocket* socket){
    m_id = id;
    m_socket = socket;
    connect(m_socket, &QTcpSocket::readyRead, this, &AbstractAbonentOperator::slot_readyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, [&]{
        QTcpSocket* delSocket = (QTcpSocket*)sender();
        emit sig_abonentDisconnected(m_id);
        m_socket = nullptr;
        delSocket->deleteLater();
    });
}

MessageQueue::Message AbstractAbonentOperator::getMessage(){
    return m_queue.get();
}

void AbstractAbonentOperator::sendMessage(const QByteArray& message){
    if(m_socket){
        m_socket->write(message);
    }
}
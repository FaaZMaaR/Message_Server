#pragma once

#include <QTcpSocket>
#include "../message_queue/message_queue.h"

class AbstractAbonentOperator : public QObject{
Q_OBJECT

protected:
    uint16_t m_id = 0;
    QTcpSocket* m_socket = nullptr;
    MessageQueue m_queue;
    QByteArray m_buffer;

public:
    AbstractAbonentOperator(int queueSize, QObject* parent = nullptr);

    void set(uint16_t id, QTcpSocket* socket);
    MessageQueue::Message getMessage();
    void sendMessage(const QByteArray& message);

protected slots:
    virtual void slot_readyRead() = 0;

signals:
    void sig_newMessage(uint16_t);
    void sig_abonentDisconnected(uint16_t);
};
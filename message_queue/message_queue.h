#pragma once

#include <QQueue>
#include <QMutex>

class MessageQueue{
public:
    struct Message{
        QList<uint16_t> receivers;
        QByteArray data;
    };

private:
    QQueue<Message> m_queue;
    QMutex m_mutex;
    int m_size;

public:
    MessageQueue(int size);

    bool put(Message&& message);
    Message get();
    int size();
};
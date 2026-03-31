#include "chat_abonent_register.h"

static QList<uint16_t> idList(){
    QList<uint16_t> result;
    result.push_back(1);
    for(uint16_t i = 0; i < MSG::MAX_USERS; ++i){
        result.push_back(i + static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_1));
    }
    return result;
}

ChatAbonentRegister::ChatAbonentRegister(QObject* parent)
: AbstractAbonentRegister(static_cast<uint16_t>(MSG::ABONENT_SENDER::USER_1), MSG::MAX_USERS, idList(), parent){}

void ChatAbonentRegister::processMessage(QTcpSocket* socket, QByteArray& message){
    qInfo() << "Processing Hello message";
    MSG_Header* head = reinterpret_cast<MSG_Header*>(message.data());
    uint16_t crc = head->crc;
    head->crc = 0;
    head->crc = fletcher16(reinterpret_cast<uint8_t*>(message.data()), head->size);
    if(crc != head->crc){
        qWarning() << "Wrong crc";
        socket->close();
        return;
    }
    if(head->type != 1){
        qWarning() << "MSG type is not 1";
        socket->close();
        return;
    }
    switch(head->sender){
    case 0:
    {
        uint16_t id = getFreeId();
        if(id == 0){
            qWarning() << "All ids is occupied";
            socket->close();
            return;
        }
        head->sender = id;
        head->receiver = id;

        head->crc = 0;
        head->crc = fletcher16(reinterpret_cast<uint8_t*>(message.data()), head->size);
        m_abonents[id] = socket;
        socket->write(message);
        disconnect(socket, &QTcpSocket::readyRead, this, &ChatAbonentRegister::slot_readyRead);
        disconnect(socket, &QTcpSocket::disconnected, this, &ChatAbonentRegister::slot_disconnected);
        emit sig_abonentRegistered(id);
        break;
    }
    case 1:
        if(m_abonents[1] != nullptr){
            qWarning() << "Id 1 is occupied";
            socket->close();
            return;
        }
        m_abonents[1] = socket;
        socket->write(message);
        disconnect(socket, &QTcpSocket::readyRead, this, &ChatAbonentRegister::slot_readyRead);
        disconnect(socket, &QTcpSocket::disconnected, this, &ChatAbonentRegister::slot_disconnected);
        emit sig_abonentRegistered(1);
        break;
    default:
        qWarning() << "Id" << head->sender << "is not implemented by protocol";
        socket->close();
    }
}

void ChatAbonentRegister::registerAbonent(QTcpSocket* socket){
    connect(socket, &QTcpSocket::readyRead, this, &ChatAbonentRegister::slot_readyRead);
    connect(socket, &QTcpSocket::disconnected, this, &ChatAbonentRegister::slot_disconnected);
}

void ChatAbonentRegister::slot_readyRead(){
    QTcpSocket* socket = (QTcpSocket*)sender();
    if(m_buffers.find(socket->socketDescriptor()) == m_buffers.end()){
        m_buffers.insert(socket->socketDescriptor(), QByteArray());
    }
    m_buffers[socket->socketDescriptor()].append(socket->readAll());
    if(m_buffers[socket->socketDescriptor()].size() > 1024){
        socket->close();
        m_buffers.erase(m_buffers.find(socket->socketDescriptor()));
        return;
    }

    char* bufptr = m_buffers[socket->socketDescriptor()].data();
    int bytesRead = 0;
    
    while(true){
        if(m_buffers[socket->socketDescriptor()].size() - bytesRead < sizeof(MSG::WORD)){
            break;
        }

        uint32_t word = *(reinterpret_cast<uint32_t*>(&bufptr[bytesRead]));
        if(word != MSG::WORD){
            bytesRead += sizeof(MSG::WORD);
            continue;
        }

        if(m_buffers[socket->socketDescriptor()].size() - bytesRead < sizeof(MSG_Header)){
            break;
        }

        MSG_Header* head = reinterpret_cast<MSG_Header*>(&bufptr[bytesRead]);
        if(head->size > m_buffers[socket->socketDescriptor()].size() - bytesRead){
            break;
        }

        QByteArray message(&bufptr[bytesRead], head->size);
        processMessage(socket, message);
        m_buffers.erase(m_buffers.find(socket->socketDescriptor()));
    }
}
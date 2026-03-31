#include "chat_abonent_operator.h"

ChatAbonentOperator::ChatAbonentOperator(int queueSize, QObject* parent) : AbstractAbonentOperator(queueSize, parent){}

void ChatAbonentOperator::slot_readyRead(){
    m_buffer.append(m_socket->readAll());
    QByteArray::iterator eraseIter = m_buffer.begin();
    
    while(true){
        if(m_buffer.size() < sizeof(MSG::WORD)){
            break;
        }

        uint32_t word = *(reinterpret_cast<uint32_t*>(m_buffer.data()));
        if(word != MSG::WORD){
            eraseIter += sizeof(MSG::WORD);
            m_buffer.erase(m_buffer.begin(), eraseIter);
            eraseIter = m_buffer.begin();
            continue;
        }

        if(m_buffer.size() < sizeof(MSG_Header)){
            break;
        }

        MSG_Header* head = reinterpret_cast<MSG_Header*>(m_buffer.data());
        if(head->size > m_buffer.size()){
            break;
        }

        qInfo() << "Incoming message: type =" << head->type << "sender =" << head->sender << "size =" << head->size;

        QByteArray message(m_buffer.data(), head->size);
        head = reinterpret_cast<MSG_Header*>(message.data());
        uint16_t crc = head->crc;
        head->crc = 0;
        head->crc = fletcher16(reinterpret_cast<uint8_t*>(message.data()), head->size);
        if(crc != head->crc){
            qWarning() << "Wrong CRC: in message =" << crc << "calculated =" << head->crc;
        }
        else{
            MessageQueue::Message message2queue;
            message2queue.data = message;
            switch(head->receiver){
            case 100:
                for(uint16_t i = 0; i < MSG::MAX_USERS; ++i){
                    message2queue.receivers.push_back(i + static_cast<uint16_t>(MSG::ABONENT_RECEIVER::USER_1));
                }
                break;
            default:
                message2queue.receivers.push_back(head->receiver);
            }
            m_queue.put(std::move(message2queue));
            emit sig_newMessage(m_id);
        }
        eraseIter += head->size;
        m_buffer.erase(m_buffer.begin(), eraseIter);
        eraseIter = m_buffer.begin();
    }
}
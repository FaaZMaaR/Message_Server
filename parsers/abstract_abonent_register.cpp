#include "abstract_abonent_register.h"

AbstractAbonentRegister::AbstractAbonentRegister(uint16_t firstUserId, uint16_t maxUsers, const QList<uint16_t>& ids, QObject* parent)
: QObject(parent), m_idCounter{firstUserId}, m_firstUserId{firstUserId}, m_maxUsers{maxUsers}{
    --m_idCounter;
    fillAbonentsMap(ids);
}

AbstractAbonentRegister::~AbstractAbonentRegister(){
    for(uint16_t id : m_abonents.keys()){
        if(m_abonents[id]){
            m_abonents[id]->close();
            m_abonents[id]->deleteLater();
        }
    }
}

void AbstractAbonentRegister::fillAbonentsMap(const QList<uint16_t>& ids){
    for(uint16_t id : ids){
        m_abonents.insert(id, nullptr);
    }
}

uint16_t AbstractAbonentRegister::getFreeId(){
    int count = 0;
    while(count < m_maxUsers){
        if(++m_idCounter >= (m_maxUsers + m_firstUserId)){
            m_idCounter = m_firstUserId;
        }
        if(m_abonents[m_idCounter] == nullptr){
            return m_idCounter;
        }
        ++count;
    }
    return 0;
}

QTcpSocket* AbstractAbonentRegister::getAbonent(uint16_t id){
    if(m_abonents.find(id) != m_abonents.end()){
        return m_abonents[id];
    }
    else{
        return nullptr;
    }
}

void AbstractAbonentRegister::slot_disconnected(){
    QTcpSocket* delSocket = (QTcpSocket*)sender();
    slot_abonentDisconnected(0);
    delSocket->deleteLater();
}

void AbstractAbonentRegister::slot_abonentDisconnected(uint16_t id){
    if(id == 0){
        qInfo() << "Unknown socket was disconnected";
    }
    else{
        m_abonents[id] = nullptr;
        qInfo() << "Abonent" << id << "was disconnected";
    }
}
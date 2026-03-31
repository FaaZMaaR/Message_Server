#pragma once

#include <QTcpSocket>

class AbstractAbonentRegister : public QObject{
Q_OBJECT

protected:
    uint16_t m_idCounter;
    uint16_t m_firstUserId;
    uint16_t m_maxUsers;
    QMap<uint16_t, QTcpSocket*> m_abonents;
    QMap<int, QByteArray> m_buffers;

    void fillAbonentsMap(const QList<uint16_t>& ids);
    uint16_t getFreeId();

    virtual void processMessage(QTcpSocket* socket, QByteArray& message) = 0;

public:
    AbstractAbonentRegister(uint16_t firstUserId, uint16_t maxUsers, const QList<uint16_t>& ids, QObject* parent = nullptr);
    virtual ~AbstractAbonentRegister();

    virtual void registerAbonent(QTcpSocket* socket) = 0;
    QTcpSocket* getAbonent(uint16_t id);

protected slots:
    virtual void slot_readyRead() = 0;
    void slot_disconnected();

public slots:
    void slot_abonentDisconnected(uint16_t id);

signals:
    void sig_abonentRegistered(uint16_t);
};
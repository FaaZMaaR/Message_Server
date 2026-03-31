#include "message_queue.h"

MessageQueue::MessageQueue(int size) : m_size{size}{}

bool MessageQueue::put(MessageQueue::Message&& message){
    m_mutex.lock();
    bool result = true;
    if(m_queue.size() >= m_size){
        result = false;
    }
    else{
        m_queue.enqueue(message);
    }    
    m_mutex.unlock();
    return result;
}

MessageQueue::Message MessageQueue::get(){
    m_mutex.lock();
    Message result;
    if(m_queue.size() > 0){
        result = m_queue.dequeue();
    }
    m_mutex.unlock();
    return result;
}

int MessageQueue::size(){
    return m_size;
}
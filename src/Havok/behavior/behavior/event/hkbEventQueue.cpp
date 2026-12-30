// Functions of Havok/behavior/behavior/event/hkbEventQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "types/hkbEventPayload.h"

// @f4 0x141889cf0  Havok/behavior/behavior/event/hkbEventQueue.cpp:34
namespace ns_hkbEventQueue_enqueueAll {
class hkbNode;

class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue
{
public:
    void setCapacity(int n);

    __forceinline void increaseCapacity()
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    __forceinline void enqueue(const T& element)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_tail == m_capacity)
        {
            m_tail = 0;
        }
        m_data[m_tail++] = element;
        m_elementsInUse++;
    }

    __forceinline void dequeue(T& element)
    {
        element = m_data[m_head];
        if (++m_head == m_capacity)
        {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    __forceinline int getSize() const { return m_elementsInUse; }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hkbEventQueue
{
public:
    void enqueueAll(hkbEventQueue& queue);
    __forceinline const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }
    __forceinline int getSize() const { return m_queue.getSize(); }
    __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }

private:
    hkQueue<hkbEvent> m_queue;
};

// src: PC_PDB_2019 0x141889cf0
void hkbEventQueue::enqueueAll(hkbEventQueue& queue)
{
    int n = queue.getSize();
    for (int i = 0; i < n; i++)
    {
        hkbEvent e = queue.dequeue();
        enqueueWithExternalId(e);
        queue.enqueueWithExternalId(e);
    }
}
}   // namespace ns_hkbEventQueue_enqueueAll

// @f4 0x141889e30  Havok/behavior/behavior/event/hkbEventQueue.cpp:13
namespace ns_hkbEventQueue_contains {
class hkbNode;

class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue
{
public:
    void setCapacity(int n);

    __forceinline void increaseCapacity()
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    __forceinline void enqueue(const T& element)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_tail == m_capacity)
        {
            m_tail = 0;
        }
        m_data[m_tail++] = element;
        m_elementsInUse++;
    }

    __forceinline void dequeue(T& element)
    {
        element = m_data[m_head];
        if (++m_head == m_capacity)
        {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    __forceinline int getSize() const { return m_elementsInUse; }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hkbEventQueue
{
public:
    bool contains(const hkbEvent event);
    __forceinline const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }
    __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }

private:
    hkQueue<hkbEvent> m_queue;
};

// src: PC_PDB_2019 0x141889e30
bool hkbEventQueue::contains(const hkbEvent event)
{
    bool found = false;
    int size = m_queue.getSize();
    for (int i = 0; i < size; i++)
    {
        hkbEvent e = dequeue();
        if (event.m_id == e.m_id)
        {
            found = true;
        }
        enqueueWithExternalId(e);
    }
    return found;
}
}   // namespace ns_hkbEventQueue_contains

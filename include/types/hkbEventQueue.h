// hkbEventQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbEvent;
class hkbEventProperty;
class hkbNode;
class hkbSymbolIdMap;

class hkbEventQueue
{
public:
    bool isEmpty() const;
    int getSize() const;
    void enqueueWithInternalId(const hkbEventProperty &, hkbNode *, const hkbSymbolIdMap *);
    void enqueueWithInternalId(hkbEvent, const hkbSymbolIdMap *);
    void enqueueWithExternalId(hkbEvent);
    void enqueueAll(hkbEventQueue &);
    const hkbEvent dequeue();
    bool contains(const hkbEvent);
    void clear();

    __declspec(align(8)) uint8_t m_queue[0x18];   // hkQueue<hkbEvent>, 0x0
};   // 0x18

// hkRemoteObjectClientSideListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkReferencedObject;

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    virtual void receiveObjectCallback(hkReferencedObject *, const hkClass *);
    void sendObject(hkReferencedObject *);

    void *m_sendFunc;   // function *, 0x8
};   // 0x10

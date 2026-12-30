// hkRemoteObjectProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkProcess.h"

class hkDisplaySerializeOStream;
class hkReferencedObject;

class hkRemoteObjectServerSideListener;
class hkRemoteObjectProcess : public hkReferencedObject, public hkProcess
{
public:
    // src: PC_PDB_2019
    enum SendObjectType
    {
        SEND_OBJECT_PACKFILE,
        SEND_OBJECT_TAGFILE,
    };

    virtual ~hkRemoteObjectProcess();
    static void sendObject(hkDisplaySerializeOStream *, hkReferencedObject *, int);
    virtual void consumeCommand(unsigned char);
    virtual int getProcessTag();

    __declspec(align(8)) uint8_t m_listeners[0x10];   // hkArray<hkRemoteObjectServerSideListener *,hkContainerHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addListener(hkRemoteObjectServerSideListener *);
    static void registerProcess();
};   // 0x50

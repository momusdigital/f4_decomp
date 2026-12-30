// BSPathEventManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

struct BSPathEvent;
class BSPathingRequest;

class BSPathEventManager : public BSTSingletonSDM<BSPathEventManager,BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<BSPathEvent>
{
public:
    virtual ~BSPathEventManager();
    unsigned int AddRequest(const BSPathingRequest *);
    void TriggerEvents(const BSPathingRequest *, bool);

    __declspec(align(8)) uint8_t PathingCallbacks[0x30];   // BSTHashMap<BSPathingRequest const *,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTDefa, 0x68
    unsigned int uiNextUniqueID;   // 0x98
};   // 0xa0

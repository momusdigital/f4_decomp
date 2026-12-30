// BSClonePools: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class NiAVObject;

class BSClonePools : public BSTSingletonSDM<BSClonePools,BSTSingletonSDMOpStaticBuffer>
{
public:
    void Update();
    void MakeClones(NiAVObject *, unsigned int);
    void KillClones(NiAVObject *, unsigned int);
    bool RequestClone(NiAVObject *, NiPointer<NiAVObject> &);
    void ReleaseClone(NiAVObject *, NiAVObject *);

    __declspec(align(8)) uint8_t Pools[0x30];   // BSTHashMap<unsigned __int64,BSTSmartPointer<BSClonePools::ClonePool,BSTSmartPointerIntrusi, 0x8
    BSNonReentrantSpinLock Lock;   // 0x38
};   // 0x40

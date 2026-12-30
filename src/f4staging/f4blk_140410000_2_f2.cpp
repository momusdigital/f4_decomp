// src/f4staging/f4blk_140410000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"


// @f4 0x140412400
namespace f4m_140412400 {
// src: PC_PDB_2019 0x140412400

// Minimal declarations of the engine types this function touches.
class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    bool RemoveExtra(unsigned char type);
    unsigned char reserved[0x18];
};

struct Modifiers {
    bool GetAllZero() const;
};

class ActorValueInfo {
public:
    unsigned char reserved[0x184];
    float fDefaultValue;
    unsigned char tail[0x100];
};

class ActorValueStorage {
public:
    bool GetBaseValueAt(ActorValueInfo const& arInfo, float& value) const;
    void RemoveBaseActorValue(ActorValueInfo const& arInfo);
    Modifiers const* GetModifiers(ActorValueInfo const& arInfo) const;
    void DeleteModifiers(ActorValueInfo const& arInfo);
    bool IsEmpty() const;
};

class ExtraActorValueStorage {
public:
    unsigned char reserved[0x18];
    ActorValueStorage storage;
};

class ExtraDataList {
public:
    unsigned char reserved[8];
    BaseExtraList base;
    BSReadWriteLock lock;
};

struct LockRef { BSReadWriteLock* p; };

class TESObjectREFR {
    unsigned char reserved[0x100];
    ExtraDataList* pExtraList;

    void CheckActorValueStorage(ActorValueInfo const& arInfo);
};

void TESObjectREFR::CheckActorValueStorage(ActorValueInfo const& arInfo)
{
    ExtraDataList* pList = pExtraList;
    BSExtraData* pExtra;
    {
        LockRef guard = { &pList->lock };
        guard.p->LockForRead();
        pExtra = pList->base.GetExtraData(0xc2);
        if (guard.p)
            guard.p->UnlockRead();
    }
    if (!pExtra)
        return;

    ActorValueStorage* pStorage = &reinterpret_cast<ExtraActorValueStorage*>(pExtra)->storage;
    if (!pStorage)
        return;

    float fbaseValue = 0.0f;
    if (!pStorage->GetBaseValueAt(arInfo, fbaseValue) || fbaseValue == arInfo.fDefaultValue)
        pStorage->RemoveBaseActorValue(arInfo);

    Modifiers const* pMods = pStorage->GetModifiers(arInfo);
    if (pMods && pMods->GetAllZero())
        pStorage->DeleteModifiers(arInfo);

    if (pStorage->IsEmpty()) {
        ExtraDataList* pList2 = pExtraList;
        LockRef guard2 = { &pList2->lock };
        guard2.p->LockForWrite();
        pList2->base.RemoveExtra(0xc2);
        if (guard2.p)
            guard2.p->UnlockWrite();
    }
}
}   // namespace f4m_140412400

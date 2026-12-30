#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSSoundHandle.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSAddonNodeSoundHandleExtra.h"

// @f4-second-body 0x140003110
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
// __forceinline: measured need; without it the function differs on both unit flag sets
__forceinline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

#include <intrin.h>
#include <math.h>

// src: PC_PDB_2019 0x1402e2020
// Shared/TESForms/Objects/BGSAddonNode.cpp



class NiAVObject;


// src: PC_PDB_2019 0x141accf70 (GetListenerDistanceSq); src: PDB 1.10.155 (class; the size, 0x238)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance: the shared map has no name at its address, so it is called through its placeholder.
    static BSAudioManager& QInstance();
    float GetListenerDistanceSq(const NiPoint3&) const;

    unsigned char unknown000[0x238];
};


// src: PDB 1.10.155 (class NiAVObject: the parent, the local and world transforms; the size, 0x120)
class NiAVObject {
public:
    virtual ~NiAVObject(); // slot 0 (+0x000)
    virtual void DeleteThis();                     // slot 1 (+0x008)
    unsigned int m_uiRefCount;          // 0x08
    unsigned int unknown00c;            // 0x0c
    unsigned char unknown010[0x18];     // 0x10
    NiAVObject* m_pkParent;             // 0x28
    NiTransform m_kLocal;               // 0x30
    NiTransform m_kWorld;               // 0x70
    unsigned char unknown0b0[0x70];     // 0xb0
};

// src: PDB 1.10.155 (the entry of the looping-sound table: the root it follows, the extra that owns it, its
// sound, the squared audible distance and whether the listener is in range; the size, 0x28; the field names
// are ours, the shared map names no layout for it)
struct AddonLoopingSoundEntry {
    volatile long uiRefCount;                      // 0x00
    NiAVObject* spRoot;                            // 0x08
    BGSAddonNodeSoundHandleExtra* pOwningExtra;    // 0x10
    const BGSSoundDescriptorForm* pSound;          // 0x18
    float MaxDistSq;                               // 0x20
    bool Active;                                   // 0x24
    unsigned char aucGap25[3];                     // 0x25
};

// src: PDB 1.10.155 (class template BSTSmartPointer over the entry and the intrusive ref-count policy,
// modelled here as its stored pointer)
struct __declspec(align(16)) AddonSoundEntryPointer {
    AddonLoopingSoundEntry* pPtr;   // 0x00
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the stored key and value and the chain link,
// modelled here with the entry pointer for the value; the chain link lives at 0x10)
struct ScatterTableEntry {
    BGSAddonNodeSoundHandleExtra* Key;   // 0x00
    AddonLoopingSoundEntry* pValue;      // 0x08
    ScatterTableEntry* pNext;            // 0x10
};


// src: PC_PDB_2019 0x141b10830 (GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

extern const float real_3f8ccccd;
extern unsigned __int64 AddonLoopingSoundMap_at_8;
extern unsigned int AddonLoopingSoundMap_uiSize;
extern ScatterTableEntry* AddonLoopingSoundMap_pTerminator;
extern ScatterTableEntry* AddonLoopingSoundMap_pTable;

extern BSSpinLock AddonLoopLock;

namespace {

// BSTScatterTableKernel::SetAt over the no-op previous-value functor and BSTScatterTableBase::Rehash and
// PlayAddonLoopingSound in this namespace: the shared map has no name at their addresses that this file can
// spell, so they are called through their placeholders.
bool BSTScatterTableKernel_SetAt_BGSAddonNode(void* pMap, ScatterTableEntry* pTable, unsigned int uiHash,
                   BGSAddonNodeSoundHandleExtra* const& arKey, AddonSoundEntryPointer& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(void* pMap);
void PlayAddonLoopingSound(BSSoundHandle& arHandle, const BGSSoundDescriptorForm& arSound, float fDistance, NiAVObject& arRoot);

inline unsigned int GetAddonHash(BGSAddonNodeSoundHandleExtra* pKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)pKey, 0);
    return uiHash;
}

// src: PC_PDB_2019 0x1402e2020
void InitAddonLoopingSound(BGSAddonNodeSoundHandleExtra& arNodeExtra, NiAVObject& arRoot, const BGSSoundDescriptorForm& arSound)
{
    BGSAddonNodeSoundHandleExtra* pExtra = &arNodeExtra;  // Q14: the extra as a pointer, kept for the bytes (the PDB lists no such local); 756 B with it (the game's size), 768 B without
    float maxDist = arSound.GetMaxAudibleDistance() * real_3f8ccccd;
    float maxDistSq = maxDist * maxDist;

    AddonLoopLock.Lock(0);

    AddonSoundEntryPointer newEntry;

    unsigned int uiLookupHash = GetAddonHash(pExtra);

    bool bFound = false;
    if (AddonLoopingSoundMap_pTable != 0) {
        ScatterTableEntry* pEntry = &AddonLoopingSoundMap_pTable[uiLookupHash & (AddonLoopingSoundMap_uiSize - 1)];
        if (pEntry != 0 && pEntry->pNext != 0) {
            do {
                if (pEntry->Key == pExtra) {
                    bFound = true;
                    break;
                }
                pEntry = pEntry->pNext;
                if (pEntry == 0)
                    break;
            } while (pEntry != AddonLoopingSoundMap_pTerminator);
        }
    }

    if (!bFound && maxDist > 0.0f) {
        float listenerDistanceSq = BSAudioManager::QInstance().GetListenerDistanceSq(arRoot.m_kWorld.m_Translate);
        bool withinRange = maxDistSq >= listenerDistanceSq;

        if (arSound.GetIsLoop()) {
            AddonLoopingSoundEntry* pAlloc = (AddonLoopingSoundEntry*)MemoryManager::Instance().Allocate(0x28, 0, false);
            AddonLoopingSoundEntry* pNew = pAlloc;
            if (pAlloc != 0) {
                pAlloc->uiRefCount = 0;
                pAlloc->spRoot = &arRoot;
                if (&arRoot != 0) {
                    // NiRefObject.h:35
                    _InterlockedIncrement(reinterpret_cast<long*>(&arRoot.m_uiRefCount));
                    pExtra = &arNodeExtra;
                }
                pAlloc->MaxDistSq = maxDistSq;
                pAlloc->pOwningExtra = pExtra;
                pAlloc->pSound = &arSound;
                pAlloc->Active = withinRange;
            } else {
                pNew = 0;
            }

            newEntry.pPtr = pNew;
            if (pNew != 0) {
                _InterlockedIncrement(&pNew->uiRefCount);
                pExtra = &arNodeExtra;
            }

            unsigned int uiHash = GetAddonHash(pExtra);

            NoOpPreviousValueFunctor functor;
            while (!BSTScatterTableKernel_SetAt_BGSAddonNode(&AddonLoopingSoundMap_at_8, AddonLoopingSoundMap_pTable, uiHash, &arNodeExtra, newEntry, functor))
                BSTScatterTableBase_Rehash_BGSAddonNodeSoundHandleExtra(&AddonLoopingSoundMap_at_8);

            if (pNew != 0 && _InterlockedDecrement(&pNew->uiRefCount) == 0) {
                NiAVObject* pRoot = pNew->spRoot;
                if (pRoot != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pRoot->m_uiRefCount)) == 0) // NiRefObject.h:36
                    pRoot->DeleteThis();
                ::operator delete(pNew);
            }
            if (pNew != 0)
                pExtra = &arNodeExtra;
        }

        if (withinRange)
            PlayAddonLoopingSound(pExtra->SoundHandle, arSound, sqrtf(listenerDistanceSq), arRoot);
    }

    AddonLoopLock.Unlock();
}

} // namespace

#include "f4_common.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"

#include "MemoryManager.h"

class HandleManager;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted instance data, 16 bytes)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;   // 0x08
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the handle manager's table: the age and in-use bits as in a handle, then the object.
struct HandleEntry
{
    unsigned int uiBits;          // 0x00
    BSHandleRefObject* pObject;   // 0x08
};

extern HandleEntry DAT_1438cd030[];   // HandleManager's handle table (no map name)

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header (the game keeps an out-of-line copy per type).
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        enum
        {
            kIndexMask = 0x1fffff,
            kAgeMask = 0x3e00000,
            kInUseBit = 0x4000000
        };
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & kIndexMask;
            const unsigned int uiAge = uiHandle & kAgeMask;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & kInUseBit) || (rEntry.uiBits & kAgeMask) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class TESObject : public TESForm
{
};

// src: PC_PDB_2019 (TESBoundObject, 0x68)
class TESBoundObject : public TESObject
{
public:
    char cBoundObject[0x48];   // 0x20
};

// src: PC_PDB_2019 class layout (TESObjectWEAP: WeaponData at 0x198); only the fields read here are named
class TESObjectWEAP : public TESBoundObject
{
public:
    enum { kFormType = 0x2b };   // WEAP

    enum WEAPON_TYPE
    {
        kStaff = 8
    };

    enum
    {
        kNotPlayable = 0x100000
    };

    struct InstanceData : public TBO_InstanceData
    {
        char cPad010[0x100];
        unsigned int uiFlags;    // 0x110
        char cPad114[0x23];
        signed char eType;       // 0x137
    };

    char cComponents[0x130];   // 0x068: TESFullName .. BGSInstanceNamingRulesForm
    InstanceData WeaponData;   // 0x198
};

// src: PC_PDB_2019 (ExtraDroppedItemList: the handles of the items dropped from the reference)
class ExtraDroppedItemList : public BSExtraData
{
public:
    enum
    {
        kType = 0x39
    };

    BSSimpleList<ObjectRefHandle> DroppedItemList;   // 0x18
};

// A list node that holds an entry (an empty BSSimpleList is one node with neither an item nor a next node).
template <class T>
inline bool IsValidNode(const BSSimpleList<T>* apNode)
{
    return apNode && (apNode->m_pkNext || apNode->m_item.iBits);
}

// BSSimpleList<ObjectRefHandle>::RemoveAll (0x1400b4c40; the shared BSSimpleList declares no members yet, so the node
// deletion below spells out its destructor: RemoveAll, then the memory manager).
void FUN_1400b4c40(BSSimpleList<ObjectRefHandle>* apList, void (*apfnDelete)(BSSimpleList<ObjectRefHandle>*, void*), void* apData);

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    TBO_InstanceData* GetInstanceData() const;
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& aspDroppedWeapOut, const TESBoundObject* apBaseObject);
};

// True when the weapon (its instance data first, else the base form) is flagged not playable.
inline bool IsNotPlayable(const TESObjectREFR& arRef, const TESObjectWEAP& arWeapon)
{
    const TESObjectWEAP::InstanceData* pData =
        static_cast<const TESObjectWEAP::InstanceData*>(arRef.spExtraList.pPtr->GetInstanceData());
    if (pData)
        return (pData->uiFlags & TESObjectWEAP::kNotPlayable) != 0;
    return (arWeapon.WeaponData.uiFlags & TESObjectWEAP::kNotPlayable) != 0;
}

// src: PC_PDB_2019 0x14008cf20
void ExtraDataList::GetDroppedWeapon(NiPointer<TESObjectREFR>& aspDroppedWeapOut, const TESBoundObject* apBaseObject)
{
    NiPointer<TESObjectREFR> sptemp;
    ExtraDroppedItemList* pExtra = static_cast<ExtraDroppedItemList*>(GetExtraData(ExtraDroppedItemList::kType));
    if (pExtra)
    {
        BSSimpleList<ObjectRefHandle>* pNode = &pExtra->DroppedItemList;
        while (IsValidNode(pNode))
        {
            {
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pNode->m_item, spRef);
                if (spRef)
                {
                    const TESBoundObject* pBase = spRef->data.pObjectReference;
                    if (pBase && pBase->cFormType == TESObjectWEAP::kFormType
                        && static_cast<const TESObjectWEAP*>(pBase)->WeaponData.eType != TESObjectWEAP::kStaff
                        && !IsNotPlayable(*spRef, *static_cast<const TESObjectWEAP*>(pBase)))
                    {
                        if (!apBaseObject || spRef->data.pObjectReference == apBaseObject)
                            sptemp = spRef;
                    }
                    pNode = pNode->m_pkNext;
                }
                else
                {
                    BSSimpleList<ObjectRefHandle>* pNext = pNode->m_pkNext;
                    if (pNext)
                    {
                        pNode->m_pkNext = pNext->m_pkNext;
                        pNode->m_item = pNext->m_item;
                        pNext->m_pkNext = 0;
                        FUN_1400b4c40(pNext, 0, 0);
                        MemoryManager::Instance().Deallocate(pNext, false);
                    }
                    else
                    {
                        pNode->m_item.iBits = 0;
                    }
                    continue;
                }
            }
            if (sptemp)
                break;
        }
    }
    aspDroppedWeapOut = sptemp;
}

// src/f4staging/f4blk_141190000_b_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14119b640
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14119b640 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;
struct BSTSmartPointerIntrusiveRefCount;
class CombatController;
class CombatGroup;



// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    void* sourceFiles;                  // 08  container of the files that define or change the form
    uint32_t formFlags;                 // 10
    uint32_t formID;                    // 14
    uint16_t inGameFormFlags;           // 18
    uint8_t formType;                   // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unk30[0xe0];    // 30
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, its combat controller at 328)
// src: reasoned layout (the members from 110 to 320 are not used here)
class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x218];  // 110
    CombatController* pCombatController;    // 328
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer holds one reference)
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // src: PC_PDB_2019 0x140797470 (BSPathingLOSGridMap)
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    // src: PC_PDB_2019 0x14078bc40 (BSPathingLOSMap)
    const BSTSmartPointer& operator=(T* apObject);

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

class BSPathingLOSMap;

// src: PC_PDB_2019 (BSPathingLOSGridMap)
// src: reasoned layout (its center at 40, its radius at 70)
class BSPathingLOSGridMap
{
public:
    // src: PC_PDB_2019 0x14251b6d0
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& arspLOSMap);

    uint8_t unk00[0x40];    // 00
    BSPathingLocation Center;   // 40
    float GetRadius() const { return fRadius; }

    float fRadius;              // 70
};

// src: PC_PDB_2019 (BSPathingLOSMap; 0x78 bytes)
class BSPathingLOSMap
{
public:
    // src: PC_PDB_2019 0x14251f740
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    uint8_t unk00[0x78];    // 00
};

// src: PC_PDB_2019 (CombatGroup)
// src: reasoned layout (its line-of-sight grid map at a0)
class CombatGroup
{
public:
    uint8_t unk00[0xa0];    // 00
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // a0
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (its combat group at 40)
class CombatController
{
public:
    uint8_t unk00[0x40];    // 00
    CombatGroup* pCombatGroup;          // 40
};

// src: PC_PDB_2019 (CombatNavmeshSearch; 0x1d0 bytes)
class CombatNavmeshSearch
{
public:
    enum STATE
    {
        FINISHED = 1,
        BUILT = 2
    };

    uint8_t unk00[0x1c8];   // 00
    STATE eState;                       // 1c8
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    CombatNavmeshSearch* pSearch;       // 00
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearch; 0x50 bytes)
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    void Setup(CombatNavmeshSearch* apSearch);

    BSPointerHandle<Actor> hActor;                      // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;  // 10
    uint64_t IgnoreLocationArray[3];                    // 18
    NiPoint3 SearchLocation;                            // 30
    NiPoint3 GoalLocation;                              // 3c
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;          // 48
};

// src: PC_PDB_2019 0x14119b640
void CombatPathingGoalPolicySearch::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    if (!spLOSGridMap) {
        CombatHandlePtr<Actor> spactor(hActor);
        if (spactor) {
            CombatController* pCombatController = spactor->pCombatController;
            if (pCombatController) {
                CombatGroup* pCombatGroup = pCombatController->pCombatGroup;
                if (pCombatGroup)
                    spLOSGridMap = pCombatGroup->spLOSGridMap;
            }
        }
    }
    if (spLOSGridMap) {
        spLOSMap = new BSPathingLOSMap(spLOSGridMap->Center.Location, spLOSGridMap->GetRadius());
        spLOSGridMap->SetLOSMapFromSeenTriangles(spLOSMap);
    } else {
        pSearch->eState = CombatNavmeshSearch::BUILT;
    }
}
}   // namespace f4m_14119b640
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

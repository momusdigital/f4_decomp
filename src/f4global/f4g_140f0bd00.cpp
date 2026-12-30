#include "f4_common.h"
#include "BSExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// Files the allocations of its scope under a memory context and restores the previous one at scope exit
// (as in the verified matches that use it).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// Private copy of the shared BSPointerHandle: the game's copy constructor makes it pass by address.
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
};

// Holds the write lock for its scope (as in the verified matches that use it).
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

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
    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own; the brief's verified
// BSTArray range-loop recipe).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template <class T>
class BSTArray
{
public:
    BSTArrayIterator<T> begin() { return size == 0 ? 0 : data; }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : data + size; }

    T* data;              // 0x00
    uint32_t capacity;    // 0x08
    uint32_t uiPad0C;     // 0x0c (alignment)
    uint32_t size;        // 0x10
};

// The actor process levels; their names are not known here (0 is the high process).
enum PROCESS_TYPE
{
};

class Actor;
class AIProcess;
class ExtraDataList;
class ExtraFollower;

class ExtraDataList
{
public:
    unsigned char ucUnknown00[0x20];
    BSReadWriteLock ExtraRWLock;   // 0x20

    ExtraFollower* GetFollowerExtra();
    void RemoveFollowerExtra();
};

// src: reasoned name (one follower record: the follower's handle and one more word)
struct FollowerInfo
{
    BSPointerHandle<Actor> hFollower;   // 0x0
    unsigned int uiUnknown04;           // 0x4
};

class ExtraFollower : public BSExtraData
{
public:
    void RemoveNonFollowers(Actor& arActor);

    BSTArray<FollowerInfo> FollowerA;   // 0x18 (reasoned name)
};


// src: PC_PDB_2019 (BSFaceGenNiNode: only its flag word is used here)
class BSFaceGenNiNode
{
public:
    unsigned char ucUnknown000[0x17c];
    unsigned short usFlags;   // 0x17c
};

class AIProcess
{
public:
    bool CheckforNewPackage(Actor* apActor, bool abForce);
    void SetSkippedLastUpdate(bool abSkipped);
    void SetLastTimeProcessed(float afTime, bool abUnknown);
};

// Private TESObjectREFR (the shared header is flag-only): the one member called here and the extra data list.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;

    unsigned char ucUnknown030[0xd0];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned char ucUnknown108[0x8];
};

// Private Actor: the shared header has no virtual list or member functions. Slots 74-206 are placeholders (their
// names are not needed here); 129, 207 and 208 are named from Actor's vftable in the symbol map.
class Actor : public TESObjectREFR
{
public:
    virtual void PlaceholderSlot74();   // slot 74 (+0x250)
    virtual void PlaceholderSlot75();   // slot 75 (+0x258)
    virtual void PlaceholderSlot76();   // slot 76 (+0x260)
    virtual void PlaceholderSlot77();   // slot 77 (+0x268)
    virtual void PlaceholderSlot78();   // slot 78 (+0x270)
    virtual void PlaceholderSlot79();   // slot 79 (+0x278)
    virtual void PlaceholderSlot80();   // slot 80 (+0x280)
    virtual void PlaceholderSlot81();   // slot 81 (+0x288)
    virtual void PlaceholderSlot82();   // slot 82 (+0x290)
    virtual void PlaceholderSlot83();   // slot 83 (+0x298)
    virtual void PlaceholderSlot84();   // slot 84 (+0x2a0)
    virtual void PlaceholderSlot85();   // slot 85 (+0x2a8)
    virtual void PlaceholderSlot86();   // slot 86 (+0x2b0)
    virtual void PlaceholderSlot87();   // slot 87 (+0x2b8)
    virtual void PlaceholderSlot88();   // slot 88 (+0x2c0)
    virtual void PlaceholderSlot89();   // slot 89 (+0x2c8)
    virtual void PlaceholderSlot90();   // slot 90 (+0x2d0)
    virtual void PlaceholderSlot91();   // slot 91 (+0x2d8)
    virtual void PlaceholderSlot92();   // slot 92 (+0x2e0)
    virtual void PlaceholderSlot93();   // slot 93 (+0x2e8)
    virtual void PlaceholderSlot94();   // slot 94 (+0x2f0)
    virtual void PlaceholderSlot95();   // slot 95 (+0x2f8)
    virtual void PlaceholderSlot96();   // slot 96 (+0x300)
    virtual void PlaceholderSlot97();   // slot 97 (+0x308)
    virtual void PlaceholderSlot98();   // slot 98 (+0x310)
    virtual void PlaceholderSlot99();   // slot 99 (+0x318)
    virtual void PlaceholderSlot100();   // slot 100 (+0x320)
    virtual void PlaceholderSlot101();   // slot 101 (+0x328)
    virtual void PlaceholderSlot102();   // slot 102 (+0x330)
    virtual void PlaceholderSlot103();   // slot 103 (+0x338)
    virtual void PlaceholderSlot104();   // slot 104 (+0x340)
    virtual void PlaceholderSlot105();   // slot 105 (+0x348)
    virtual void PlaceholderSlot106();   // slot 106 (+0x350)
    virtual void PlaceholderSlot107();   // slot 107 (+0x358)
    virtual void PlaceholderSlot108();   // slot 108 (+0x360)
    virtual void PlaceholderSlot109();   // slot 109 (+0x368)
    virtual void PlaceholderSlot110();   // slot 110 (+0x370)
    virtual void PlaceholderSlot111();   // slot 111 (+0x378)
    virtual void PlaceholderSlot112();   // slot 112 (+0x380)
    virtual void PlaceholderSlot113();   // slot 113 (+0x388)
    virtual void PlaceholderSlot114();   // slot 114 (+0x390)
    virtual void PlaceholderSlot115();   // slot 115 (+0x398)
    virtual void PlaceholderSlot116();   // slot 116 (+0x3a0)
    virtual void PlaceholderSlot117();   // slot 117 (+0x3a8)
    virtual void PlaceholderSlot118();   // slot 118 (+0x3b0)
    virtual void PlaceholderSlot119();   // slot 119 (+0x3b8)
    virtual void PlaceholderSlot120();   // slot 120 (+0x3c0)
    virtual void PlaceholderSlot121();   // slot 121 (+0x3c8)
    virtual void PlaceholderSlot122();   // slot 122 (+0x3d0)
    virtual void PlaceholderSlot123();   // slot 123 (+0x3d8)
    virtual void PlaceholderSlot124();   // slot 124 (+0x3e0)
    virtual void PlaceholderSlot125();   // slot 125 (+0x3e8)
    virtual void PlaceholderSlot126();   // slot 126 (+0x3f0)
    virtual void PlaceholderSlot127();   // slot 127 (+0x3f8)
    virtual void PlaceholderSlot128();   // slot 128 (+0x400)
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();   // slot 129 (+0x408)
    virtual void PlaceholderSlot130();   // slot 130 (+0x410)
    virtual void PlaceholderSlot131();   // slot 131 (+0x418)
    virtual void PlaceholderSlot132();   // slot 132 (+0x420)
    virtual void PlaceholderSlot133();   // slot 133 (+0x428)
    virtual void PlaceholderSlot134();   // slot 134 (+0x430)
    virtual void PlaceholderSlot135();   // slot 135 (+0x438)
    virtual void PlaceholderSlot136();   // slot 136 (+0x440)
    virtual void PlaceholderSlot137();   // slot 137 (+0x448)
    virtual void PlaceholderSlot138();   // slot 138 (+0x450)
    virtual void PlaceholderSlot139();   // slot 139 (+0x458)
    virtual void PlaceholderSlot140();   // slot 140 (+0x460)
    virtual void PlaceholderSlot141();   // slot 141 (+0x468)
    virtual void PlaceholderSlot142();   // slot 142 (+0x470)
    virtual void PlaceholderSlot143();   // slot 143 (+0x478)
    virtual void PlaceholderSlot144();   // slot 144 (+0x480)
    virtual void PlaceholderSlot145();   // slot 145 (+0x488)
    virtual void PlaceholderSlot146();   // slot 146 (+0x490)
    virtual void PlaceholderSlot147();   // slot 147 (+0x498)
    virtual void PlaceholderSlot148();   // slot 148 (+0x4a0)
    virtual void PlaceholderSlot149();   // slot 149 (+0x4a8)
    virtual void PlaceholderSlot150();   // slot 150 (+0x4b0)
    virtual void PlaceholderSlot151();   // slot 151 (+0x4b8)
    virtual void PlaceholderSlot152();   // slot 152 (+0x4c0)
    virtual void PlaceholderSlot153();   // slot 153 (+0x4c8)
    virtual void PlaceholderSlot154();   // slot 154 (+0x4d0)
    virtual void PlaceholderSlot155();   // slot 155 (+0x4d8)
    virtual void PlaceholderSlot156();   // slot 156 (+0x4e0)
    virtual void PlaceholderSlot157();   // slot 157 (+0x4e8)
    virtual void PlaceholderSlot158();   // slot 158 (+0x4f0)
    virtual void PlaceholderSlot159();   // slot 159 (+0x4f8)
    virtual void PlaceholderSlot160();   // slot 160 (+0x500)
    virtual void PlaceholderSlot161();   // slot 161 (+0x508)
    virtual void PlaceholderSlot162();   // slot 162 (+0x510)
    virtual void PlaceholderSlot163();   // slot 163 (+0x518)
    virtual void PlaceholderSlot164();   // slot 164 (+0x520)
    virtual void PlaceholderSlot165();   // slot 165 (+0x528)
    virtual void PlaceholderSlot166();   // slot 166 (+0x530)
    virtual void PlaceholderSlot167();   // slot 167 (+0x538)
    virtual void PlaceholderSlot168();   // slot 168 (+0x540)
    virtual void PlaceholderSlot169();   // slot 169 (+0x548)
    virtual void PlaceholderSlot170();   // slot 170 (+0x550)
    virtual void PlaceholderSlot171();   // slot 171 (+0x558)
    virtual void PlaceholderSlot172();   // slot 172 (+0x560)
    virtual void PlaceholderSlot173();   // slot 173 (+0x568)
    virtual void PlaceholderSlot174();   // slot 174 (+0x570)
    virtual void PlaceholderSlot175();   // slot 175 (+0x578)
    virtual void PlaceholderSlot176();   // slot 176 (+0x580)
    virtual void PlaceholderSlot177();   // slot 177 (+0x588)
    virtual void PlaceholderSlot178();   // slot 178 (+0x590)
    virtual void PlaceholderSlot179();   // slot 179 (+0x598)
    virtual void PlaceholderSlot180();   // slot 180 (+0x5a0)
    virtual void PlaceholderSlot181();   // slot 181 (+0x5a8)
    virtual void PlaceholderSlot182();   // slot 182 (+0x5b0)
    virtual void PlaceholderSlot183();   // slot 183 (+0x5b8)
    virtual void PlaceholderSlot184();   // slot 184 (+0x5c0)
    virtual void PlaceholderSlot185();   // slot 185 (+0x5c8)
    virtual void PlaceholderSlot186();   // slot 186 (+0x5d0)
    virtual void PlaceholderSlot187();   // slot 187 (+0x5d8)
    virtual void PlaceholderSlot188();   // slot 188 (+0x5e0)
    virtual void PlaceholderSlot189();   // slot 189 (+0x5e8)
    virtual void PlaceholderSlot190();   // slot 190 (+0x5f0)
    virtual void PlaceholderSlot191();   // slot 191 (+0x5f8)
    virtual void PlaceholderSlot192();   // slot 192 (+0x600)
    virtual void PlaceholderSlot193();   // slot 193 (+0x608)
    virtual void PlaceholderSlot194();   // slot 194 (+0x610)
    virtual void PlaceholderSlot195();   // slot 195 (+0x618)
    virtual void PlaceholderSlot196();   // slot 196 (+0x620)
    virtual void PlaceholderSlot197();   // slot 197 (+0x628)
    virtual void PlaceholderSlot198();   // slot 198 (+0x630)
    virtual void PlaceholderSlot199();   // slot 199 (+0x638)
    virtual void PlaceholderSlot200();   // slot 200 (+0x640)
    virtual void PlaceholderSlot201();   // slot 201 (+0x648)
    virtual void PlaceholderSlot202();   // slot 202 (+0x650)
    virtual void PlaceholderSlot203();   // slot 203 (+0x658)
    virtual void PlaceholderSlot204();   // slot 204 (+0x660)
    virtual void PlaceholderSlot205();   // slot 205 (+0x668)
    virtual void PlaceholderSlot206();   // slot 206 (+0x670)
    virtual void Update(float afDelta);   // slot 207 (+0x678)
    virtual void UpdateNoAI(float afDelta);   // slot 208 (+0x680)
    BSPointerHandle<Actor> GetActorHandle();
    PROCESS_TYPE GetCurrentProcessType() const;
    // src: reasoned name (inline accessor). Q14: the process pointer read through it is loaded before the argument's
    // call in SetLastTimeProcessed(...), as the game does; a direct member read loads it after the call.
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    bool CanSkipActorUpdate();
    void Process(float afTimeDelta);
    void RestoreHealth(float afAmount);
    void RestoreCondition(float afAmount);
    void RestoreStamina(float afAmount);
    void RestoreActionPoints(float afAmount);
    void RestoreRads(float afAmount);

    unsigned char ucUnknown110[0x1c0];
    unsigned int m_uFlags;                 // 0x2d0
    unsigned char ucUnknown2d4[0x2c];
    AIProcess* pCurrentProcess;            // 0x300
    unsigned char ucUnknown308[0x138];
    unsigned int uiMoreFlags;              // 0x440
};

class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
};

// src: RTTI (NiObject)
// src: PC_PDB_2019 (NiAVObject, 0x120 bytes: only the local transform m_kLocal at 0x30 is read here)
class NiAVObject : public NiObject
{
public:
    unsigned char ucUnknown010[0x20];
    NiTransform m_kLocal;               // 0x30
    unsigned char ucUnknown070[0xb0];
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, the Gamebryo array: vftable, base, max size, size)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* m_pBase;                     // 0x08
    unsigned short m_usMaxSize;     // 0x10
    unsigned short m_usSize;        // 0x12
    unsigned short m_usESize;       // 0x14
    unsigned short m_usGrowBy;      // 0x16
};

// src: PC_PDB_2019 (NiNode: m_kChildren at 0x120)
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class ProcessLists
{
public:
    void RunActorUpdate(Actor* apActor, bool abOnlyPackages, float afTimeDelta);
    bool QInInitAnimationPositionQueue(BSPointerHandle<Actor> ahActor) const;

    unsigned char ucUnknown000[0x20];
    int iNumberHighActors;          // 0x20
    unsigned char ucUnknown024[0x1f0];
    bool bRunSchedules;             // 0x214
};

class HandleManager;

// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
class BSPointerHandleManagerEntry
{
public:
    unsigned int m_handle;          // 00
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (the Actor instance): looks the object up by handle; the pointer comes back
    // holding one reference (the body of the verified kept copy)
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                (arSmartPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern const float DAT_142c49180;   // 2.0: kept as named constants (the literals do not bind; the game reloads them)
extern const float DAT_142d46b30;   // 750 squared
extern unsigned int DAT_145aa4390;   // a handle the followers are compared with (no name in the symbol map)
// A scene node whose first child gives the reference point for the face test (no name in the symbol map).
extern NiPointer<NiNode> DAT_145aa4358;
extern NiPointer<PlayerCharacter> pPlayer;
// src: PC_PDB_2019 (Calendar; the hour getter at 0x140d1dae0 has no name in the symbol map)
class Calendar
{
public:
    float FUN_140d1dae0() const;
};

extern Calendar* DAT_1458d0ac0;   // Calendar::pinstanceS

namespace
{
bool CheckFaceVisible(BSPointerHandle<Actor> ahActor);
}

// src: PC_PDB_2019 0x140f0bd00
void ProcessLists::RunActorUpdate(Actor* apActor, bool abOnlyPackages, float afTimeDelta)
{
    MemoryContextScope kMemoryContext(0x6d);

    if (bRunSchedules)
    {
        iNumberHighActors = 0;
        if (apActor)
        {
            unsigned int uiFlags = apActor->m_uFlags;
            if (((uint8_t)(uiFlags >> 9) & 1) == 0 &&
                ((uint8_t)(apActor->iFormFlags >> 0x15) & 1) == 0 &&
                ((uint8_t)(uiFlags >> 1) & 1) != 0 &&
                apActor->GetCurrentProcess() != 0 &&
                !QInInitAnimationPositionQueue(apActor->GetActorHandle()))
            {
                BSFaceGenNiNode* pFaceNode = apActor->GetFaceNodeSkinned();
                if (pFaceNode)
                {
                    NiAVObject* pChild;
                    if (DAT_145aa4358->m_kChildren.GetSize() > 0 && (pChild = DAT_145aa4358->m_kChildren.GetAt(0)) != 0 &&
                        CheckFaceVisible(apActor->GetActorHandle()) &&
                        !(apActor->GetDistanceSqFromPoint(pChild->m_kLocal.m_Translate) >= DAT_142d46b30))
                        pFaceNode->usFlags |= 0x800;
                    else
                        pFaceNode->usFlags &= 0xf7ff;
                    if (((uint8_t)(apActor->uiMoreFlags >> 3) & 1) != 0)
                        pFaceNode->usFlags |= 0x1000;
                    else
                        pFaceNode->usFlags &= 0xefff;
                }
                if (apActor->GetCurrentProcessType() == 0)
                {
                    ++iNumberHighActors;
                    bool bUpdated = true;
                    if (apActor->CanSkipActorUpdate())
                    {
                        apActor->GetCurrentProcess()->CheckforNewPackage(apActor, false);
                        bUpdated = false;
                        apActor->GetCurrentProcess()->SetSkippedLastUpdate(true);
                    }
                    else
                    {
                        apActor->Process(afTimeDelta);
                    }
                    if (pPlayer->IsSleepingorResting())
                    {
                        apActor->RestoreHealth(DAT_142c49180);
                        apActor->RestoreCondition(DAT_142c49180);
                        apActor->RestoreStamina(DAT_142c49180);
                        apActor->RestoreActionPoints(DAT_142c49180);
                        apActor->RestoreRads(DAT_142c49180);
                    }
                    if (bUpdated)
                    {
                        BSAutoWriteLock kLock(&apActor->spExtraList.pPtr->ExtraRWLock);
                        ExtraFollower* pFollowers = apActor->spExtraList.pPtr->GetFollowerExtra();
                        if (pFollowers)
                        {
                            pFollowers->RemoveNonFollowers(*apActor);
                            for (BSTArrayIterator<FollowerInfo> it = pFollowers->FollowerA.begin(), itEnd = pFollowers->FollowerA.end(); it != itEnd; ++it)
                            {
                                if ((*it).hFollower.iBits != DAT_145aa4390)
                                {
                                    NiPointer<Actor> sptarget;
                                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer((*it).hFollower, sptarget);
                                    if (sptarget)
                                    {
                                        if (sptarget->GetCurrentProcess() && sptarget->GetCurrentProcessType() != 0)
                                            sptarget->GetCurrentProcess()->SetLastTimeProcessed(DAT_1458d0ac0->FUN_140d1dae0() - 1.0f, true);
                                    }
                                }
                            }
                            if (pFollowers->FollowerA.size == 0)
                                apActor->spExtraList.pPtr->RemoveFollowerExtra();
                        }
                    }
                }
                if (!abOnlyPackages)
                    apActor->Update(0.0f);
            }
            else if (!abOnlyPackages)
            {
                apActor->UpdateNoAI(0.0f);
            }
        }
    }
    else if (!abOnlyPackages && apActor)
    {
        apActor->UpdateNoAI(afTimeDelta);
    }
}

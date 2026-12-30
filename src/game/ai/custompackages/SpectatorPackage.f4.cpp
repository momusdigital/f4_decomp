// Functions of game/ai/custompackages/SpectatorPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/TESCondition.h"
#include "TESObjectREFR.h"
#include "types/TESPackage.h"
#include "types/BGSDialogueBranch.h"
#include "types/PACKAGE_DATA.h"
#include "types/PackageSchedule.h"
#include "types/BGSTopicSubtypeUnion.h"
#include "types/PackageEventAction.h"
#include "NiAVObject.h"

// @f4 0x140f59490  game/ai/custompackages/SpectatorPackage.cpp:545
namespace ns_SpectatorPackage_Update {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float fAISpectatorRememberThreatTimer_uValue_str;


template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &aOther) : m_pObject(aOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
    T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &aRhs) { iBits = aRhs.iBits; return *this; }
    unsigned int iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
    static NiPointer<T> GetSmartPointer(const BSPointerHandle<T> &aHandle)
    {
        NiPointer<T> spResult;
        const unsigned int iBits = aHandle.iBits;
        if (iBits) {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            spResult = static_cast<T *>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
                (spResult.m_pObject->m_uiRefCount >> 11) != iIndex) {
                spResult = 0;
            }
        }
        return spResult;
    }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual bool IsDead(bool abNotEssential) const;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

enum DETECTION_PRIORITY { DETECTION_PRIORITY_3 = 3 };
class Actor : public TESObjectREFR {
public:
    bool IsKnockedOut() const;
    int RequestDetectionLevel(Actor *apTarget, DETECTION_PRIORITY aePriority);
    bool TestBoolFlag(unsigned int auiBit) const { return ((uiBoolFlags >> auiBit) & 1) != 0; }

    char pad_0030[0x2d0 - 0x30];
    unsigned int uiBoolFlags;
    char pad_02d4[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
    char pad_0308[0x380 - 0x308];
    BSPointerHandle<Actor> hCurrentCombatTarget;
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

class NiAVObject;
class NiNode {
public:
    struct VTable {
        void *inherited[61];
        void (*DetachChild)(NiNode *, NiAVObject *);
    };
    VTable *vtable;
};
class NiAVObject : public NiRefObject {
    unsigned char objectNETMembers[24];
public:
    NiNode *m_pkParent;
};

class SpectatorThreatInfo {
public:
    BSPointerHandle<Actor> GetSource() const { return hSource; }
    BSPointerHandle<Actor> GetTarget() const { return hTarget; }
    void Update();
    ~SpectatorThreatInfo() {
        NiAVObject *pGeometry = spDebugGeometry.m_pObject;
        if (pGeometry) {
            NiNode *pParent = pGeometry->m_pkParent;
            if (pParent)
                pParent->vtable->DetachChild(pParent, pGeometry);
            spDebugGeometry = 0;
        }
    }

    BSPointerHandle<Actor> hSource;
    BSPointerHandle<Actor> hTarget;
    unsigned int eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiPointer<NiAVObject> spDebugGeometry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T &operator[](unsigned int i) { return static_cast<T *>(this->data)[i]; }
    T &At(__int64 i) { return static_cast<T *>(this->data)[i]; }
    void RemoveFast(unsigned int auiIndex) {
        unsigned int uiRemaining = size - auiIndex - 1;
        unsigned int uiMoved = uiRemaining < 1 ? uiRemaining : 1;
        static_cast<T *>(this->data)[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiMoved, uiMoved, sizeof(T));
        --size;
    }
};


class SpectatorPackage : public TESPackage {
public:
    void Update(Actor *pOwner);
    void AddThreatFromActorToCombatTarget(Actor &aSourceActor);
private:
    void ComputeCenterPoint();
public:
    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f59490 (name, parameter and smart pointer local names)
void SpectatorPackage::Update(Actor *pOwner)
{
    bool bChanged = false;
    __int64 iSize = ThreatInfoList.size;
    for (__int64 i = 0; i < iSize; ++i) {
        SpectatorThreatInfo &rInfo = ThreatInfoList.At(i);
        if (rInfo.hSource.iBits != 0 && rInfo.hTarget.iBits != 0) {
            BSPointerHandleSmartPointer<Actor> spsource(rInfo.GetSource());
            BSPointerHandleSmartPointer<Actor> sptarget(rInfo.GetTarget());
            if (spsource) {
                BSPointerHandleSmartPointer<Actor> spsourceTarget(spsource->hCurrentCombatTarget);
                if (spsourceTarget && spsourceTarget != sptarget) {
                    AddThreatFromActorToCombatTarget(*pOwner);
                    bChanged = true;
                }
            }
        }
    }
    int iCount = ThreatInfoList.size;
    for (int i = 0; i < iCount; ++i) {
        SpectatorThreatInfo &rInfo = ThreatInfoList[i];
        NiPointer<Actor> spsource = ActorHandleManager::GetSmartPointer(rInfo.GetSource());
        NiPointer<Actor> sptarget = ActorHandleManager::GetSmartPointer(rInfo.GetTarget());
        if (!(GetTickCount64() > rInfo.iLastPerceivedTime + 2000))
            continue;
        if ((float)GetTickCount64() > fAISpectatorRememberThreatTimer_uValue_str * 1000.0f + (float)rInfo.iLastPerceivedTime) {
            ThreatInfoList.RemoveFast(i);
                --iCount;
                --i;
                bChanged = true;
        } else {
            if (sptarget && (sptarget->IsDead(false) || sptarget->IsDeleted() || sptarget->TestBoolFlag(31) || sptarget->IsKnockedOut())) {
                    rInfo.hTarget = BSPointerHandle<Actor>();
                    bChanged = true;
                    continue;
                }
                if (spsource) {
                    if (pOwner->pCurrentProcess && pOwner->RequestDetectionLevel(spsource, DETECTION_PRIORITY_3) <= 0)
                        continue;
                    BSPointerHandleSmartPointer<Actor> spcombatTarget(spsource->hCurrentCombatTarget);
                    if (sptarget && spcombatTarget != sptarget)
                        continue;
                }
                bChanged = true;
                rInfo.Update();
                continue;
        }
    }
    if (bChanged)
        ComputeCenterPoint();
}
}   // namespace ns_SpectatorPackage_Update

// @f4 0x140f59a90  game/ai/custompackages/SpectatorPackage.cpp:475
namespace ns_SpectatorPackage_MakeCombatComment {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& other) {
        uiHandle = other.uiHandle;
        return *this;
    }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
    static BSPointerHandle<T> CreateHandle(T* apObject);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;
enum DIALOGUE_TYPE { DIALOGUE_TYPE_COMBAT = 7 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_OBSERVE_COMBAT = 0x54 };

class AIProcess {
public:
    void SetGreetingFlag(bool abFlag);
    bool GetGreetingFlag() const;
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

class Actor : public TESObjectREFR {
public:
    void StopMoving(float afDelta);
    char pad30[0x300 - 0x30];
    AIProcess* currentProcess;
    char pad308[0x37c - 0x308];
    BSPointerHandle<Actor> dialogueItemTarget;
};

static inline BSPointerHandle<Actor> GetHandle(Actor* apObject)
{
    if (apObject && !(apObject->uiRefCount & 0x3ff))
        return BSPointerHandle<Actor>();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apObject);
}

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int aMax);
}

extern const float real_3f800000;
extern float fAISocialchanceForConversation_uValue_str;
extern float fAISpectatorCommentTimer_uValue_str;
extern float appTimer_fDelta;

class SpectatorThreatInfo {
public:
    BSPointerHandle<Actor> GetSource() const { return hSource; }
    BSPointerHandle<Actor> GetTarget() const { return hTarget; }

    BSPointerHandle<Actor> hSource;
    BSPointerHandle<Actor> hTarget;
    char pad08[0x38];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

class TESPackage {
public:
    virtual ~TESPackage();
    char pad08[0xc8 - 0x08];
};

class SpectatorPackage : public TESPackage {
public:
    void MakeCombatComment(Actor* apActor, bool bflag);

    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    float EventCenter[3];
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    NiAVObject* spDebugGeometry;
};

// src: PC_PDB_2019 0x140f59a90
void SpectatorPackage::MakeCombatComment(Actor* apActor, bool bflag)
{
    if (!bflag) {
        apActor->currentProcess->SetGreetingFlag(false);
        apActor->StopMoving(real_3f800000);
        return;
    }
    if (ThreatInfoList.size > 0) {
        int iChance = BSRandom::UnsignedInt(0xffffffff) % 100;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ThreatInfoList[0].GetTarget(), sptarget);
        if (sptarget) {
            Actor* ptarget = sptarget->cFormType == 0x41 ? sptarget.pObject : 0;
            if (ptarget) {
                if (apActor->currentProcess && !apActor->currentProcess->GetGreetingFlag()
                    && !((float)iChance >= fAISocialchanceForConversation_uValue_str) && fConversationTimer <= 0.0f) {
                    apActor->dialogueItemTarget = GetHandle(ptarget);
                    apActor->currentProcess->ProcessGreet(apActor, DIALOGUE_TYPE_COMBAT, DIALOGUE_SUBTYPE_OBSERVE_COMBAT, sptarget, 0, false, false, true, false);
                    fConversationTimer = fAISpectatorCommentTimer_uValue_str;
                }
                fConversationTimer -= appTimer_fDelta;
            }
        }
    }
}
}   // namespace ns_SpectatorPackage_MakeCombatComment

// @f4 0x140f59dd0  game/ai/custompackages/SpectatorPackage.cpp:719
namespace ns_SpectatorPackage_AddThreatFromActorToCombatTarget {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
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
};
// src: reasoned layout (an entry of the handle table: the handle bits, then the object)
class BSPointerHandleManagerEntry
{
public:
    unsigned int uiHandle;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class M> class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const ActorHandle& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject));
            if (!(entry.uiHandle & 0x4000000) || (entry.uiHandle & 0x3e00000) != uiAge ||
                (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;
class SpectatorThreatInfo {
public:
    ActorHandle hThreatSource;   // 00  src: reasoned name (the actor making the threat)
    ActorHandle hThreatTarget;   // 04  src: reasoned name (the actor it threatens)
    int32_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    float uiUnknown18; // meaning unknown
    NiPoint3 uiUnknown1C; // meaning unknown
    NiPoint3 uiUnknown28; // meaning unknown
    bool uiUnknown34; // meaning unknown
    bool uiUnknown35; // meaning unknown
    NiPointer<NiRefObject> uiUnknown38; // meaning unknown
    void SetupThreatFromActorToCombatTarget(Actor&);
};
template<> class BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int);
};

enum PACKAGE_PROCEDURE_TYPE : int;

class SpectatorPackage : public TESPackage {
public:
    void AddThreatFromActorToCombatTarget(Actor& aSourceActor);
private:
    uint64_t iLastPathRequestTime;
    float fTimer, fConversationTimer, fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    void ComputeCenterPoint();
};

// src: PC_PDB_2019 0x140f59dd0
void SpectatorPackage::AddThreatFromActorToCombatTarget(Actor& aSourceActor)
{
    NiPointer<Actor> sptargetActor;
    ActorHandle target = aSourceActor.hCurrentCombatTarget;
    ActorHandleManager::GetSmartPointer(target, sptargetActor);

    SpectatorThreatInfo* info = 0;
    const unsigned int count = ThreatInfoList.size;
    for (__int64 i = 0; i < count; ++i) {
        SpectatorThreatInfo* entry = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data) + i;
        ActorHandle source = entry->hThreatSource;
        NiPointer<Actor> spthreatSource;
        ActorHandleManager::GetSmartPointer(source, spthreatSource);
        ActorHandle victim = entry->hThreatTarget;
        NiPointer<Actor> spthreatTarget;
        ActorHandleManager::GetSmartPointer(victim, spthreatTarget);
        if (spthreatSource.m_pObject == &aSourceActor && spthreatTarget.m_pObject == sptargetActor.m_pObject) {
            info = entry;
            break;
        }
    }
    if (!info) {
        unsigned int index = ThreatInfoList.size;
        ThreatInfoList.SetSize(index + 1);
        info = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data) + index;
    }
    info->SetupThreatFromActorToCombatTarget(aSourceActor);
    ComputeCenterPoint();
}
}   // namespace ns_SpectatorPackage_AddThreatFromActorToCombatTarget

// @f4 0x140f5a0b0  game/ai/custompackages/SpectatorPackage.cpp:779
namespace ns_SpectatorPackage_RemoveActorAsThreatSourceOrTarget {



class NiNode;
template <class T> class NiPointer;

// src: modding community, named-object controller and extra-data fields
class NiObjectNET : public NiRefObject
{
public:
    BSFixedString name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extraData;
};

// src: NiAVObject::GetParent
class NiAVObject : public NiObjectNET
{
public:
    // Inherited scene graph operations preceding NiNode's child operations.
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();
    virtual void UnresolvedSlot47();
    virtual void UnresolvedSlot48();
    virtual void UnresolvedSlot49();
    virtual void UnresolvedSlot50();
    virtual void UnresolvedSlot51();
    virtual void UnresolvedSlot52();
    virtual void UnresolvedSlot53();
    virtual void UnresolvedSlot54();
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    NiNode* parent;
};

// src: RTTI and NiNode child-management methods
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
};

// src: PC_PDB_2019 (NiPointer<T>: an owning pointer to a reference-counted object)
template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(0) {}

    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = pointer;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pointer = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

    bool operator==(const T* other) const { return pointer == other; }
    bool operator!=(const T* other) const { return pointer != other; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int ReuseBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry)
class BSPointerHandleManagerEntry
{
public:
    unsigned int m_handle;
    BSHandleRefObject* m_pObject;
};
// src: reasoned name (the handle manager's entry table)
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T Object;
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result)
    {
        unsigned int uiHandle = handle.handle.value;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            result = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                (result->m_uiRefCount >> 11) != uiIndex) {
                result = 0;
            }
        } else {
            result = 0;
        }
        return result != 0;
    }
};

// src: PC_PDB_2019 symbols (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >, the type
// ActorAndProcess's constructor takes): looks the handle up when it is built and owns the reference
template <class Manager>
class BSPointerHandleSmartPointer
{
    typedef typename Manager::Object Object;

public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<Object> handle)
    {
        Manager::GetSmartPointer(handle, pointer);
    }

    bool operator==(const Object* other) const { return pointer == other; }

private:
    NiPointer<Object> pointer;
};

// src: SpectatorThreatInfo::GetAvoidNode and the source and target lookups
class SpectatorThreatInfo
{
public:
    ~SpectatorThreatInfo()
    {
        if (spDebugGeometry.get()) {
            if (NiNode* pParent = spDebugGeometry->parent)
                pParent->DetachChild(spDebugGeometry.get());
            spDebugGeometry = 0;
        }
    }

    BSPointerHandle<Actor> hThreatSource;
    BSPointerHandle<Actor> hThreatTarget;
    NiPoint3 threatOrigin;
    NiPoint3 threatCenter;
    NiPoint3 threatDirection;
    float threatRadius;
    float threatHeight;
    float threatDuration;
    NiPointer<NiAVObject> spDebugGeometry;
};

static_assert(sizeof(SpectatorThreatInfo) == 64, "SpectatorThreatInfo layout");


struct TESPackageSchedule
{
    signed char month;
    signed char dayOfWeek;
    unsigned char date;
    signed char hour;
    signed char minute;
    unsigned char repeat;
    unsigned int duration;
};


// src: RTTI and TESPackage accessors
class TESPackage : public TESForm
{
    PACKAGE_DATA packageData;
    TESPackageSchedule schedule;
    class TESConditionItem* conditions;
    class PackageLocation* location;
    class PackageTarget* target;
    class BGSIdleCollection* idles;
    class TESPackageData* data;
    class TESQuest* ownerQuest;
    PackageEventAction onBegin;
    PackageEventAction onEnd;
    PackageEventAction onChange;
    class TESCombatStyle* combatStyle;
    class PackageLocation* secondLocation;
    class PackageLocation* searchLocation;
};

static_assert(sizeof(TESPackage) == 200, "TESPackage layout");

// src: BSTArrayBase::MoveItems and SpectatorThreatInfo array specializations
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }

    void RemoveAt(unsigned int index)
    {
        unsigned int moveCount = 1;
        const unsigned int afterIndex = size - index - 1;
        if (afterIndex < moveCount)
            moveCount = afterIndex;

        (*this)[index].~T();
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        --size;
    }
};

class SpectatorPackage : public TESPackage
{
public:
    void RemoveActorAsThreatSourceOrTarget(Actor& aActor);

private:
    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f5a0b0
void SpectatorPackage::RemoveActorAsThreatSourceOrTarget(Actor& aActor)
{
    int threatCount = static_cast<int>(ThreatInfoList.size);
    for (int index = 0; index < threatCount; ++index)
    {
        SpectatorThreatInfo& threat = ThreatInfoList[index];
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorHandleSmartPointer;
        ActorHandleSmartPointer spthreatSource(threat.hThreatSource);
        ActorHandleSmartPointer spthreatTarget(threat.hThreatTarget);

        if (spthreatSource == &aActor || spthreatTarget == &aActor)
        {
            ThreatInfoList.RemoveAt(index);
            --threatCount;
            --index;
        }
    }
}
}   // namespace ns_SpectatorPackage_RemoveActorAsThreatSourceOrTarget

// @f4 0x140f5b6a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems {
class NiAVObject;
class NiNode {
public:
    struct VTable {
        void* inherited[61];
        void (*DetachChild)(NiNode*, NiAVObject*);
    };
    VTable* vtable;
};


class NiAVObject : public NiRefObject {
    unsigned char objectNETMembers[24];
public:
    NiNode* m_pkParent;
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void reset() {
        T* previous = m_pObject;
        if (previous) {
            m_pObject = 0;
            previous->DecRefCount();
        }
    }
};

class SpectatorThreatInfo {
    unsigned hSource, hTarget;
    unsigned eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiPointer<NiAVObject> spDebugGeometry;
public:
    ~SpectatorThreatInfo() {
        NiAVObject* geometry = spDebugGeometry.m_pObject;
        if (geometry) {
            NiNode* parent = geometry->m_pkParent;
            if (parent)
                parent->vtable->DetachChild(parent, geometry);
            spDebugGeometry.reset();
        }
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140f5b6a0
void BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    SpectatorThreatInfo* next = static_cast<SpectatorThreatInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SpectatorThreatInfo();
}
}   // namespace ns_BSTArray_SpectatorThreatInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x142ab2350  game/ai/custompackages/SpectatorPackage.cpp:52
namespace ns_init_bDebugSpectatorThreats {
// src: PC_PDB_2019 0x142ab2350: bDebugSpectatorThreats. One definition, two functions: its dynamic initializer 0x142ab2350 and its atexit
// destructor 0x142be6a50.
SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);
}   // namespace ns_init_bDebugSpectatorThreats

// @f4 0x142be6a50
// src: PC_PDB_2019 0x142ab2350: bDebugSpectatorThreats. One definition, two functions: its dynamic initializer 0x142ab2350 and its atexit
// destructor 0x142be6a50.
SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);

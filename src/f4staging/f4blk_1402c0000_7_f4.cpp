// src/f4staging/f4blk_1402c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1402c76a0
namespace f4m_1402c76a0 {
class HandleManager;
class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class ExtraSayToTopicInfo;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraSayToTopicInfo* GetSayToExtra() const;     // src: PC_PDB_2019 0x14008f5c0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (the extra data list at 100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[(0x100 - 0x30) / 8];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    TESTopic* GetSpeakingTopic() const;             // src: PC_PDB_2019 0x140e2b7d0
    void SetSpeakingTopic(TESTopic* apTopic);       // src: PC_PDB_2019 0x140e2b7b0
};

// src: RTTI (Actor)
// src: modding-community layout (the current process at 300)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk108[(0x300 - 0x108) / 8];
    AIProcess* pCurrentProcess; // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: keeps the NiPointer as a member; derived from NiPointer, the release at the end is a call and a return
// instead of the tail jump into DeleteThis.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: RTTI (ExtraSayToTopicInfo)
// src: reasoned layout (the topic at 18, the done flag at 51, the sound id at 54)
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    TESTopic* pTopic;           // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint8_t unk50;              // 50
    bool bDone;                 // 51
    uint16_t unk52;             // 52
    unsigned int uiSoundID;     // 54
};

// src: PC_PDB_2019 (RadioManager)
namespace RadioManager
{
    void StopSceneSounds(unsigned int auiSceneID);  // src: PC_PDB_2019 0x140cc2830
}

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20[(0xa8 - 0x20) / 8];
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned name (QKeepsRunning in virtual slot 6: an action that ends while it is false counts as complete)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual bool QKeepsRunning();

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSSceneActionRadio; 0x68 bytes)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void EndAction(BGSScene* apParentScene);     // virtual slot 19

    TESTopic* pTopic;                       // 20
    BGSSoundDescriptorForm* pSound;         // 28
    BGSSoundOutput* pOutputModel;           // 30
    BGSKeyword* pSubtypeKeyword;            // 38
    BGSSoundDescriptorForm* pTopicSound;    // 40
    float fSoundDuration;                   // 48
    unsigned int uiSoundID;                 // 4c
    bool bSoundDone;                        // 50
    TESTopic* pCurrentTopic;                // 58
    float fFailTimer;                       // 60
};

// src: PC_PDB_2019 0x1402c76a0
void BGSSceneActionRadio::EndAction(BGSScene* apParentScene)
{
    // Look up the reference that fills this action's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; a holder that looks the handle up in
    // its own constructor keeps the action in another saved register and reloads the reference at the release.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    if (spref) {
        ExtraSayToTopicInfo* pSayTo = spref->pExtraList->GetSayToExtra();
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        if (pSayTo) {
            // The reference is saying this action's line: mark it done and stop the scene's radio sounds.
            if (pSayTo->pTopic == pCurrentTopic && uiSoundID == pSayTo->uiSoundID) {
                pSayTo->bDone = true;
                RadioManager::StopSceneSounds(apParentScene->iFormID);
            }
        } else if (pActor && pActor->pCurrentProcess && pActor->pCurrentProcess->GetSpeakingTopic() == pCurrentTopic) {
            // An actor still speaking this action's topic stops speaking it.
            pActor->pCurrentProcess->SetSpeakingTopic(0);
        }
    }
    // Reset the action for its next run.
    fFailTimer = 0.0f;
    if (!QKeepsRunning())
        bActionComplete = true;
    bActive = false;
    iFlags &= ~0x4000;
    bSoundDone = false;
    pTopicSound = 0;
    pCurrentTopic = 0;
    fSoundDuration = -1.0f;
    uiSoundID = 0xffffffff;
}
}   // namespace f4m_1402c76a0

// @f4 0x1402c7ce0
namespace f4m_1402c7ce0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    static void DialogueConversationCallBack(void* apData, bool abStarted);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



class BGSLoadFormBuffer;
class BGSScenePhase;
class BGSSceneAction;

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// A quest; its aliases name the references that fill them.  src: f4decomp_symbols.json (TESQuest::GetAliasedRef)
class TESQuest : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown1402c7ce0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A list of conditions.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    void* pHead;
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// A scene of a quest.  src: PC_PDB_2019 BGSScene (layout)
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    uint32_t m_uFlags;
    Unknown1402c7ce0Array<BGSScenePhase*> PhasesA;
    Unknown1402c7ce0Array<unsigned int> ActorsA;
    Unknown1402c7ce0Array<unsigned int> ActorFlagsA;
    Unknown1402c7ce0Array<unsigned int> ActorProgressionFlagsA;
    Unknown1402c7ce0Array<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    bool bShouldNotRotateToTrack;
};

// One action of a scene.  src: PC_PDB_2019 BGSSceneAction
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apBuffer);

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;
class BGSSoundDescriptorForm;

// A scene action that plays a topic over the radio.  src: PC_PDB_2019 BGSSceneActionRadio
class BGSSceneActionRadio : public BGSSceneAction {
public:
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*);

    TESTopic* pTopic;
    BGSSoundDescriptorForm* pSound;
    BGSSoundOutput* pOutputModel;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundDescriptorForm* pTopicSound;
    float fSoundDuration;
    unsigned int uiSoundID;
    bool bSoundDone;
    TESTopic* pCurrentTopic;
    float fFailTimer;
};

// Restarts the conversation callback of the speaking actor of an action still running.
// src: PC_PDB_2019 0x1402c7ce0
void BGSSceneActionRadio::InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*)
{
    if (bActive && !bActionComplete) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
        if (spref) {
            Actor::DialogueConversationCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(spref->iFormID)), true);
        }
    }
}
}   // namespace f4m_1402c7ce0

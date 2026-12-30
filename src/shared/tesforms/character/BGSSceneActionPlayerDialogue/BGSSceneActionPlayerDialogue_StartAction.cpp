#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/BGSKeyword.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSSoundOutput.h"
#include "types/TESPackage.h"

// src: PC_PDB_2019 0x1402c4690 (function name, the parameter apParentScene and the locals spref,
// spfurniture, sphead and spitem)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class AIProcess;
class BGSScene;
class HandleManager;
class MenuTopicManager;
class PlayerCharacter;
class TESTopic;
class TESTopicInfo;
class TESFile;
class TESFurniture;
class TESObjectCELL;
class TESQuest;

enum SCENE_ACTION_TYPE;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SAPR_POSITIVE = 0,
    SAPR_NEGATIVE = 1,
    SAPR_NEUTRAL = 2,
    SAPR_QUESTION = 3,
    SAPR_COUNT = 4,
    SAPR_NONE = 4
};

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex, IsBitwiseNull, operator== and the static hNull;
// the handle manager's interface reads the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << IndexBits) - 1) << IndexBits
    };

    static const BSUntypedPointerHandle<IndexBits, AgeBits> hNull;

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }
    operator unsigned int() const { return iBits; }

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: a static member the shared map does not
// name, so it is read through its address.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (class template, base, the copy constructor, the constructor from the base handle and the assignments)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}

    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = static_cast<unsigned int>(ahThat);
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = static_cast<unsigned int>(ahThat);
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
    // src: PC_PDB_2019 0x1400229c0 (CreateHandle for Actor, its parameter apObject)
    static H CreateHandle(T* apPtr);
    // src: PC_PDB_2019 0x1400234e0 (GetHandle for Actor, inlined here; its kept copy tests the pointer and the reference
    // count and returns hNull or CreateHandle; body as in the verified claim of 0x140d79580)
    static H GetHandle(T* apObject)
    {
        if (apObject && !(apObject->m_uiRefCount & BSHandleRefObject::REFCOUNT_MASK))
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apObject);
    }
};

// src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }

    BSPointerHandleSmartPointer& operator=(ObjectType* apObject)
    {
        NiPointer<ObjectType>::operator=(apObject);
        return *this;
    }
};

// src: PDB 1.10.155 (class template, base, allocator and base, the size accessor and the element access; the shared
// BSTArray header declares no element access)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 0x140315130 (QMustExitToTalk)
// src: PDB 1.10.155 (class, bases; the size, 0x1a0)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class, base, member)
class TESFurniture : public TESBoundObject
{
public:
    bool QMustExitToTalk();

    uint8_t unknown068[0x138];
};

// AIProcess::GetCurrentFurniture (src: PDB 1.10.155): the shared map has no real name at this address.
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;
    void SetScriptHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
    void ClearScriptHeadTrackTarget(Actor* apForActor);
    void SetTalkingtoPC(bool abTalking);
    void SetAwarePlayerTimer(float afTimer);

    uint8_t unknown000[0xe8];
};

// src: PDB 1.10.155 (class, the first two bases, the destructor, the members, GetHandle and the virtual functions
// the code calls, at their slots; the other slots are gaps named by their offset; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual bool IsTalking() const;
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();


protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;   // b8
    OBJ_REFR data;                // c0
    uint8_t unknown0f0[0x20];
};

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), the player's reference: a static member the shared map does not
// name, so it is read through its address.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (class, base, the members, GetDialogueItemTarget and SetDialogueItemTarget with their parameters,
// the non-virtual functions the code calls and the new virtual functions at their slots; the other slots are gaps
// named by their offset; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;
    bool IsInSittingSleepingState(bool abIncludeMount);
    bool IsTryingToEnterFurniture() const;
    // Actor::SetSceneRotationHeadTrack (src: PDB 1.10.155, its parameter abSceneRotation): the shared map has no real
    // name at this address.
    void SetSceneRotationHeadTrack(bool abSceneHeadTrackRotation);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDialogueItemTarget() { return hDialogueItemTarget; }
    void SetDialogueItemTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) { hDialogueItemTarget = ahTarget; }

    uint8_t unknown110[0x1f0];
    AIProcess* pCurrentProcess;   // 300
    uint8_t unknown308[0x74];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;   // 37c
    uint8_t unknown380[0x110];
};

// src: PDB 1.10.155 (class, base, the members StartDialogueRotation reaches and the flag byte at its offset; the
// size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    void StartDialogueRotation(TESObjectREFR* apRef, bool abForce);

    uint8_t unknown490[0x970];
    bool bStaminaTutorialShown : 1;    // e00 bit 0
    bool bGoToJailQueued : 1;          // e00 bit 1
    bool bDoorAutosaveQueued : 1;      // e00 bit 2
    bool bSprintToggled : 1;           // e00 bit 3
    bool bUseHighSpeedLoading : 1;     // e00 bit 4
    bool bSceneActionActive : 1;       // e00 bit 5
    bool bSayingHello : 1;             // e00 bit 6
    bool bDisabledRadio : 1;           // e00 bit 7
    uint8_t unknown0e01[0xf];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// hPlayer (src: PDB 1.10.155), the player's actor handle: a .data global the shared map does not name, so it is read
// through its address.
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;

// bchallengesent (src: PDB 1.10.155), the dialogue challenge flag: a .data global the shared map does not name, so it
// is read through its address. Q14: file-local (static) in this unit: the game compares ePlayerInput before this
// store, which VS2012 schedules only when the flag cannot alias *this (an extern flag keeps the store first).
static bool bchallengesent;

// src: PC_PDB_2019 0x1405dcf60 (GetAliasedRef, its parameter aiAliasID); src: PDB 1.10.155 (class; the size, 0x2f0)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int aiAliasID) const;

    uint8_t unknown000[0x2f0];
};

// src: PDB 1.10.155 (class; the members, the size, 0xe8)
class BGSScene : public TESForm
{
public:
    // BGSScene::QPlayerDialogueScene (src: PDB 1.10.155): the shared map has no name at this address.
    bool QPlayerDialogueScene() const;

    uint8_t unknown020[0x88];
    TESQuest* pParentQuest;        // a8
    BGSScene* pTemplateScene;      // b0
    unsigned int uiFlags;          // b8
    uint8_t unknown0bc[0x24];
    bool bShouldNotRotateToTrack;  // e0
    uint8_t unknown0e1[0x7];
};

// src: PDB 1.10.155 (class, the members and the member functions the code calls; the size, 0x60)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue();
    bool Initialize(TESObjectREFR* apSpeaker, bool abForceGreet, TESTopicInfo* apGreetingInfo, bool abSkipSpeakGreeting);
    void SetSpeaker(TESObjectREFR* apRef);
    void SetCanSkip(bool abSkip);

    uint8_t unknown000[0x4c];
    bool bMenuOpen;   // 4c
    uint8_t unknown04d[0x13];
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155),
// which the game reads where the code calls QInstance().
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// fAICommentWaitingForPlayerInput (src: PDB 1.10.155), a float game setting: a .data global the shared map does not
// name, so it is read through its address.
extern SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput;

// fAISwitchHeadtrackTargetTimerMin (src: PDB 1.10.155), a float game setting: a .data global the shared map does not
// name, so it is read through its address.
extern SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin;

// fAISwitchHeadtrackTargetTimerMax (src: PDB 1.10.155), a float game setting: a .data global the shared map does not
// name, so it is read through its address.
extern SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax;

// src: PC_PDB_2019 0x141b12de0 (Int, its parameters aMin and aMax)
namespace BSRandom
{
    int Int(int aMin, int aMax);
}

// src: PC_PDB_2019 0x1406606a0 (GetRandomBetween, its parameters afMin and afMax)
class CombatFormulas
{
public:
    static float GetRandomBetween(float afMin, float afMax);
};

// src: PDB 1.10.155 (class, the destructor, members; the size, 0x20)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apParentScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apCopy);
    virtual bool QIsLooping() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* apParentScene) const;
    virtual SCENE_ACTION_TYPE GetActionType() const;
    virtual bool QActionCanEnd() const;
    virtual bool IsPackageActive(BGSScene* apParentScene, TESPackage* apPackage, Actor* apActor) const;
    virtual void LoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveFormBuffer);
    virtual void Revert(BGSLoadFormBuffer* apLoadFormBuffer);
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void ResetActionData(BGSScene* apParentScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* apParentScene);
    virtual void StartAction(BGSScene* apParentScene);
    virtual void EndAction(BGSScene* apParentScene);
    virtual void CleanUpActionActor(BGSScene* apParentScene);
    virtual void UpdateAction(BGSScene* apParentScene);

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14 bit 0
    bool bActionComplete : 1;       // 14 bit 1
    uint8_t unknown016[0x2];
    unsigned int iUniqueID : 30;    // 18
    uint8_t unknown01c[0x4];
};

// src: PDB 1.10.155 (class, base, the static member, members, QFaceHeadTrackTarget; the size, 0x90)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual bool QFaceHeadTrackTarget(const BGSScene* apParentScene) const;

    static unsigned int pResponseUsesSubtypeFlagA[8];

    TESTopic* pResponseTopicsA[4];             // 20
    BGSKeyword* pResponseSubtypeKeywordsA[4];  // 40
    BGSSoundOutput* pOutputModel;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> iHeadTrackTargetA;   // 68
    unsigned int iHeadTargetValue;             // 80
    float fHeadTrackChangeTimer;               // 84
    TESTopic* pCurrentTopic;                   // 88
};

// src: PDB 1.10.155 (class, base, the members, StartAction and EndAction; the size, 0xe8)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual void StartAction(BGSScene* apParentScene);
    virtual void EndAction(BGSScene* apParentScene);

    unsigned int iDialogueTarget;                  // 90
    uint8_t unknown094[0x4];
    TESTopic* pNPCResponseTopicsA[4];              // 98
    BGSKeyword* pNPCResponseSubtypeKeywordsA[4];   // b8
    TESTopic* pTopic;                              // d8
    SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;   // e0
    uint8_t unknown0e4[0x4];
};

// src: PC_PDB_2019 0x1402c4690
void BGSSceneActionPlayerDialogue::StartAction(BGSScene* apParentScene)
{
    iFlags &= 0xf9ffbfff;
    bActive = true;

    bchallengesent = false;

    if (ePlayerInput == SAPR_NONE)
        iFlags &= 0xfdffffff;

    TESQuest* pQuest = apParentScene->pParentQuest;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(
        pQuest->GetAliasedRef(iActorID));

    if (spref)
    {
        Actor* pActor = spref->cFormType == 'A' ? static_cast<Actor*>(spref.getPtr()) : 0;

        if (spref->IsDead(true) || ((unsigned char)(spref->iFormFlags >> 11) & 1) || ((unsigned char)(spref->iFormFlags >> 5) & 1))
        {
            EndAction(apParentScene);
            return;
        }

        if (pActor)
        {
            if (pActor->GetCommandingActor() != BSUntypedPointerHandle_21_5_hNull)
            {
                EndAction(apParentScene);
                return;
            }

            AIProcess* pProcess = pActor->pCurrentProcess;
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurniture(
                pProcess->GetCurrentFurniture());

            if (spfurniture)
            {
                TESFurniture* pFurniture = static_cast<TESFurniture*>(spfurniture->data.pObjectReference);
                if (pFurniture->QMustExitToTalk() &&
                    (pActor->IsInSittingSleepingState(false) || pActor->IsTryingToEnterFurniture()) &&
                    !pActor->IsTryingToEnterFurniture())
                {
                    pActor->InitiateGetUpPackage();
                }
            }

            pPlayer_2->bSceneActionActive = true;

            if (pActor->IsDead(true) || ((unsigned char)(pActor->iFormFlags >> 11) & 1) || ((unsigned char)(pActor->iFormFlags >> 5) & 1) ||
                !pActor->pCurrentProcess)
            {
                EndAction(apParentScene);
            }
            else if (pActor == TESObjectREFR_pPlayerRefr)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sphead(
                    pQuest->GetAliasedRef(iDialogueTarget));
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spitem(
                    pPlayer_2->GetDialogueItemTarget());

                if (!sphead)
                {
                    TESObjectREFR* pDialogueRef = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue()
                                                       ? BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue()
                                                       : spitem;
                    if (pDialogueRef)
                        sphead = pDialogueRef;
                }

                if (sphead)
                {
                    pProcess->SetScriptHeadTrackTarget(pActor, sphead);

                    Actor* pDialogueActor = sphead->cFormType == 'A' ? static_cast<Actor*>(sphead.getPtr()) : 0;

                    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
                    {
                        if (pDialogueActor)
                            pDialogueActor->SetDialoguewithPlayer(true, false, 0);
                        else
                            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->Initialize(sphead, true, 0, false);
                    }
                    else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue() != sphead)
                    {
                        if (pDialogueActor && pDialogueActor->pCurrentProcess)
                            pDialogueActor->pCurrentProcess->SetTalkingtoPC(true);
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetSpeaker(sphead);
                        pPlayer_2->StartDialogueRotation(sphead, false);
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetCanSkip(false);
                    }
                    else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue() && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue()->IsTalking())
                    {
                        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SetCanSkip(true);
                    }
                }
            }
            else
            {
                pPlayer_2->pCurrentProcess->SetAwarePlayerTimer(fAICommentWaitingForPlayerInput.Float());
                pPlayer_2->pCurrentProcess->SetScriptHeadTrackTarget(pPlayer_2, spref);
                pProcess->SetScriptHeadTrackTarget(pActor, pPlayer_2);
                pActor->SetSceneRotationHeadTrack(QFaceHeadTrackTarget(apParentScene));
            }

            if (((unsigned char)(iFlags >> 17) & 1) != 0)
            {
                pProcess->SetScriptHeadTrackTarget(pActor, pPlayer_2);

                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sphead(
                    pQuest->GetAliasedRef(iDialogueTarget));
                if (sphead)
                    pActor->SetDialogueItemTarget(sphead->GetHandle());
                else
                    pActor->SetDialogueItemTarget(hPlayer_2);

                if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
                {
                    bool bPlayerDialogueScene = apParentScene->pTemplateScene
                                                    ? apParentScene->pTemplateScene->QPlayerDialogueScene()
                                                    : ((unsigned char)(apParentScene->uiFlags >> 5) & 1) != 0;
                    if (bPlayerDialogueScene)
                        pActor->SetDialoguewithPlayer(true, false, 0);
                }

                if (!QFaceHeadTrackTarget(apParentScene))
                    apParentScene->bShouldNotRotateToTrack = true;
            }
            else
            {
                if (iHeadTrackTargetA.QSize() != 0)
                {
                    iHeadTargetValue = BSRandom::Int(0, iHeadTrackTargetA.QSize());
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sphead(
                        pQuest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));

                    if (sphead)
                    {
                        pProcess->SetScriptHeadTrackTarget(pActor, sphead);
                        Actor* pHeadActor = sphead->cFormType == 'A' ? static_cast<Actor*>(sphead.getPtr()) : 0;
                        if (pHeadActor)
                        {
                            pActor->SetDialogueItemTarget(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pHeadActor));
                        }
                        fHeadTrackChangeTimer =
                            CombatFormulas::GetRandomBetween(fAISwitchHeadtrackTargetTimerMin.Float(), fAISwitchHeadtrackTargetTimerMax.Float());
                        if (!QFaceHeadTrackTarget(apParentScene))
                            apParentScene->bShouldNotRotateToTrack = true;
                    }
                    else
                    {
                        pProcess->ClearScriptHeadTrackTarget(pActor);
                        if (!QFaceHeadTrackTarget(apParentScene))
                            apParentScene->bShouldNotRotateToTrack = false;
                    }
                }
                else
                {
                    pProcess->ClearScriptHeadTrackTarget(pActor);
                    if (!QFaceHeadTrackTarget(apParentScene))
                        apParentScene->bShouldNotRotateToTrack = false;
                }
            }
        }

        if (spref.getPtr() != TESObjectREFR_pPlayerRefr)
        {
            if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
            {
                if (pActor)
                    pActor->SetDialoguewithPlayer(true, false, 0);
                else
                    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->Initialize(spref, true, 0, false);
            }
            else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetActorIsInDialogue() != spref)
            {
                if (pActor)
                    pActor->pCurrentProcess->SetTalkingtoPC(true);
                if (pPlayer_2->Is3rdPersonVisible())
                    pPlayer_2->StartDialogueRotation(spref, false);
            }
        }
    }
}

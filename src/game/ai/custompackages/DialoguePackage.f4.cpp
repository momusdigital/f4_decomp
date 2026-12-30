// Functions of game/ai/custompackages/DialoguePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "types/BGSScene.h"

// @f4 0x140f52930  game/ai/custompackages/DialoguePackage.cpp:27
namespace ns_DialoguePackage_ctor_BSPointerHandle {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : kHandle(arHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        kHandle.uiBits = arHandle.kHandle.uiBits;
        return *this;
    }

    Handle kHandle;
};



// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void PauseCurrentDialogue(bool abPause) throw();   // slot 174 (+0x570) (name assumed)

    void IncRefCount() { kHandleRefObject.IncRefCount(); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x18];
    BSHandleRefObject kHandleRefObject;  // 0x20
};



// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

class DialoguePackage;

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    void CheckForClosestConversation(Actor* apSpeaker, Actor* apTarget, DialoguePackage* apPackage) throw();
};

extern PlayerCharacter* pPlayer_2;   // the player

// src: PC_PDB_2019 (TESPackage, 200 bytes)
class TESPackage
{
protected:
    TESPackage();

public:
    virtual void unresolved_vfunc_0();

    char cData08[0xc0];
};

// src: PC_PDB_2019 (DialoguePackage, 0xE8 bytes)
class DialoguePackage : public TESPackage
{
public:
    DialoguePackage(BSPointerHandle<Actor> ahAct, BSPointerHandle<Actor> ahTarg, bool abCreated);

    BSPointerHandle<Actor> hTalkingActor;                // 0xC8
    BSPointerHandle<TESObjectREFR> hGenericSecondLoc;    // 0xCC
    BSPointerHandle<Actor> hActor;                       // 0xD0
    BSPointerHandle<Actor> hTargetActor;                 // 0xD4
    bool bActorHeadTrack;                                // 0xD8
    bool bCreatedPack;                                   // 0xD9
    float fEventWaitTimer;                               // 0xDC
    float fListenTimer;                                  // 0xE0
    bool bSceneGenerated;                                // 0xE4
};

// The object a handle refers to, held by a smart pointer.
template <class T>
static inline NiPointer<T> GetHandleReference(BSPointerHandle<T>& arHandle)
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spObject);
    return spObject;
}

// A package for a conversation between an actor and its target: pauses the actor's current dialogue and lets the
// player check whether this is the closest conversation.
// src: PC_PDB_2019 0x140f52930
DialoguePackage::DialoguePackage(BSPointerHandle<Actor> ahAct, BSPointerHandle<Actor> ahTarg, bool abCreated)
{
    hActor = ahAct;
    hTargetActor = ahTarg;
    NiPointer<TESObjectREFR> spact;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle<TESObjectREFR>(ahAct), spact);
    if (spact)
        spact->PauseCurrentDialogue(false);
    bCreatedPack = abCreated;
    bActorHeadTrack = true;
    hGenericSecondLoc = BSPointerHandle<TESObjectREFR>();
    fEventWaitTimer = 0.0f;
    fListenTimer = 0.0f;
    bSceneGenerated = false;
    pPlayer_2->CheckForClosestConversation(GetHandleReference(ahAct), GetHandleReference(ahTarg), this);
}
}   // namespace ns_DialoguePackage_ctor_BSPointerHandle

// @f4 0x140f52d80  game/ai/custompackages/DialoguePackage.cpp:132
namespace ns_DialoguePackage_Update {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    struct Methods {
        void* formMethods[0x2e0 / 8];
        BGSScene* (*GetCurrentScene)(Actor*);
    };
    BGSScene* GetCurrentScene() { return (*reinterpret_cast<Methods**>(this))->GetCurrentScene(this); }
    char actorData[0x43c - 0x30];
    unsigned uiFlags;
    bool IsDialogueReady() const { return ((uiFlags >> 4) & 1) != 0; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}


extern float appTimer_fDelta;

typedef BSPointerHandle<Actor> ActorHandle;

class DialoguePackage {
public:
    bool Update();

    char pad_0000[0xd0];
    ActorHandle hActor;
    ActorHandle hTargetActor;
    bool bActorHeadTrack;
    bool bCreatedPack;
    float fEventWaitTimer;
    float fListenTimer;
};

static __forceinline bool ScenesDiffer(Actor* apActor, Actor* apTarget)
{
    BGSScene* pTargetScene = apTarget->GetCurrentScene();
    return apActor->GetCurrentScene() != pTargetScene;
}

// src: PC_PDB_2019 0x140f52d80
bool DialoguePackage::Update()
{
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptarget);
    if (!spactor || !sptarget || !spactor->IsDialogueReady() || !sptarget->IsDialogueReady()) {
        bResult = true;
    } else if (fEventWaitTimer < 0.0f && (!spactor->GetCurrentScene() || ScenesDiffer(spactor, sptarget))) {
        bResult = true;
    } else if (spactor->GetCurrentScene() && sptarget->GetCurrentScene()) {
        bResult = true;
    } else {
        fEventWaitTimer -= appTimer_fDelta;
    }
    return bResult;
}
}   // namespace ns_DialoguePackage_Update

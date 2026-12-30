// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <float.h>
#include "Setting.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/SyncQueueObj.h"
#include "NiAVObject.h"
#include "NiPoint3A.h"
#include "shared/BGSEquipIndex.h"
#include "BSHandleRefObject.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSPathingLocation.h"
#include "shared/ProcessLists.h"
#include "BSTEventSink.h"
#include "IMovementInterface.h"
#include "shared/CFilter.h"
#include "ENUM_FORM_ID.h"
#include "shared/TESObjectWEAP.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorState.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TBO_InstanceData.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESObjectCELL.h"
#include "AIProcess.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSKeyword.h"
#include "types/BGSAction.h"
#include "types/ActorMover.h"
#include "types/ExtraDataList.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/BGSLocation.h"

// @f4 0x140f6b1d0  game/ai/animation/AnimationEventHandlers.cpp:1457
namespace ns_WeaponSwingHandler_executeHandler {


// src: PC_PDB_2019 (TESObjectWEAP: its own instance data at 0x198)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData: the attack sound at 0x10)
    class InstanceData : public TBO_InstanceData
    {
    public:
        BGSSoundDescriptorForm* pAttackSound;   // 0x10
    };

    char cData000[0x198];
    InstanceData kWeaponData;   // 0x198
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            delete pOld;
    }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: an object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                                        // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_SWING = 2
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* apDescriptor, unsigned int auiFlags, const NiPoint3* apPosition, NiAVObject* apFollowObject);
}

__declspec(noalias) BGSEquipIndex GetMeleeEquipIndexFromPayload();

// src: PC_PDB_2019 (Actor: the virtual slots this function uses, its position at 0xd0)
class Actor
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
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
    virtual NiAVObject* Get3D() const;   // slot 140 (name assumed)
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
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);   // slot 259 (name assumed)

    void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    char cData008[0xd0 - 0x08];
    NiPoint3 kLocation;   // 0xd0
};

// src: PC_PDB_2019 (WeaponSwingHandler, an IHandlerFunctor<Actor, BSFixedString>)
class WeaponSwingHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// The weapon's attack sound, from the instance data or else from the weapon itself.
inline BGSSoundDescriptorForm* GetAttackSound(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const TBO_InstanceData* pData = arWeapon.spInstanceData;
    return pData ? static_cast<const TESObjectWEAP::InstanceData*>(pData)->pAttackSound : arWeapon.pObject->kWeaponData.pAttackSound;
}

// Puts the actor's weapon into its swing and plays the weapon's attack sound at the actor.
// src: PC_PDB_2019 0x140f6b1d0
bool WeaponSwingHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    const BGSEquipIndex equipIndex = GetMeleeEquipIndexFromPayload();
    arActor.SetAttackState(equipIndex, ATTACK_STATE_SWING);
    const BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(equipIndex);
    if (kWeapon.pObject && GetAttackSound(kWeapon))
        BGSAudio::PlayOneShot(GetAttackSound(kWeapon), 0, &arActor.kLocation, arActor.Get3D());
    arActor.WeaponSwingCallBack(equipIndex);
    return true;
}
}   // namespace ns_WeaponSwingHandler_executeHandler

// @f4 0x140f6b7b0  game/ai/animation/AnimationEventHandlers.cpp:1496
namespace ns_WeaponBeginSheatheHandler_executeHandler {
class Actor;

// Captures of the per-item visitor: the event's slot type and the actor being sheathed.
struct SheatheActorCapture {
    Actor** actor;
};

struct SheatheItemVisitor {
    uint8_t* type;
    SheatheActorCapture* capture;
};

struct EquippedItemArray {
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1dd05823(SheatheItemVisitor& visitor);
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock();
    EquippedItemArray* GetEquippedItemArray();
};

class Actor {
public:
    AIProcess* GetCurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const uint8_t*>(this) + 0x300);
    }
};

template <class Object, class Key> class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Object& object, const Key& key) = 0;

    uint32_t refCount; // +0x08
};

class WeaponBeginSheatheHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// Runs the sheathe visitor over the actor's equipped items while holding the item lock.
bool WeaponBeginSheatheHandler::executeHandler(Actor& arActor, const BSFixedString&) // src: PC_PDB_2019 0x140f6b7b0
{
    AIProcess* process = arActor.GetCurrentProcess();
    Actor* actor = &arActor;
    SheatheActorCapture capture = {&actor};
    uint8_t type = 0x2b;
    BSAutoLock<BSSpinLock> locker(process->GetEquippedItemArrayLock());
    EquippedItemArray* items = process->GetEquippedItemArray();
    if (items) {
        SheatheItemVisitor visitor = {&type, &capture};
        items->BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1dd05823(visitor);
    }
    return true;
}
}   // namespace ns_WeaponBeginSheatheHandler_executeHandler

// @f4 0x140f6be60  game/ai/animation/AnimationEventHandlers.cpp:1725
namespace ns_PlayerTerminalEnterHandler_executeHandler {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The base object (OBJ_REFR data, +0xe0).
    TESForm* QBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentFurniture() const; // AIProcess::GetOccupiedFurniture (bound under a stand-in name)
};

class BGSTerminal : public TESForm
{
public:
    void Show(TESObjectREFR* apTerminalRef);
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    // Bits 18-19 of the ActorState flags word at +0x134 (the modding community calls them the interacting state).
    unsigned int QStateBits18() const { return (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x134) >> 18) & 3; }
};

extern Actor* TESObjectREFR_pPlayerRefr;

class PlayerTerminalEnterHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6be60
bool PlayerTerminalEnterHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QStateBits18() == 1)
    {
        BSPointerHandle<TESObjectREFR> curFur = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->GetCurrentFurniture())
                                                                              : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        NiPointer<TESObjectREFR> spfurptr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(curFur, spfurptr);
        const BSPointerHandle<TESObjectREFR> furHandle = arActor.QCurrentProcess() ? BSPointerHandle<TESObjectREFR>(arActor.QCurrentProcess()->GetCurrentFurniture())
                                                                                   : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull);
        NiPointer<TESObjectREFR> spfurniture = GetReference(furHandle);
        if (&arActor == TESObjectREFR_pPlayerRefr && spfurniture && spfurniture->QBaseObject() && spfurniture->QBaseObject()->cFormType == 0x37)
            static_cast<BGSTerminal*>(spfurniture->QBaseObject())->Show(spfurniture);
    }
    return false;
}
}   // namespace ns_PlayerTerminalEnterHandler_executeHandler

// @f4 0x140f6c690  game/ai/animation/AnimationEventHandlers.cpp:2134
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FlightCrashLandStartHandler_executeHandler {
#define NIPOINT3_SPECIAL_MEMBERS

enum TEMP_EFFECT_TYPE {};
class NiLight;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
struct bhkNiCollisionObject;
struct bhkRigidBody;
class BSTempEffect : public NiObject
{
public:
    virtual ~BSTempEffect();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float afTimeDelta);
    virtual NiAVObject * Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadGameBuffer * __formal);
    virtual bool GetStackableMatch(BSTempEffect * __formal) const;
    virtual void unresolved_vfunc_52();
    virtual bool GetStackable() const;
    virtual void Pop();
    virtual void Push();
    virtual void unresolved_vfunc_56();
protected:
    virtual void HandleDeferredDeleteImpl();
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* p) {
        T* old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer<T> previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    T* m_pObject;
};
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    unsigned iBits;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    RefHandle GetHandle();
    void SetLocationOnReference(const NiPoint3&);
    void SetAngleOnReference(const NiPoint3&);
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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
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
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class CFilter {
public:
    unsigned uiFilter;
    unsigned GetGroup() const { return uiFilter >> 16; }
};
class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float GetZAngle(const NiPoint3&, float) const;
    float GetZAngle() const { return GetZAngle(Location.Location, FLT_MAX); }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned GetType() const;
    volatile long refCount;
    unsigned char startData[0x48 - 12];
    BSPathingGoal Goal;
};
class PathingRequestFlyLand : public BSPathingRequest {
public:
    unsigned char flightData[0x160 - sizeof(BSPathingRequest)];
    RefHandle hLandingRef;
    NiPoint3 GroundLocation;
};
template<class T> struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && !_InterlockedDecrement(&object->refCount)) delete object;
    }
};
class BSTerrainEffect : public BSTempEffect {
public:
    BSTerrainEffect();
    virtual bool SetupTerrainEffect(const char*, RefHandle, unsigned);
    void SetFollowNode(NiAVObject*);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    unsigned char terrainData[0x88 - sizeof(BSTempEffect)];
    NiPointer<NiNode> spModel;
    unsigned char modelData[0x28];
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern const char* sDragonCrashEffectModel_uValue_str;
extern bool Actor_GetCurrentPathingRequest(const Actor*, BSTSmartPointer<BSPathingRequest>&);
extern unsigned PathingRequestFlyLand_GetClassType();
extern bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR*);
extern void TESForm_SetInGameFormFlags(TESForm*, unsigned short, bool);
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern void ProcessLists_AddTempEffect(ProcessLists*, BSTempEffect*);
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool);
};
template<class T, class Argument> class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
protected:
    virtual bool executeHandler(T&, const Argument&) = 0;
    unsigned int refCount;
};
class FlightCrashLandStartHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor&, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6c690
bool FlightCrashLandStartHandler::executeHandler(Actor& arActor, const BSFixedString&) {
    BSTSmartPointer<BSPathingRequest> sprequest;
    Actor_GetCurrentPathingRequest(&arActor, sprequest);
    if (sprequest.ptr && sprequest.ptr->GetType() == PathingRequestFlyLand_GetClassType()) {
        PathingRequestFlyLand* request = static_cast<PathingRequestFlyLand*>(sprequest.ptr);
        arActor.SetLocationOnReference(request->GroundLocation);
        arActor.SetAngleOnReference(NiPoint3(0, 0, request->Goal.GetZAngle()));
        const RefHandle landing = request->hLandingRef;
        NiPointer<TESObjectREFR> splandingRef;
        RefrHandles::GetSmartPointer(landing, splandingRef);
        if (splandingRef.m_pObject && TESObjectREFR_IsDragonCrashMarker(splandingRef.m_pObject))
            TESForm_SetInGameFormFlags(splandingRef.m_pObject, 0x10, true);
    }
    BSTerrainEffect* effect = new BSTerrainEffect;
    unsigned group = arActor.GetCollisionFilter().GetGroup();
    const char* fileName = sDragonCrashEffectModel_uValue_str;
    if (effect->SetupTerrainEffect(fileName, arActor.GetHandle(), group)) {
        NiPointer<NiAVObject> node;
        NiAVObject* model = effect->spModel.m_pObject;
        if (model) {
            BSFixedString name;
            node = BSUtilities::GetObjectByName(model, *BSFixedString_ctor_char(&name, "dragonMoveBone"), true, true);
            BSFixedString_dtor(&name);
            if (node.m_pObject) effect->SetFollowNode(node.m_pObject);
        }
        ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, effect);
    } else {
        delete effect;
    }
    return true;
}
}   // namespace ns_FlightCrashLandStartHandler_executeHandler
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140f6d030  game/ai/animation/AnimationEventHandlers.cpp:2362
namespace ns_ActionActivateDoneHandler_executeHandler {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;


// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetDoorActivated() const;
    void SetDoorActivated(BSPointerHandle<TESObjectREFR> ahDoor, bool abActivated);
    void SetPickNewIdle(bool abPick);
};

class Actor : public TESObjectREFR
{
public:
    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};


// Handles the animation event that ends an activation: the actor opens the door it was walking through.
class ActionActivateDoneHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d030
bool ActionActivateDoneHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QCurrentProcess())
    {
        NiPointer<TESObjectREFR> spdoor = GetReference(arActor.QCurrentProcess()->GetDoorActivated());
        arActor.QCurrentProcess()->SetDoorActivated(BSUntypedPointerHandle_21_5_hNull, false);
        if (spdoor)
            spdoor->ActivateRef(&arActor, 0, 1, false, false, false);
        arActor.QCurrentProcess()->SetPickNewIdle(true);
    }
    return true;
}
}   // namespace ns_ActionActivateDoneHandler_executeHandler

// @f4 0x140f6d3c0  game/ai/animation/AnimationEventHandlers.cpp:2544
namespace ns_AddRagdollHandler_executeHandler {
class BSStringPool
{
public:
    struct Entry;
};

class bhkWorld;
class AIProcessData;

// The collision filter word: layer in the low half, system group in the high half.
class CFilter
{
public:
    CFilter();
    unsigned int QSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class BSAnimationGraphManager;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pUnk08(0), bUnk10(false) {}
    bhkWorld* pWorld;
    void* pUnk08;
    bool bUnk10;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    char cUnk50[0x68];
    TESObjectCELL* pParentCell;     // +0xB8
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    bool QFlag08() const { return (uiFlags >> 8) & 1; }

    char cUnkC0[0x240];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d3c0
bool AddRagdollHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
    bhkCharacterController* pController = arActor.GetCharController();
    const unsigned int uiGroup = pController ? pController->GetCollisionFilterInfo().QSystemGroup() : 0;
    NiAVObject* p3D = arActor.Get3D();
    if (pWorld && p3D)
    {
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(false);
        if (!getRagdollWorldFunc.pWorld)
        {
            RagdollSystemUtils::ResetRagdollFunctor resetRagdollFunc;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(resetRagdollFunc);
            }
            TaskQueueInterface_pInstance->QueueAddRagdollToWorld(&arActor);
            TaskQueueInterface_pInstance->QueueHavokAdd(p3D, pWorld, uiGroup, static_cast<BIPED_PART>(32));
            RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
            }
            if (!hasRagdollFunct.bHasRagdoll && !arActor.QFlag08())
                TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        }
    }
    return true;
}
}   // namespace ns_AddRagdollHandler_executeHandler

// @f4 0x140f6d5e0  game/ai/animation/AnimationEventHandlers.cpp:2487
namespace ns_MotionDrivenHandler_executeHandler {
// src: PC_PDB_2019 0x140f6d5e0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};



// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void SetAnimationDriven();
    virtual void ReleaseInterface();      // 0x10
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool IsMotionDriven();        // 0x20
    virtual void GetAnimationDriven();
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeState) : pActor(apActor), eNewState(aeState), uiUnknown0C(0) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int uiUnknown0C;   // 0x0c
};

class CombatEventSource {
    friend class MotionDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

bool MotionDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsMotionDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->ReleaseInterface();
    }
    return true;
}
}   // namespace ns_MotionDrivenHandler_executeHandler

// @f4 0x140f6d6f0  game/ai/animation/AnimationEventHandlers.cpp:2506
namespace ns_AnimationDrivenHandler_executeHandler {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};



// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AnimationDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d6f0
bool AnimationDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAnimationDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 0u, 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->EndQuery();
    }
    return true;
}
}   // namespace ns_AnimationDrivenHandler_executeHandler

// @f4 0x140f6d800  game/ai/animation/AnimationEventHandlers.cpp:2525
namespace ns_AllowRotationHandler_executeHandler {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};



// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void CancelQuery();           // 0x18
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char IMovementMotionDrivenControl_TypeString;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&IMovementMotionDrivenControl_TypeString));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AllowRotationHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d800
bool AllowRotationHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAllowRotation()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAnimationDriven() ? 1u : 0u, 2u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->CancelQuery();
    }
    return true;
}
}   // namespace ns_AllowRotationHandler_executeHandler

// @f4 0x140f6d970  game/ai/animation/AnimationEventHandlers.cpp:2603
namespace ns_RagdollStartHandler_executeHandler {
class BSStringPool
{
public:
    struct Entry;
};

class AIProcessData;


class hknpBSWorld;

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    // bhkNPCollisionObject::AccessWorld
    hknpBSWorld* GetWorld();
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class hknpBSWorld
{
public:
    // the three world access markers (mark for write, unmark for write, unmark for read)
    void markForWrite();
    void unmarkForWrite();
    void unmarkForRead();
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC
    };
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abActivate, bool abRecurse, bool abForce);
    char cUnk00[0x60];
    hknpBSWorld* pWorld;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // set while this thread steps the physics world

// Marks a physics world for writing while it is in scope (nothing to do on the physics thread itself).
class WorldWriteLock
{
public:
    WorldWriteLock(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->markForWrite();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    WorldWriteLock(bhkWorld* apWorld) : iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                pWorld->markForWrite();
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldWriteLock()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }
    hknpBSWorld* pWorld;
    int iMode;
};

class BSAnimationGraphManager;

class bhkWorld;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pRagdollWorld(0), bHasRagdoll(false) {}
    bhkWorld* pWorld;
    bhkWorld* pRagdollWorld;
    bool bHasRagdoll;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};

struct SetPhysicsWorldFunctor
{
    SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bUnk08(false) {}
    bhkWorld* pWorld;
    bool bUnk08;
};

struct EaseInRagdollConstraints
{
    EaseInRagdollConstraints(float afTime) : fTime(afTime), bUnk04(false) {}
    float fTime;
    bool bUnk04;
};

struct SetRagdollGraphSyncFunctor
{
    SetRagdollGraphSyncFunctor(bool abSync, bool abUnk01) : bSync(abSync), bUnk01(abUnk01) {}
    bool bSync;
    bool bUnk01;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};



struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstance) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    char cUnk58[0x60];
    TESObjectCELL* pParentCell;     // +0xB8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    Handle kHandle;
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    BSPointerHandle<Actor> GetActorHandle();
    bool QFlag08() const { return (uiFlags >> 8) & 1; }
    // the sit/sleep state bits of ActorState (2 = sitting)
    unsigned int QSitSleepState() const { return (uiActorStateBits >> 18) & 3; }

    char cUnkC0[0x74];
    unsigned int uiActorStateBits;  // +0x134
    char cUnk138[0x1C8];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueActorSetWorldCharController(Actor* __restrict apActor, bhkWorld* apWorld);
    void QueueStopInteractingQuick(BSPointerHandle<Actor> ahActor, bool abUnk1, bool abUnk2);
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace InteractionUtils
{
const BGSKeyword* GetStayInFurnitureOnDeathKeyword();
}

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d970
bool RagdollStartHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (arActor.GetAnimationGraphManager(spManager))
            spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
    }
    if (hasRagdollFunct.bHasRagdoll)
    {
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(true);
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
        if (getRagdollWorldFunc.bHasRagdoll && !getRagdollWorldFunc.pRagdollWorld)
        {
            RagdollSystemUtils::SetPhysicsWorldFunctor setRagdollWorldFunc(pWorld);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(setRagdollWorldFunc);
        }
        {
            WorldWriteLock kLock(pWorld);
            RagdollSystemUtils::EaseInRagdollConstraints easeInRagdollFunc(3.0f);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(easeInRagdollFunc);
        }
        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncRagdollFunc(false, true);
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(syncRagdollFunc);
        }
        arActor.uiFlags &= ~0x20000000;
        if (arActor.QSitSleepState() == 2 && arActor.HasKeyword(InteractionUtils::GetStayInFurnitureOnDeathKeyword(), 0))
        {
            TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
            pTaskQueue->QueueStopInteractingQuick(arActor.GetActorHandle(), true, false);
        }
        TaskQueueInterface_pInstance->QueueActorSetWorldCharController(&arActor, 0);
    }
    else
    {
        NiAVObject* p3D = arActor.Get3D();
        arActor.uiFlags &= ~0x100;
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(p3D);
        WorldWriteLock kLock(pCollision ? pCollision->GetWorld() : 0);
        bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, true, true);
    }
    return true;
}
}   // namespace ns_RagdollStartHandler_executeHandler

// @f4 0x140f6dd50  game/ai/animation/AnimationEventHandlers.cpp:2857
namespace ns_MountDismountEndHandler_executeHandler {



class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool GetMount(class NiPointerActor& arMount) const;   // Actor::GetMount
	void SetMountDismount(bool abFlag);                                    // Actor::SetMountDismount
};

class NiPointerActor
{
public:
	NiPointerActor() : m_pObject(0) {}
	~NiPointerActor()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const { return m_pObject; }

	Actor* m_pObject;
};

template <class T, class K>
class IHandlerFunctor
{
public:
	virtual ~IHandlerFunctor();
	virtual bool executeHandler(T& arObject, const K& arKey) = 0;
};

// src: RTTI (class name)
class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
	virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6dd50
bool MountDismountEndHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
	NiPointerActor spmount;
	if (arActor.GetMount(spmount)) {
		arActor.SetMountDismount(false);
		spmount->SetMountDismount(false);
	}
	return true;
}
}   // namespace ns_MountDismountEndHandler_executeHandler

// @f4 0x140f6eaf0  game/ai/animation/AnimationEventHandlers.cpp:3445
namespace ns_ReevaluateGraphStateHandler_executeHandler {
class BSStringPool;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState
BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        AP_QUEUED = 0,
        AP_SCRIPT = 1,
        AP_IMMEDIATE = 2
    };

    struct Data
    {
        Data() : fValue(0.0f) {}

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                Data aData);

    char pad08[0x20];
};

struct BGSActionDataStrings
{
    BSFixedString strAnimEvent;        // 28
    BSFixedString strTargetAnimEvent;  // 30
};

class TESIdleForm;
class BGSActionData : public ActionInput, public BGSActionDataStrings
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : ActionInput(aePriority, apSource, apAction, apTarget, aData), uiFlags(0), pSequence(NULL), pSequenceData(NULL)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiFlags;        // 38
    TESIdleForm* pSequence;         // 40
    TESIdleForm* pSequenceData;     // 48
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget,
                  Data aData)
        : BGSActionData(aePriority, apSource, apAction, apTarget, aData), uiResult(0), uiAnimFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    uint32_t uiResult;       // 50
    uint32_t pad54;          // 54
    uint32_t uiAnimFlags;    // 58
};

template <class Handler, class Parameter>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();

protected:
    virtual bool executeHandler(Handler& arHandler, const Parameter& arParameter) = 0;

    uint32_t uiRefCount;
};

class ReevaluateGraphStateHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6eaf0
bool ReevaluateGraphStateHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    TESActionData actionData(ActionInput::AP_IMMEDIATE, &arActor, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), NULL, ActionInput::Data());
    return actionData.DoIt();
}
}   // namespace ns_ReevaluateGraphStateHandler_executeHandler

// @f4 0x140f6ef40  game/ai/animation/AnimationEventHandlers.cpp:3493
namespace ns_AttachReferenceHandler_executeHandler {
class Actor;
class TESObjectREFR;
class TESForm;
struct FormVirtuals { void* entries[51]; TESObjectREFR* (*asReference)(TESForm*); void* referenceEntries[88]; NiAVObject* (*get3D)(TESObjectREFR*); };
class TESForm { public: FormVirtuals* methods; };
class TESBoundObject : public TESForm {};
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long references; };
class BGSObjectInstance { TESForm* form; TBO_InstanceData* data; public: BGSObjectInstance(TESForm*,TBO_InstanceData*); ~BGSObjectInstance() { TBO_InstanceData* held=data; if(held && !_InterlockedDecrement(&held->references)) delete held; } };
class AIProcess { public: TESForm* GetCurrentRetrieveTarget() const; void SetCurrentRetrieveTarget(TESForm*,Actor*); };
class ExtraDataList { public: TBO_InstanceData* GetInstanceData() const; };
class TESObjectREFR : public TESForm { public:
    TESBoundObject* Base() const { return *reinterpret_cast<TESBoundObject*const*>(reinterpret_cast<const char*>(this)+0xe0); }
    ExtraDataList* Extras() const { return *reinterpret_cast<ExtraDataList*const*>(reinterpret_cast<const char*>(this)+0x100); }
    bool HasInventoryItem(const BGSObjectInstance&) const;
    bool ActivateRef(TESObjectREFR*,TESBoundObject*,int,bool,bool,bool);
};
class Actor : public TESObjectREFR { public: void QueueAttachDogObject(ENUM_FORM_ID,NiAVObject*,TESBoundObject*); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(BGSKeyword*,TBO_InstanceData*) const=0; };
class BGSKeywordForm { public: static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } };
namespace AttachReference { struct Event { Actor* actor; }; void SendEvent(Event&); }
extern BGSKeyword* DogmeatCanNotCarryKeyword_pForm;
extern TESObjectREFR* pPlayer_2;
extern int GetExtraDataStackCount(const void*);
class AttachReferenceHandler { protected: virtual bool executeHandler(Actor&,const BSFixedString&); };
// src: PC_PDB_2019 0x140f6ef40
bool AttachReferenceHandler::executeHandler(Actor& arActor,const BSFixedString&) {
    AIProcess* process=*reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(&arActor)+0x300);
    if (process && process->GetCurrentRetrieveTarget()) {
        TESForm* target=process->GetCurrentRetrieveTarget();
        TESObjectREFR* ref=target->methods->asReference(target);
        if (ref) {
            BGSKeyword* keyword=DogmeatCanNotCarryKeyword_pForm;
            BGSKeywordForm* keywords=BGSKeywordForm::GetFormAsKeywordForm(ref->Base());
            BGSObjectInstance refInstance(ref,ref->Extras()->GetInstanceData());
            if (pPlayer_2->HasInventoryItem(refInstance)) { process->SetCurrentRetrieveTarget(0,&arActor); return true; }
            if (keyword && keywords) {
                TBO_InstanceData* data=ref->Extras()->GetInstanceData();
                if (keywords->Keywords()->HasKeyword(keyword,data)) return true;
            }
            {
                NiAVObject* model=ref->methods->get3D(ref);
                int count=static_cast<short>(GetExtraDataStackCount(ref->Extras()));
                if (model) {
                    TESBoundObject* base=ref->Base();
                    arActor.QueueAttachDogObject(static_cast<ENUM_FORM_ID>(reinterpret_cast<const unsigned char*>(base)[0x1a]),model,base);
                }
                ref->ActivateRef(&arActor,0,count,false,false,false);
            }
            return true;
        }
    }
    AttachReference::Event event={&arActor};
    AttachReference::SendEvent(event);
    return true;
}
}   // namespace ns_AttachReferenceHandler_executeHandler

// @f4 0x140f6f150  game/ai/animation/AnimationEventHandlers.cpp:3608
namespace ns_UseStimpakHandler_executeHandler {
// src: PC_PDB_2019 0x140f6f150
// Game/AI/Animation/AnimationEventHandlers.cpp

class TBO_InstanceData;
class BSFixedString;
class BGSEquipSlot;

enum COMMAND_TYPE : int {
    COMMAND_TYPE_NONE = 0,
    COMMAND_TYPE_HEAL = 9,
};

class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};

class PlayerCharacter {
public:
    Actor* GetActorDoingPlayerCommand();
    bool FinishCommandHealTarget();

    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// A pooled string entry: vtable at +0, intrusive refcount at +8.
struct TBO_InstanceData {
    virtual void Release(int iFree) = 0;
    long uiRefCount;   // 0x08
};

class BSFixedString {
public:
    TBO_InstanceData* pData;

    ~BSFixedString()
    {
        TBO_InstanceData* const pEntry = pData;
        if (pEntry) {
            if (_InterlockedDecrement(&pEntry->uiRefCount) == 0)
                pEntry->Release(1);
        }
    }
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pForm;          // 0x00
    BSFixedString sName;     // 0x08
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& aInstance,
        unsigned int auiSlot3, unsigned int auiSlot4, const BGSEquipSlot* apSlot,
        bool abArg6, bool abArg7, bool abArg8, bool abArg9, bool abArg10);
};

class PipboyManager {
public:
    uint8_t unk00[0x1b0];
    TESForm* pCurrentItem;   // 0x1b0
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern TESForm* StimpakObject_pForm;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

bool IsTrackedFormActiveForOwner(void* pOwner);

class UseStimpakHandler {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arEventName);
};

bool UseStimpakHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (&arActor == TESObjectREFR_pPlayerRefr) {
        AIProcess* const pProcess = pPlayer_2->pCurrentProcess;
        if (pProcess->QCommandType() == COMMAND_TYPE_HEAL) {
            if (pPlayer_2->GetActorDoingPlayerCommand())
                return pPlayer_2->FinishCommandHealTarget();
        }
    }

    if (IsTrackedFormActiveForOwner(&arActor)) {
        if (&arActor != TESObjectREFR_pPlayerRefr || BSTSingletonSDMBase_pinstanceS_PipboyManager->pCurrentItem != StimpakObject_pForm) {
            BGSObjectInstance kInstance(StimpakObject_pForm, nullptr);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(&arActor, kInstance, 0, 1, nullptr,
                false, true, true, false, false);
        }
    }

    if (&arActor == TESObjectREFR_pPlayerRefr)
        BSTSingletonSDMBase_pinstanceS_PipboyManager->pCurrentItem = nullptr;

    return true;
}
}   // namespace ns_UseStimpakHandler_executeHandler

// @f4 0x140f6f770  game/ai/animation/AnimationEventHandlers.cpp:3807
namespace ns_WeaponAttachHandler_executeHandler {
// src: PC_PDB_2019 0x140f6f770



class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long m_uiRefCount;
};

struct InstanceDataPtr
{
    TBO_InstanceData* pData;

    ~InstanceDataPtr()
    {
        TBO_InstanceData* p = pData;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    InstanceDataPtr spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData)
    {
    }
};

struct BGSEquipIndex
{
    uint32_t uiIndex;

    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
};

class Actor
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arInstance) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class TaskQueueInterface
{
public:
    void QueueAttachWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

class WeaponAttachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

bool WeaponAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex kEquipIndex;
    kEquipIndex = arPayload.QLength() == 0
        ? arActor.GetWeaponEquipIndex(0)
        : BGSEquipIndex(static_cast<uint32_t>(atoi(arPayload.QString())));

    BGSObjectInstanceT<TESObjectWEAP> kWeapon(arActor.GetCurrentWeapon(kEquipIndex));
    if (kWeapon.pObject)
    {
        TaskQueueInterface_pInstance->QueueAttachWeapon(&arActor, kWeapon, kEquipIndex);
    }
    return true;
}
}   // namespace ns_WeaponAttachHandler_executeHandler

// @f4 0x140f70350  game/ai/animation/AnimationEventHandlers.cpp:1774
namespace ns_FurnitureExitHelper {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (Actor) and the TESObjectREFR base list seen in the vtable symbols. Names marked "guess" are reasoned.

class TBO_InstanceData;
class TESForm;
struct BSTSmartPointerIntrusiveRefCount;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;   // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR;

class RefrInteraction : public SyncQueueObj
{
public:
    static void EndInteractionFinalize(TESObjectREFR& arRef);

    uint32_t uiUnknown10;                       // +10 meaning unknown
    BSPointerHandle<TESObjectREFR> hTargetRef;  // +14 guess: the reference being interacted with
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};





class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& aspInteraction) const;

    TESObjectCELL* pParentCell;                                                    // +B8
    OBJ_REFR data;                                                                 // +C0
    LOADED_REF_DATA* pLoadedData;                                                  // +F0
    BGSInventoryList* pInventoryList;                                              // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                                                     // +108
    unsigned char eModelState;                                                     // +10A
    bool bPredestroyed;                                                            // +10B
};



class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uiFlags;   // name is a guess
};

class AIProcess;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture() const;   // AIProcess::GetOccupiedFurniture
};

namespace PowerArmor
{
    void FinalizePowerArmorExit(Actor& arActor);
}

BGSKeyword* PowerArmor_GetFurnitureKeyword();   // PowerArmor::GetPipboyLightOverrideKeyword

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

namespace
{
// src: PC_PDB_2019 0x140f70350
void FurnitureExitHelper(Actor& arActor)
{
    BSPointerHandle<TESObjectREFR> hInteractionRef(BSUntypedPointerHandle_21_5_hNull);
    BSTSmartPointer<RefrInteraction> spint;
    if (arActor.GetInteraction(spint))
        hInteractionRef = spint->hTargetRef;

    if (arActor.pCurrentProcess && arActor.pCurrentProcess->GetOccupiedFurniture() == hInteractionRef)
        RefrInteraction::EndInteractionFinalize(arActor);

    BSPointerHandle<TESObjectREFR> hFurniture =
        arActor.pCurrentProcess ? arActor.pCurrentProcess->GetOccupiedFurniture() : BSUntypedPointerHandle_21_5_hNull;
    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hFurniture, spoccupiedFurniture);
    if (spoccupiedFurniture && spoccupiedFurniture->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
        PowerArmor::FinalizePowerArmorExit(arActor);
}
}
}   // namespace ns_FurnitureExitHelper

// @f4 0x140f707e0  game/ai/animation/AnimationEventHandlers.cpp:2477
namespace ns_GetControlFromActor {
class IMovementMotionDrivenControl;
struct BSTSmartPointerIntrusiveRefCount;
extern char IMovementMotionDrivenControl_TypeString;

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    volatile long uiRefCount;       // 0x08
    virtual void* RegisterInterface();
    virtual void* Slot2();
    virtual IMovementMotionDrivenControl* QueryInterface(const void* aId);
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    T* pPtr;
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

namespace
{
// src: PC_PDB_2019 0x140f707e0
IMovementMotionDrivenControl* GetControlFromActor(const Actor& arActor)
{
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(arActor.QMovementControllerNPC());
    if (spController.pPtr)
        return spController.pPtr->QueryInterface(&IMovementMotionDrivenControl_TypeString);
    return 0;
}
}
}   // namespace ns_GetControlFromActor

// @f4 0x140f70850  game/ai/animation/AnimationEventHandlers.cpp:2679
namespace ns_GetUpStartImpl {
// src: PC_PDB_2019 0x140f70850


extern const BSFixedString FixedStrings_strGetUpType;   // "iGetUpType"
extern const BSFixedString FixedStrings_strSyncJumpState;   // graph bool cleared when the controller has a support body
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;      // zero angular velocity
extern float bhkCharacterController_fCalculatePitchTimeOut;

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};


struct hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HKNP_CHARACTER_ON_GROUND = 0,
        HKNP_CHARACTER_JUMPING,
        HKNP_CHARACTER_IN_AIR,
        HKNP_CHARACTER_CLIMBING,
        HKNP_CHARACTER_FLYING,
        HKNP_CHARACTER_SWIMMING,
        HKNP_CHARACTER_USER_STATE_0
    };
};

class bhkCharacterController
{
public:
    void ApplyRotation(const hkQuaternionf& arRotation, bool abImmediate);
    void SetPosition(const NiPoint3A& arPosition);
    bool bhkNPCollisionObject_SetAngularVelocity(const hkVector4f& arVelocity);   // SetAngularVelocity
    bhkNPCollisionObject* GetSupportBody() const;
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeState);

    hkUint8 pad000[0x304];
    hknpCharacterState::hknpCharacterStateType eWantState;   // 304
    hkUint8 pad308[0x314 - 0x308];
    float fFallStartHeight;                                  // 314
    hkUint8 pad318[0x334 - 0x318];
    hkUint32 uiFlags334;                                     // 334
    hkUint32 uiFlags338;                                     // 338
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& arValue) const;   // +0xa0

    bool SetGraphVariable(const BSFixedString& arVariable, bool abValue);   // SetGraphVariable

    void* pad08;
};

class TESRace
{
public:
    bool GetSwims() const { return (uiFlags >> 2) & 1; }

    hkUint8 pad000[0x1d8];
    hkUint32 uiFlags;   // 1D8
};

class ActorState
{
public:
    virtual ~ActorState();

    hkUint32 moveMode : 14;
    hkUint32 flyState : 3;
    hkUint32 lifeState : 4;
    hkUint32 knockState : 4;
    hkUint32 meleeAttackState : 3;
    hkUint32 talkingToPlayer : 1;
    hkUint32 forceRun : 1;
    hkUint32 forceSneak : 1;
    hkUint32 headTracking : 1;
    hkUint32 reanimating : 1;
    hkUint32 rest : 31;
};

class TESObjectREFR
{
public:
    hkUint8 pad000[0x48];
    IAnimationGraphManagerHolder kGraphHolder;   // 48
    hkUint8 pad058[0xb8 - 0x58];
    TESObjectCELL* pParentCell;                  // B8
    NiPoint3A kAngle;                            // C0
    NiPoint3A kLocation;                         // D0
    hkUint8 pad0e0[0x110 - 0xe0];
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;

    hkUint8 pad110[0x128 - 0x110];
    ActorState kState;                           // 128
    hkUint8 pad138[0x418 - 0x138];
    TESRace* pRace;                              // 418
    hkUint8 pad420[0x490 - 0x420];
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace TESObjectREFR_Events
{
    void SendOnPlayerSwimming();
}

class TaskQueueInterface
{
public:
    void QueueActorSetWorldCharController(Actor* __restrict apActor, bhkWorld* apWorld);
};

extern Actor* TESObjectREFR_pPlayerRefr;                 // PlayerCharacter singleton
extern TaskQueueInterface* TaskQueueInterface_pInstance;    // TaskQueueInterface singleton

namespace
{
bool GetUpStartImpl(Actor& arActor)
{
    int igetupType;
    arActor.kGraphHolder.GetGraphVariableImpl(FixedStrings_strGetUpType, igetupType);
    bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
    bhkCharacterController* pController = arActor.GetCharController();
    if (pController)
    {
        pController->uiFlags334 = 0;
        pController->uiFlags338 = 0;

        float fAngle = -arActor.kAngle.z;
        float fHalfAngle = fAngle * 0.5f;
        float fSin = sinf(fHalfAngle);
        float fCos = cosf(fHalfAngle);
        float afQuat[4] = { 0.0f, 0.0f, fSin, fCos };
        hkQuaternionf rot;
        rot.m_vec.m_quad.m128_f32[0] = afQuat[0];
        rot.m_vec.m_quad.m128_f32[1] = afQuat[1];
        rot.m_vec.m_quad.m128_f32[2] = afQuat[2];
        rot.m_vec.m_quad.m128_f32[3] = afQuat[3];
        pController->ApplyRotation(rot, true);
        pController->SetPosition(arActor.kLocation);

        hknpCharacterState::hknpCharacterStateType eState = hknpCharacterState::HKNP_CHARACTER_IN_AIR;
        if (pWorld)
        {
            bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::kWrite);
            pController->bhkNPCollisionObject_SetAngularVelocity(g_vectorfConstants_2_m128_f32_0);
            if (pController->GetSupportBody())
                arActor.kGraphHolder.SetGraphVariable(FixedStrings_strSyncJumpState, false);
        }
        pController->fFallStartHeight = bhkCharacterController_fCalculatePitchTimeOut;
        if (!PowerArmor::QActorInPowerArmor(arActor))
        {
            if (arActor.pRace && arActor.pRace->GetSwims())
            {
                eState = hknpCharacterState::HKNP_CHARACTER_USER_STATE_0;
                pController->SetTrueState(eState);
            }
            else if (igetupType == 2)
            {
                if (&arActor == TESObjectREFR_pPlayerRefr)
                    TESObjectREFR_Events::SendOnPlayerSwimming();
                eState = hknpCharacterState::HKNP_CHARACTER_SWIMMING;
            }
        }
        pController->eWantState = eState;
        TaskQueueInterface_pInstance->QueueActorSetWorldCharController(&arActor, pWorld);
    }

    switch (igetupType)
    {
    case 0:
        arActor.kState.reanimating = 1;
        break;
    case 1:
        arActor.kState.knockState = 6;
        break;
    case 2:
        arActor.kState.knockState = 6;
        break;
    }
    return true;
}
}
}   // namespace ns_GetUpStartImpl

// @f4 0x140f70c00  game/ai/animation/AnimationEventHandlers.cpp:3210
namespace ns_HandleSightedStageChangeEvent {
class TESObjectWEAP;
class TESObjectCELL;

// src: PC_PDB_2019 (BSStringPool::Entry)
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pool entry of the string; two strings are equal when they share it)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData; // 00
};

// src: PC_PDB_2019 (BSAnimationGraphEventUtils)
namespace BSAnimationGraphEventUtils
{
    // src: PC_PDB_2019 0x14161b6b0
    const BSFixedString& QStateEnterPayload();
    // src: PC_PDB_2019 0x14161b710
    const BSFixedString& QStateExitPayload();
}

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

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Virtual05(); virtual void Virtual06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void Virtual32(); virtual void Virtual33(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions start at slot 4a of the primary virtual table; the
// ones before slot 61 are not used here and carry their slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    // src: reasoned name (virtual slot 61, called with false when the player enters the sighted state)
    virtual void SetActorSightedState(bool abState);

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;             // 100
    uint64_t unk108;                        // 108
};


// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
// src: modding-community layout (0x10 bytes; the virtual functions before slot 25 are not used here and carry
// their slot number)
class ActorState
{
public:
    virtual ~ActorState();                  // 00
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState(); virtual void DoGetSitSleepState();
    // src: reasoned name (virtual slot 25: turns the sighted state of the actor on or off)
    virtual void SetSighted(bool abSighted);

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};


// src: PC_PDB_2019 (TBO_InstanceData, the counted instance data of an object)
// src: modding-community layout (a virtual destructor, then the reference count at 08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its counted instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    T* pObject;                         // 00
    TBO_InstanceData* spInstanceData;   // 08
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI (PlayerCharacter: its Actor base is at 0)
class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019 0x140eb3790
    BSPointerHandle<Actor> GetAutoAimActorSimple() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer holds a reference when the actor was found)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: reasoned name (the index of the iron sights event among the story events)
extern unsigned int BGSIronSights_uiIndex;

// src: PC_PDB_2019 (BGSIronSights, the story event of an actor sighted through iron sights; 0x10 bytes)
class BGSIronSights
{
public:
    // src: PC_PDB_2019 0x1407e7f20
    BGSIronSights(TESObjectREFR* apActor, TESObjectWEAP* apWeapon);

    // src: reasoned name (the index of the iron sights event among the story events)
    static unsigned int QEventIndex() { return BGSIronSights_uiIndex; }

    uint64_t unk00;             // 00
    uint64_t pWeapon;             // 08
};

// src: reasoned name (the player as a reference)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
// src: reasoned name (the player character singleton)
extern PlayerCharacter* pPlayer_2;
// src: reasoned name (the equip index of the weapon in the hands)
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

// src: reasoned name (the iron sights event of an actor sighted through the current weapon of the player)
inline BGSIronSights MakeIronSights(Actor* apActor)
{
    BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    return BGSIronSights(apActor, weapon.pObject);
}

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager
{
public:
    // src: reasoned name (hands a story event to the manager under the index of its event type)
    template <class T>
    unsigned int AddEvent(const T& arEvent)
    {
        return AddEvent(T::QEventIndex(), &arEvent);
    }

protected:
    // src: PC_PDB_2019 0x1407ed840
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEvent);
};

// src: PC_PDB_2019 (BSTSingletonImplicit<BGSStoryEventManager>)
template <class T>
class BSTSingletonImplicit
{
public:
    // src: PC_PDB_2019 0x14038ad70
    static T& QInstance();
};

namespace
{
    void HandleSightedStageChangeEvent(Actor& arActor, const BSFixedString& arPayload);
}

// src: PC_PDB_2019 0x140f70c00
// Entering the sighted state turns the sighted state of the actor on; when the player does it with an auto-aim
// target, the story manager is told that the target was sighted through the current weapon of the player.
// Leaving the state turns it off.
void HandleSightedStageChangeEvent(Actor& arActor, const BSFixedString& arPayload)
{
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload()) {
        arActor.SetSighted(true);
        if (&arActor == TESObjectREFR_pPlayerRefr) {
            arActor.SetActorSightedState(false);
            NiPointer<Actor> spfound(LookupActorByHandle(pPlayer_2->GetAutoAimActorSimple()));
            if (spfound) {
                BSScopedHandleRef<Actor> spactor(spfound);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(MakeIronSights(spactor));
            }
        }
    } else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload()) {
        arActor.SetSighted(false);
    }
}
}   // namespace ns_HandleSightedStageChangeEvent

// @f4 0x140f71b00  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_GetRagdollPhysicsWorldFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_GetRagdollPhysicsWorldFunctor

// @f4 0x140f71da0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_75e11f0a {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:virtual ~TESForm();void* SourceFiles;unsigned int formFlags,formID;unsigned short inGameFlags;unsigned char formType;};
class TESBoundObject:public TESForm {};
struct BGSObjectInstance {TESBoundObject* object;TBO_InstanceData* instanceData;};
class EquippedWeaponData {
public:unsigned int AttackState()const{return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this)+56);}
};
template<class T>class NiPointer {public:T* object;};
class EquippedItem {public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}const T* operator->()const{return item;}
 bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
struct AttackStateResult {
 bool& found;
 BSContainer::ForEachResult operator()(const EquippedItemData* data)const {
  unsigned int state=reinterpret_cast<const EquippedWeaponData*>(data)->AttackState();
  found=found||(state>=1&&state<=6);
  return state!=0&&state>=15&&state<=17?BSContainer::Stop:BSContainer::Continue;
 }
};
struct EquippedAttackVisitor {
 AttackStateResult& result;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{return result(item.spData.object);}
};
class AIProcess {public:template<class F>BSContainer::ForEachResult ForEachEquippedItem(unsigned char,const F&)const;};
BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
const BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray(const AIProcess*);
// src: PC_PDB_2019 0x140f71da0
// src: reasoned names for attack-state visitor captures
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedAttackVisitor>(unsigned char aeFormType,const EquippedAttackVisitor& arFunctor)const {
 BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
 const BSTArray<EquippedItem>* items=AIProcess_GetEquippedItemArray(this);
 BSContainer::ForEachResult result=BSContainer::Continue;
 if(items){
  BSTArrayConstIterator<EquippedItem> current=items->begin();const EquippedItem* end=items->end();
  for(;current!=end;++current){
   if(current->Item.object->formType==aeFormType){if(arFunctor(*current)==BSContainer::Stop){result=BSContainer::Stop;break;}}
  }
 }
 return result;
}

}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_75e11f0a

// @f4 0x140f72180  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatMotionStateChangeEvent {
// CombatEventSource_IsRegistered_CombatMotionStateChangeEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatMotionStateChangeEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatMotionStateChangeEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatMotionStateChangeEvent

// @f4 0x140f72280  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatMotionStateChangeEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatMotionStateChangeEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatMotionStateChangeEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatMotionStateChangeEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatMotionStateChangeEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMotionStateChangeEvent

// @f4 0x142ab3660  game/ai/animation/AnimationEventHandlers.cpp:137
namespace ns_init_sDragonCrashEffectModel {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace ns_init_sDragonCrashEffectModel

// @f4 0x142be7480
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);

// @f4 0x142be7d10
namespace ns_atexit_sDragonCrashEffectModel {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace ns_atexit_sDragonCrashEffectModel

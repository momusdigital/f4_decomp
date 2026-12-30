#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "NiPoint4.h"
#include <intrin.h>
#include <xmmintrin.h>

class BSFixedString {
public:
    const char* data;
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }
};

extern BSFixedString DAT_1458d5010;
extern BSFixedString DAT_1458d4eb8;
extern float DAT_142c48d60;
extern float DAT_143728400;
extern float DAT_1437283e8;
extern __declspec(thread) bool DAT_146a8d539;

namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        kLimb_Torso = 0
    };
}

enum COL_LAYER {
    kColLayer_Unidentified = 0
};

namespace hknpMotionPropertiesId {
    enum Preset {
        kPreset_Dynamic = 1
    };
}

class NiNode;
class NiAVObject;
class bhkWorld;
class TESObjectREFR;
class Actor;

struct bhkIAddToWorld;

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(DAT_142c48d60) {}
    void InvertNonUniform(NiTransform& out) const;
    NiTransform operator*(const NiTransform& rhs) const;
};
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    float pad;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    NiPoint3A operator*(float s) const {
        NiPoint3A res;
        __m128 v = _mm_load_ps(&x);
        __m128 sv = _mm_set1_ps(s);
        _mm_store_ps(&res.x, _mm_mul_ps(v, sv));
        return res;
    }
};

class NiObject : public NiRefObject {
public:
    virtual void VFunc_02();
    virtual void VFunc_03();
    virtual NiNode* IsNode();

    void DecRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) {
            DeleteThis();
        }
    }
};

class NiObjectNET : public NiObject {
public:
    BSFixedString name;
    uint8_t pad_18[0x10];
};

extern void FUN_141b97810(NiObjectNET*, const BSFixedString&);

class NiAVObject : public NiObjectNET {
public:
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    uint8_t pad_b0[0x50];

    virtual void VFunc_05();
    virtual void VFunc_06();
    virtual void VFunc_07();
    virtual void VFunc_08();
    virtual void VFunc_09();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29();
    virtual void VFunc_30();
    virtual void VFunc_31();
    virtual void VFunc_32();
    virtual void VFunc_33();
    virtual void VFunc_34();
    virtual void VFunc_35();
    virtual void VFunc_36();
    virtual void VFunc_37();
    virtual void VFunc_38();
    virtual void VFunc_39();
    virtual void VFunc_40();
    virtual void VFunc_41();
    virtual void VFunc_42();
    virtual void VFunc_43();
    virtual void VFunc_44();
    virtual void VFunc_45(bool);
    void Update(class NiUpdateData&);
};

class NiNode : public NiAVObject {
public:
    void* childrenData;
    uint8_t pad_108[0x2c];
    uint16_t childrenSize;
    uint8_t pad_136[0xa];

    NiNode(unsigned int);

    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    virtual void VFunc_46();
    virtual void VFunc_47();
    virtual void VFunc_48();
    virtual void VFunc_49();
    virtual void VFunc_50();
    virtual void VFunc_51();
    virtual void VFunc_52();
    virtual void VFunc_53();
    virtual void VFunc_54();
    virtual void VFunc_55();
    virtual void VFunc_56();
    virtual void VFunc_57();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void VFunc_59();
    virtual void VFunc_60();
    virtual void DetachChild(NiAVObject*);
};

template <unsigned int IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& rhs) {
        this->value = rhs.value;
    }
};

class HandleManager;
class BSHandleRefObject;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.value)
        {
            const unsigned int uiEntryIndex = arHandle.value & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.value & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned long>(arspSmartPointerOut->m_uiRefCount) >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& reference)
    {
        const unsigned int bits = handle.value;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int generation = bits & 0x3e00000;
            const HandleEntry& entry = DAT_1438cd030[index];
            reference = static_cast<T*>(static_cast<BSHandleRefObject*>(entry.spPointer));
            if (!(entry.iHandleEntryBits & (1u << 26)) || (entry.iHandleEntryBits & 0x3e00000) != generation ||
                (static_cast<unsigned long>(reference.operator->()->m_uiRefCount) >> 11) != index) {
                handle.value = 0;
                reference = 0;
            }
        } else {
            reference = 0;
        }
        return reference.operator->() != 0;
    }
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

struct REFRLoadedData {
    uint8_t pad_00[0x20];
    union {
        struct {
            bool bHasCollision : 1;
            bool bHasAddon : 1;
        };
        uint16_t flags;
    };
};

struct BipedAnimData {
    uint8_t pad_00[0xe78];
    uint8_t flag_e78;
};

class BGSEquipIndex {
public:
    uint32_t index;
};

extern BGSEquipIndex DAT_1458e2998;

class AIProcess {
public:
    uint8_t pad_00[0xdf];
    uint8_t processLevel;

    void DeferHideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM, NiNode*, NiNode*, bool);
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void VFunc_01();
    virtual void VFunc_02();
    virtual void VFunc_03();
    virtual void VFunc_04();
    virtual void VFunc_05();
    virtual void VFunc_06();
    virtual void VFunc_07();
    virtual void VFunc_08();
    virtual void VFunc_09();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13(uint32_t);
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29();
    virtual void VFunc_30();
    virtual void VFunc_31();
    virtual void VFunc_32();
    virtual void VFunc_33();
    virtual void VFunc_34();
    virtual void VFunc_35();
    virtual void VFunc_36();
    virtual void VFunc_37();
    virtual void VFunc_38();
    virtual void VFunc_39();
    virtual void VFunc_40();
    virtual void VFunc_41();
    virtual void VFunc_42();
    virtual void VFunc_43();
    virtual void VFunc_44();
    virtual void VFunc_45();
    virtual void VFunc_46();
    virtual void VFunc_47();
    virtual void VFunc_48();
    virtual void VFunc_49();
    virtual void VFunc_50();
    virtual void VFunc_51();
    virtual void VFunc_52();
    virtual void VFunc_53();
    virtual void VFunc_54();
    virtual void VFunc_55();
    virtual void VFunc_56();
    virtual void VFunc_57();
    virtual void VFunc_58();
    virtual void VFunc_59();
    virtual void VFunc_60();
    virtual void VFunc_61();
    virtual void VFunc_62();
    virtual void VFunc_63();
    virtual void VFunc_64();
    virtual void VFunc_65();
    virtual void VFunc_66();
    virtual void VFunc_67();
    virtual void VFunc_68();
    virtual void VFunc_69();
    virtual void VFunc_70();
    virtual void VFunc_71();
    virtual void VFunc_72();
    virtual void VFunc_73();
    virtual void VFunc_74();
    virtual void VFunc_75();
    virtual void VFunc_76();
    virtual void VFunc_77();
    virtual void VFunc_78();
    virtual void VFunc_79();
    virtual void VFunc_80();
    virtual void VFunc_81();
    virtual void VFunc_82();
    virtual void VFunc_83();
    virtual void VFunc_84();
    virtual void VFunc_85();
    virtual void VFunc_86();
    virtual void VFunc_87();
    virtual void VFunc_88();
    virtual void VFunc_89();
    virtual void VFunc_90();
    virtual void VFunc_91();
    virtual void VFunc_92();
    virtual void VFunc_93();
    virtual void VFunc_94();
    virtual void VFunc_95();
    virtual void VFunc_96();
    virtual void VFunc_97();
    virtual void VFunc_98();
    virtual void VFunc_99();
    virtual void VFunc_100();
    virtual void VFunc_101();
    virtual void VFunc_102();
    virtual void VFunc_103();
    virtual void VFunc_104();
    virtual void VFunc_105();
    virtual void VFunc_106();
    virtual void VFunc_107();
    virtual void VFunc_108();
    virtual void VFunc_109();
    virtual void VFunc_110();
    virtual void VFunc_111();
    virtual void VFunc_112();
    virtual void VFunc_113();
    virtual void VFunc_114();
    virtual void VFunc_115();
    virtual void VFunc_116();
    virtual void VFunc_117();
    virtual void VFunc_118();
    virtual void VFunc_119();
    virtual void VFunc_120();
    virtual void VFunc_121();
    virtual void VFunc_122();
    virtual void VFunc_123();
    virtual void VFunc_124();
    virtual void VFunc_125();
    virtual void VFunc_126();
    virtual void VFunc_127();
    virtual void VFunc_128();
    virtual void VFunc_129();
    virtual void VFunc_130();
    virtual void VFunc_131();
    virtual void VFunc_132();
    virtual void VFunc_133();
    virtual void VFunc_134();
    virtual void VFunc_135();
    virtual void VFunc_136();
    virtual void VFunc_137();
    virtual void VFunc_138();
    virtual void VFunc_139();
    virtual void VFunc_140();
    virtual void VFunc_141();
    virtual void VFunc_142();
    virtual void VFunc_143();
    virtual void VFunc_144();
    virtual void VFunc_145();
    virtual void VFunc_146();
    virtual void VFunc_147();
    virtual void VFunc_148();
    virtual void VFunc_149();
    virtual void VFunc_150();
    virtual void VFunc_151();
    virtual void VFunc_152();
    virtual void VFunc_153();
    virtual void VFunc_154();
    virtual void VFunc_155();
    virtual void VFunc_156();
    virtual void VFunc_157();
    virtual void VFunc_158();
    virtual void VFunc_159();
    virtual void VFunc_160();
    virtual void VFunc_161();
    virtual BipedAnimData** VFunc_162();

    uint8_t pad_08[0x12];
    uint8_t formType;
    uint8_t pad_1b[0x5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad_30[0x18];
    uint8_t animGraphHolder[112];
    TESObjectCELL* parentCell;
    uint8_t pad_c0[0x30];
    REFRLoadedData* loadedData;
    uint8_t pad_f8[0x12];
    uint8_t stateFlag;
    uint8_t pad_10b[0x5];

    virtual NiAVObject* Get3D() const;
    static bool HasAddonFlags(NiNode*);
    bool HasCollision() const { return loadedData ? loadedData->bHasCollision : false; }
    bool HasAddon() const { return loadedData ? loadedData->bHasAddon : false; }
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad_110[0x1f0];
    AIProcess* currentProcess;
    uint8_t pad_308[0x7c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > attackerHandle;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetKillerHandle() const {
        return attackerHandle;
    }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    bool GetWeaponMovement(BGSEquipIndex, NiPoint3&);
    BSSoundHandle PlaySoundByEditorName(const char*, bool, unsigned int, bool);
    void HideDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM, NiNode*, NiNode*, bool);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool);
};

class BipedAnim {
public:
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiAVObject*, bool);
};

class TaskQueueInterface {
public:
    void QueueBiped3DDetach(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiAVObject* __restrict, bool);
};

extern TaskQueueInterface* DAT_145ac64f0;

struct DISMEMBERMENT_CREATION_DATA {
    uint8_t pad_00[0x40];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > targetHandle;
    uint8_t pad_44[0x4];
    NiAVObject* headOrRootNode;
    NiNode* limbSourceNode;
    uint8_t pad_58[0x34];
    BGSBodyPartDefs::LIMB_ENUM limbEnum;
    uint32_t dismemberType;
    uint8_t pad_94[0x4];
    bool skipVelocity;
    uint8_t pad_99[0x2];
    bool isDeferred;
    uint8_t pad_9c[0x1];
    bool flag9d;
};

class BGSDismembermentManager {
public:
    void SpawnGoreEffects(const DISMEMBERMENT_CREATION_DATA&, NiPointer<NiNode>&, NiPointer<NiNode>&);
    void AddDismembermentVelocityToLimb(const Actor&, NiAVObject&);
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb);
};

namespace {
    bool RemoveCollisionFromChildren_1402b25d0(const bhkWorld*, NiNode&, BGSBodyPartDefs::LIMB_ENUM);
}

namespace bhkUtilFunctions {
    void MoveCollisionToNewObject(NiAVObject*, NiAVObject*);
    bool CreateUniquePhysicsSystem(NiAVObject&);
    void SetLayerAndSync(NiAVObject*, COL_LAYER, bool);
    void AddVelocity(NiAVObject*, const NiPoint3&, bool);
    void SyncInstanceTo3d(NiAVObject&, bhkWorld*);
}

class bhkWorld {
public:
    uint8_t pad_00[0x60];
    void* hknpWorld;

    static bool SetDismemberedLimb(NiAVObject*, bool, bool);
    bool AddObjects(NiAVObject*, bool, bool, unsigned int, bool, const bhkIAddToWorld*);
    static bool SetMotion(NiAVObject*, hknpMotionPropertiesId::Preset, bool, bool, bool);
};

extern void FUN_141d6d890(void*);
extern void FUN_141d6d8f0(void*);
extern void FUN_141d6d8b0(void*);
extern void FUN_14081d450(void*, bool);
struct PrevLimbFunctor {
    NiPointer<NiNode>* pspPrevLimb;
    explicit PrevLimbFunctor(NiPointer<NiNode>& arspPrevLimb) : pspPrevLimb(&arspPrevLimb) {}
};
struct HeadGroupFunctor {
    unsigned int* pHeadGroup;
    explicit HeadGroupFunctor(unsigned int& arHeadGroup) : pHeadGroup(&arHeadGroup) {}
};
extern void FUN_1402bb4e0(NiAVObject*, const PrevLimbFunctor&);
extern void FUN_1402ba8c0(NiAVObject*, void*);
extern void FUN_1402bb160(NiAVObject*, const HeadGroupFunctor&);
extern void FUN_1402bb320(NiAVObject*, const HeadGroupFunctor&);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        RefCount<T>::Release(ptr);
    }
    T* operator->() const { return ptr; }
};

class VATSCommand {
public:
    uint8_t pad_00[0x8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > targetHandle;
    BGSBodyPartDefs::LIMB_ENUM limbEnum;
};

class BGSCameraShot {
public:
    uint8_t pad_00[0x64];
    uint32_t locationType;
    uint32_t targetType;

    void SetCameraLocation(NiAVObject*);
    void SetCameraTarget(NiAVObject*);
};

class VATS {
public:
    uint8_t pad_00[0x40];
    uint32_t mode;

    bool GetCurrentAction(BSTSmartPointer<VATSCommand>&) const;
    BGSCameraShot* GetCurrentCamera() const;
};

extern VATS* DAT_1458e2a30;

class NiUpdateData {
public:
    float time;
    uint16_t pad_04;
    int16_t pad_04_hi;
    void* ptr1;
    void* ptr2;
    uint32_t flags;

    NiUpdateData() : time(0.0f), ptr1(0), ptr2(0), flags(0) {}
};

class BSPhysicsWorldLock {
public:
    void* hknpWorld;
    uint32_t mode;

    BSPhysicsWorldLock(bhkWorld* world) : mode(1) {
        if (!DAT_146a8d539) {
            if (world) {
                hknpWorld = world->hknpWorld;
                if (hknpWorld) {
                    FUN_141d6d890(hknpWorld);
                }
            } else {
                hknpWorld = 0;
            }
        } else {
            hknpWorld = 0;
            mode = 2;
        }
    }

    ~BSPhysicsWorldLock() {
        if (hknpWorld) {
            if (mode == 0) {
                FUN_141d6d8f0(hknpWorld);
            } else {
                FUN_141d6d8b0(hknpWorld);
            }
        }
    }
};

static inline Actor* CastToActor(TESObjectREFR* ref) {
    return ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x1402adf20
void BGSDismembermentManager::ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb)
{
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcopy(arInput.targetHandle);
    NiPointer<TESObjectREFR> spactorhandle;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcopy, spactorhandle);
    Actor* actor = CastToActor(spactorhandle);
    if (!actor) {
        return;
    }

    NiAVObject* actor3D = actor->TESObjectREFR::Get3D();
    NiAVObject* dismemberObj = BSUtilities::GetObjectByName(actor3D, DAT_1458d5010, true, true);
    NiNode* dismemberNode = dismemberObj ? dismemberObj->IsNode() : 0;
    bhkWorld* world = actor->parentCell->GetHavokWorld();

    bool isHomerun = (arInput.dismemberType == 6);

    if (dismemberNode == 0) {
        dismemberNode = new NiNode(0);
        FUN_141b97810(dismemberNode, DAT_1458d5010);
        static_cast<NiNode*>(actor3D)->AttachChild(dismemberNode, true);
    }

    SpawnGoreEffects(arInput, aspLimb, aspPrevLimb);

    if (aspPrevLimb && aspLimb && aspLimb->name != aspPrevLimb->name) {
        if (actor->stateFlag != 1) {
            BipedAnim::RunBiped3DDetach(actor->GetActorHandle(), aspPrevLimb, false);
        } else {
            DAT_145ac64f0->QueueBiped3DDetach(actor->GetActorHandle(), aspPrevLimb, false);
        }
        aspPrevLimb = 0;
    }

    if (!aspPrevLimb && arInput.limbSourceNode->childrenData && arInput.limbSourceNode->childrenSize &&
        actor->HasCollision()) {
        RemoveCollisionFromChildren_1402b25d0(world, *arInput.limbSourceNode, arInput.limbEnum);
    }

    if (aspLimb != 0) {
        NiAVObject* foundObj = BSUtilities::GetObjectByName(aspLimb, DAT_1458d4eb8, true, true);
        if (foundObj && foundObj != aspLimb && foundObj->parent && !(*actor->VFunc_162())->flag_e78) {
            foundObj->parent->DetachChild(foundObj);
        }

        if (aspPrevLimb) {
            bhkUtilFunctions::MoveCollisionToNewObject(aspPrevLimb, aspLimb);
            if (spactorhandle->stateFlag != 1) {
                BipedAnim::RunBiped3DDetach(arInput.targetHandle, aspPrevLimb, false);
            } else {
                DAT_145ac64f0->QueueBiped3DDetach(arInput.targetHandle, aspPrevLimb, false);
            }
        }

        if (!aspPrevLimb) {
            bhkUtilFunctions::CreateUniquePhysicsSystem(*aspLimb);

            NiTransform rotMult;
            NiTransform rot;
            actor3D->worldTransform.InvertNonUniform(rot);
            rotMult = rot * arInput.limbSourceNode->worldTransform;
            aspLimb->localTransform = rotMult;
        }

        if (dismemberNode) {
            dismemberNode->AttachChild(aspLimb, true);
            NiUpdateData UpdateData;
            dismemberNode->Update(UpdateData);
        }

        if (!actor->HasAddon()) {
            bool hasAddon = TESObjectREFR::HasAddonFlags(aspLimb->IsNode());
            if (actor->loadedData) {
                if (hasAddon) {
                    actor->loadedData->flags |= 2;
                } else {
                    actor->loadedData->flags &= ~2;
                }
            }
        }

        if (!aspPrevLimb) {
            BSPhysicsWorldLock worldLock(world);

            bhkUtilFunctions::SetLayerAndSync(aspLimb, kColLayer_Unidentified, true);
            bhkWorld::SetDismemberedLimb(aspLimb, true, true);
            actor->VFunc_13(4);
            world->AddObjects(aspLimb, true, false, 0, true, 0);
            bhkWorld::SetMotion(aspLimb, hknpMotionPropertiesId::kPreset_Dynamic, true, true, true);

            if (!arInput.skipVelocity) {
                NiPointer<Actor> spkiller;
                NiPoint3A direction(NiPoint3::ZERO);
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actor->GetKillerHandle(), spkiller);

                if (isHomerun && spkiller && spkiller->GetWeaponMovement(DAT_1458e2998, direction)) {
                    direction.z += DAT_143728400;
                    NiPoint3 velocity;
                    velocity = direction * DAT_1437283e8;
                    bhkUtilFunctions::AddVelocity(aspLimb, velocity, false);
                    actor->PlaySoundByEditorName("UIPerkHomerun", false, 0x11, true);
                } else {
                    AddDismembermentVelocityToLimb(*actor, *aspLimb);
                }
            }

            bhkUtilFunctions::SyncInstanceTo3d(*aspLimb, world);
        }
    }

    arInput.limbSourceNode->VFunc_45(true);

    if (actor->HasCollision() &&
        RemoveCollisionFromChildren_1402b25d0(world, *arInput.limbSourceNode, arInput.limbEnum)) {
        FUN_14081d450(&actor->animGraphHolder, false);
    }

    if (arInput.isDeferred && actor->currentProcess && actor->currentProcess->processLevel <= 1 && aspLimb) {
        actor->currentProcess->DeferHideDismemberedLimb(arInput.limbEnum, arInput.limbSourceNode, aspLimb, arInput.isDeferred);
    } else {
        actor->HideDismemberedLimb(arInput.limbEnum, arInput.limbSourceNode, aspLimb, arInput.isDeferred);
    }

    if (arInput.flag9d && aspPrevLimb) {
        FUN_1402bb4e0(aspLimb, PrevLimbFunctor(aspPrevLimb));
    }

    if (!arInput.isDeferred && DAT_1458e2a30->mode == 1 && aspLimb) {
        BSTSmartPointer<VATSCommand> spcommand;
        if (DAT_1458e2a30->GetCurrentAction(spcommand) && spcommand->limbEnum == arInput.limbEnum) {
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(spcommand->targetHandle, sptarget);
            Actor* vatsActor = CastToActor(sptarget);
            if (vatsActor && vatsActor == actor) {
                BGSCameraShot* cam = DAT_1458e2a30->GetCurrentCamera();
                if (cam) {
                    if (cam->locationType == 2) {
                        cam->SetCameraLocation(aspLimb);
                    }
                    if (cam->targetType == 2) {
                        cam->SetCameraTarget(aspLimb);
                    }
                }
            }
        }
    }

    if (arInput.limbEnum == BGSBodyPartDefs::kLimb_Torso && arInput.isDeferred) {
        struct AVVisitor {
            uint8_t dummy;
        };
        AVVisitor avVisitor = {};
        FUN_1402ba8c0(arInput.headOrRootNode, &avVisitor);

        BSPhysicsWorldLock worldLock(world);
        unsigned int headGroup = 0;
        FUN_1402bb160(arInput.headOrRootNode, HeadGroupFunctor(headGroup));
        FUN_1402bb320(dismemberObj, HeadGroupFunctor(headGroup));
    }
}

// src/f4staging/f4blk_140fa0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140fab970
namespace f4m_140fab970 {
class BGSExplosion;
class EffectItem;
class HandleManager;
class MagicCaster;
class MagicItem;
class NiLight;
class NonActorMagicCaster;
class TESObjectCELL;
class TESObjectWEAP;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct NiMatrix3 {
    __declspec(align(16)) float entry[3][4];
};

class BGSExplosion : public TESForm {
public:
    unsigned char pad_0020[0x114];
    unsigned int uiFlags;
};

struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;
    TESObjectCELL* pCell;
    TESObjectREFR* pOwnerRef;
    TESObjectREFR* pExplodedRef;
    TESObjectREFR* pSpawnRef;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicCaster* pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = NULL) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOldObject = m_pObject;
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPtr) {
        return *this = arPtr.m_pObject;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* apObject);
    static __declspec(noalias) bool GetSmartPointer(const ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer); // Q14: avoids spurious local alias escape
};

class ActorCause {
public:
    ActorCause(Actor* apActor);

    uint32_t uiData[6];
};

class Projectile : public TESObjectREFR {
public:
    ObjectRefHandle GetShooter() const { return hShooter; }

    unsigned char pad_0110[0x98];
    ObjectRefHandle hShooter;
};

struct hknpClosestUniqueBodyIdHitCollector {
    unsigned char data[1040];
};

template <class T>
class BGSObjectInstanceT {
public:
    TESForm* pForm;
    void* pInstanceData;
};

class Explosion : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Explosion* apExplosion);
    };
    class ExplosionTarget;

    static Explosion* SpawnExplosion(SpawnExplosionData& arData);
    ObjectRefHandle GetOwner() const { return hOwner; }

    hknpClosestUniqueBodyIdHitCollector Collector;
    void* hExplosionDBHandle;
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    BSSimpleList<ExplosionTarget*> TargetList;
    BSTArrayBase SoundHandleA_base;
    unsigned char SoundHandleA_buf[0x28];
    NiPointer<NiLight> spLight;
    ObjectRefHandle hOwner;
    ObjectRefHandle hExplodedRef;
    ObjectRefHandle hCreatedRef;
    ActorCause* spActorCause;
    NonActorMagicCaster* pCaster;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    int iFrameCount;
    NiPoint3A ClosestPoint;
    NiPoint3A ClosestPointNormal;
    float fCalculatedDamage;
    float fScale;
    unsigned int uiFlags;
};

class IExplosionFactory {
public:
    virtual ~IExplosionFactory();
    virtual Explosion* Create(SpawnExplosionData& arData) = 0;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern bool DAT_145ad6c90;
extern IExplosionFactory* DAT_145ad6d00[2];
extern ObjectRefHandle DAT_1438cce04;
extern Explosion::Manager* DAT_145a6ad70;

bool FUN_1403f8980(TESObjectREFR* apRef);

struct AutoMemContext {
    unsigned int uiOldContext;
    AutoMemContext(unsigned int auiContext) {
        uiOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }
};

static inline IExplosionFactory* GetExplosionFactory(unsigned char aucType) {
    if (!DAT_145ad6c90) {
        DAT_145ad6c90 = true;
        memset(DAT_145ad6d00, 0, sizeof(DAT_145ad6d00));
    }
    return (aucType < 2) ? DAT_145ad6d00[aucType] : NULL;
}

static inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

static inline ActorCause* CreateActorCause(Actor* apActor) {
    void* pMem = MemoryManager::Instance().Allocate(sizeof(ActorCause), 0, false);
    if (pMem)
        return new (pMem) ActorCause(apActor);
    return NULL;
}

// src: PC_PDB_2019 0x140fab970
Explosion* Explosion::SpawnExplosion(SpawnExplosionData& arData) {
    AutoMemContext memContext(0x5d);
    Explosion* pExplosion = NULL;
    if (arData.pExplosionBase && arData.pCell) {
        {
            TESObjectREFR* pOwner = arData.pOwnerRef;
            NiPointer<TESObjectREFR> spshooter(pOwner);
            if (pOwner) {
                typedef Projectile* (__fastcall* IsProjectileFn)(TESObjectREFR*);
                Projectile* pProj = (*reinterpret_cast<IsProjectileFn* const*>(pOwner))[182](pOwner);
                if (pProj) {
                    NiPointer<TESObjectREFR> spTemp;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pProj->GetShooter(), spTemp);
                    if (spTemp)
                        spshooter = spTemp;
                }
            }

            unsigned int uiType = (arData.pExplosionBase->uiFlags >> 7) & 1;
            IExplosionFactory* pFactory = GetExplosionFactory(static_cast<unsigned char>(uiType));
            if (pFactory)
                pExplosion = pFactory->Create(arData);

            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pExplosion);
        }

        if (pExplosion) {
            NiPointer<TESObjectREFR> spowner;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pExplosion->GetOwner(), spowner);
            if (spowner) {
                Actor* pActor = (spowner->cFormType == 0x41) ? static_cast<Actor*>(spowner.m_pObject) : NULL;
                ActorCause* pActorCause = NULL;
                if (pActor) {
                    pActorCause = CreateActorCause(pActor);
                } else {
                    typedef ActorCause* (__fastcall* GetActorCauseFn)(TESObjectREFR*);
                    pActorCause = (*reinterpret_cast<GetActorCauseFn* const*>(spowner.m_pObject))[102](spowner);
                }
                typedef void (__fastcall* SetActorCauseFn)(Explosion*, ActorCause*);
                (*reinterpret_cast<SetActorCauseFn* const*>(pExplosion))[101](pExplosion, pActorCause);
            }

            pExplosion->hExplodedRef = GetRefHandle(arData.pExplodedRef);

            if (arData.pExplodedRef && FUN_1403f8980(arData.pExplodedRef))
                arData.pExplodedRef->AddChange(4);

            typedef void (__fastcall* InitializeFn)(Explosion*);
            (*reinterpret_cast<InitializeFn* const*>(pExplosion))[198](pExplosion);
            DAT_145a6ad70->Add(pExplosion);
        }
    }

    return pExplosion;
}
}   // namespace f4m_140fab970

// @f4 0x140fabc60
namespace f4m_140fabc60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    void operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
};
class MemoryManager {
  public:
    void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
class ExtraDataList;
extern void FUN_140080790(ExtraDataList *);
class ExtraDataList {
  public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            FUN_140080790(this);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class Storage> class BSPointerHandle : public Storage {
  public:
    BSPointerHandle() {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
class TESForm;
class TESLeveledList;
class Actor;
struct TESWorldSpace;
struct TESObjectCELL;
struct RefCount {
    virtual void destroy();
    virtual void DeleteThis();
    long count;
    void release() {
        long remaining = _InterlockedDecrement(&count);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
struct ActorCause;
struct ReferenceMethods {
    void *pad[101];
    void (*SetActorCause)(TESObjectREFR *, ActorCause *);
};

class BSScrapArrayAllocator;
extern void FUN_141b114b0(BSScrapArrayAllocator *self);
class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void Deallocate() { FUN_141b114b0(this); }
};
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern bool FUN_141b10d50(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void FUN_14007e940(void *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, reserve, elemSize);
    }
    __forceinline void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T *next = static_cast<T *>(data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct INSTANCE_FILTER {
    unsigned a;
    unsigned short b;
    unsigned char c;
    BSScrapArray<char> array;
    INSTANCE_FILTER() : a(0), b(0), c(0) {}
};
extern const INSTANCE_FILTER &FUN_14015b2d0(INSTANCE_FILTER *self, const INSTANCE_FILTER &arSource);

struct ContainerItemExtra {
    char data[0x18];
    ~ContainerItemExtra() { FUN_14007e940(this); }
};
struct CALCED_OBJECT {
    TESForm *pForm;
    char pad08[0x10];
    ContainerItemExtra extra;
    INSTANCE_FILTER filter;
};

struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR *) {}
    NiPoint3 location, direction;
    TESBoundObject *object;
    TESObjectCELL *interior;
    TESWorldSpace *world;
    TESObjectREFR *reference;
    void *addPrimitive;
    void *additionalData;
    struct ExtraOwner {
        ExtraDataList *ptr;
        ~ExtraOwner() {
            if (ptr)
                ptr->release();
        }
    } extra;
    INSTANCE_FILTER *instanceFilter;
    void *modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};

class TESDataHandler {
  public:
    ObjectRefHandle FUN_1401140b0(NEW_REFR_DATA &);
};
extern TESDataHandler *DAT_1458cf080;
extern bool FUN_14000ab60(void *, void *);
extern TESLeveledList *FUN_14015d1b0(TESForm *apForm);
extern unsigned short FUN_140d79e90(Actor const *self);
extern void FUN_14015bdb0(TESLeveledList *self, unsigned short asLevel, unsigned short asCount, void *arOutCont,
                          int aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER *apInstanceFilter,
                          char const *apOverrideName);
extern TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern void FUN_1404115c0(TESObjectREFR *self, bool abVal);
extern bool FUN_1400f73a0(void *self, TESObjectCELL *apCell, bool abIgnorebuffered);
extern void FUN_140faa0b0(void *self, TESObjectREFR &arRef, float afDelay);
extern int FUN_141c8de20(char const *apNameText, void *arResult, void *arArgs, unsigned int auiPriority);
extern Actor *DAT_145aa4388;
extern void *DAT_145aa4288;
extern void *DAT_145a6ad70;

struct ArgsType {
    int lod;
    unsigned loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1,
        loadTextures : 1;
    ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
             bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
        : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
          useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures) {}
};

struct TESModel {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual const char *GetModel();
    char pad08[0x78];
};
struct BGSExplosion {
    char pad00[0x78];
    TESModel model;
    TESForm *pPlacedObject;
    char pad100[0x134 - 0x100];
    unsigned flags;
    char pad138[4];
    float fAudioLifetime;
    bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct ModelDBState {
    char pad[0x360];
    unsigned flags;
    bool Test(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern ModelDBState *DAT_145a73360;

class TESObjectREFR {
  public:
    ReferenceMethods *methods;
    char pad08[8];
    unsigned flags;
    char pad14[0xc];
    RefCount references;
    char pad30[0x88];
    TESObjectCELL *pParentCell;
    NiPoint3 angle;
    float angleW;
    NiPoint3 location;
    char pad_dc[4];
    BGSExplosion *pData;
};

class Explosion : public TESObjectREFR {
  public:
    char pad_e8[0x520 - 0xe8];
    char hExplosionDBHandle[8];
    char pad528[0x598 - 0x528];
    ObjectRefHandle hCreatedRef;
    char pad59c[4];
    ActorCause *spActorCause;
    void Initialize();
};

// src: PC_PDB_2019 0x140fabc60
void Explosion::Initialize() {
    ScopedMemoryContext scope(0x5d);
    ArgsType args;
    FUN_141c8de20(pData->model.GetModel(), &hExplosionDBHandle, &args, 0);
    if (DAT_145a73360->Test(1))
        return;
    TESForm *pObject = pData->pPlacedObject;
    if (!pObject)
        return;
    TESLeveledList *list = FUN_14015d1b0(pObject);
    INSTANCE_FILTER filter;
    if (list) {
        BSScrapArray<CALCED_OBJECT> calcobjA(0x10, 0x58);
        FUN_14015bdb0(list, FUN_140d79e90(DAT_145aa4388), 1, &calcobjA, 0, true, &filter, 0);
        TESForm *pCalced;
        if (calcobjA.size && (pCalced = calcobjA[0].pForm))
            FUN_14015b2d0(&filter, calcobjA[0].filter);
        else
            pCalced = 0;
        pObject = pCalced;
    }
    if (pObject) {
        TESObjectCELL *cell = pParentCell;
        TESWorldSpace *world = FUN_14040f290(this);
        NEW_REFR_DATA data;
        data.location = location;
        data.direction = angle;
        data.object = reinterpret_cast<TESBoundObject *>(pObject);
        data.interior = cell;
        data.world = world;
        data.reference = 0;
        data.addPrimitive = 0;
        data.additionalData = 0;
        data.extra.ptr = 0;
        data.instanceFilter = &filter;
        data.modExtra = 0;
        data.maxLevel = 0;
        data.forcePersist = false;
        data.clearStillLoadingFlag = true;
        data.initializeScripts = true;
        data.initiallyDisabled = false;
        hCreatedRef = DAT_1458cf080->FUN_1401140b0(data);
        TESObjectREFR *retained = 0;
        FUN_14000ab60(&hCreatedRef, &retained);
        struct { TESObjectREFR *p; } h = { retained };
        if (h.p) {
            h.p->flags |= 0x8000000;
            if (spActorCause)
                h.p->methods->SetActorCause(h.p, spActorCause);
            if (!pData->Test(9)) {
                FUN_1404115c0(h.p, true);
                if (FUN_1400f73a0(DAT_145aa4288, h.p->pParentCell, false) && pData->fAudioLifetime > 0.0f)
                    FUN_140faa0b0(DAT_145a6ad70, *h.p, pData->fAudioLifetime);
            }
            h.p->references.release();
        }
    }
}
}   // namespace f4m_140fabc60

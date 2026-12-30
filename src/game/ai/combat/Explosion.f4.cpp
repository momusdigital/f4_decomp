// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"
#include "BSHandleRefObject.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSScrapArray.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/CFilter.h"
#include "types/EffectItem.h"
#include "types/MagicCaster.h"
#include "types/NonActorMagicCaster.h"
#include "types/TESObjectCELL.h"
#include "types/ActorCause.h"
#include "types/BGSPrimitive.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSExplosionData.h"
#include "types/TESLeveledList.h"
#include "enums/LeveledListAllBelowForce.h"

// @f4 0x140fa9d90  game/ai/combat/Explosion.cpp:205
namespace ns_Explosion_Manager_Add {
extern "C"
{
    extern __declspec(thread) int32_t etMemContextS;
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

class MemoryManagerAutoContext
{
public:
    explicit MemoryManagerAutoContext(int32_t aiContext)
        : m_iPrevious(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS = m_iPrevious;
    }

private:
    int32_t m_iPrevious;
};

template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return m_uiHandle == arOther.m_uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return m_uiHandle != arOther.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};


template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arValue) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const T*>(data)[i] == arValue)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(data)[uiIndex]) T(arValue);
        }
    }
};



class TESObjectREFR
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t uiRefCount;
    uint32_t pad2C;

    bool HasRefCount() const { return (uiRefCount & 0x3ff) != 0; }
};

class Explosion : public TESObjectREFR
{
public:
    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Add(Explosion* apExplosion);

        BSSpinLock ManagerLock;
        BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fa9d90
void Explosion::Manager::Add(Explosion* apExplosion)
{
    MemoryManagerAutoContext context(0x5d);
    if (apExplosion)
    {
        BSAutoLock<BSSpinLock> lock(ManagerLock);
        if (apExplosion->HasRefCount())
        {
            BSPointerHandle<Explosion> hCreated = BSPointerHandleManagerInterface<Explosion, HandleManager>::CreateHandle(apExplosion);
            BSPointerHandle<Explosion> hHandle(hCreated);
            if (hHandle.m_uiHandle != BSUntypedPointerHandle_21_5_hNull)
            {
                if (listData.Find(hHandle) == 0xFFFFFFFF)
                {
                    listData.Add(hHandle);
                }
            }
        }
    }
}
}   // namespace ns_Explosion_Manager_Add

// @f4 0x140fa9ed0  game/ai/combat/Explosion.cpp:228
namespace ns_Explosion_Manager_Remove {
extern __declspec(thread) unsigned etMemContextS;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned next) : previous(etMemContextS) { etMemContextS = next; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned previous;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : id(other.id) {}
    explicit BSPointerHandle(unsigned value) { id.value = value; }
    static BSPointerHandle FromPointer(T* object);
    bool operator==(const BSPointerHandle& other) const { return id.value == other.id.value; }
    Handle id;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

class Explosion {
public:
    class Manager {
    public:
        void Remove(Explosion* apExplosion);
    private:
        void RemoveAtChecked(unsigned index);
        struct HandleList : BSTArrayHeapAllocator, BSTArrayBase {};
        char singleton;
        BSSpinLock ManagerLock;
        HandleList listData;
    };

    unsigned GetRefCount() const {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x28) & 0x3ff;
    }
};

template <class T, class Handle>
BSPointerHandle<T, Handle> BSPointerHandle<T, Handle>::FromPointer(T* object) {
    if (!object->GetRefCount())
        return BSPointerHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

struct FindExplosion {
    Explosion* target;
    bool operator()(BSPointerHandle<Explosion> current) const {
        return BSPointerHandle<Explosion>::FromPointer(target) == current;
    }
};

// src: PC_PDB_2019 0x140fa9ed0
void Explosion::Manager::Remove(Explosion* apExplosion)
{
    ScopedMemoryContext context(0x5d);
    if (apExplosion) {
        BSAutoLock<BSSpinLock> guard(ManagerLock);
        const unsigned count = listData.size;
        unsigned found = ~0u;
        FindExplosion search = { apExplosion };
        for (unsigned i = 0; i < count && found == ~0u; ++i) {
            if (search(static_cast<const BSPointerHandle<Explosion>*>(listData.data)[i]))
                found = i;
        }
        if (found < listData.size)
            RemoveAtChecked(found);
    }
}
}   // namespace ns_Explosion_Manager_Remove

// @f4 0x140faa010  game/ai/combat/Explosion.cpp:246
namespace ns_Explosion_Manager_RemoveAll {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace Explosion {
class Manager {
public:
    void RemoveAll();

private:
    void RemoveAtChecked(uint32_t a_index);

public:
    uint32_t unk00;
    BSSpinLock lock;          // +0x04
    uint8_t unk0c[0x14];
    uint32_t count;           // +0x20
};
}

// Removes every explosion, first one each time, under the manager's lock, with the memory context set to 0x5d.
// src: PC_PDB_2019 0x140faa010
void Explosion::Manager::RemoveAll()
{
    MemoryContextScope context(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    while (count) {
        RemoveAtChecked(0);
    }
}
}   // namespace ns_Explosion_Manager_RemoveAll

// @f4 0x140faa160  game/ai/combat/Explosion.cpp:292
namespace ns_Explosion_Manager_Update_float {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern bool BSFadeNode_bFadeEnabled;
struct NiAVObject;
struct BSFadeNode;
struct NiAVMethods {
  void *base[6];
  BSFadeNode *(*asFadeNode)(NiAVObject *);
};
struct NiAVObject {
  NiAVMethods *methods;
  char objectState[0x100];
  struct Flags {
    unsigned __int64 value;
    bool Get(unsigned bit) const { return (value & (1ULL << bit)) != 0; }
  } m_uFlags;
  char fadeControl[0xc];
  unsigned char eMultType;
  bool testFlag(unsigned bit) const { return m_uFlags.Get(bit); }
};
struct BSFadeNode : NiAVObject {
  char fadeState[0x80];
  float fCurrentFade;
};
class TESObjectREFR;
struct RefMethods {
  void *base[136];
  void (*set3D)(TESObjectREFR *, void *, bool);
  void *sceneAccess[3];
  NiAVObject *(*get3D)(TESObjectREFR *);
  void *updateDispatch[58];
  void (*update)(TESObjectREFR *, float);
};
struct HandleObject {
  struct Methods {
    void *destructor;
    void (*deleteThis)(HandleObject *);
  } *methods;
  long count;
  void release() {
    if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
class TESObjectREFR {
public:
  RefMethods *methods;
  char formData[8];
  unsigned iFormFlags;
  char formInfo[12];
  HandleObject handle;
  char referenceData[0xda];
  unsigned char eModelState;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};
class Explosion : public TESObjectREFR {
public:
  class Manager;
};
template <class T> struct NiPointer {
  T *ptr;
  explicit NiPointer(T *p) : ptr(p) {}

private:
  NiPointer(const NiPointer &);
  NiPointer &operator=(const NiPointer &);

public:
  ~NiPointer() {
    if (ptr)
      ptr->handle.release();
  }
};
template <class T> struct BSPointerHandle {
  unsigned id;
};
bool BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(BSPointerHandle<Explosion> &, Explosion *&);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR> &, TESObjectREFR *&);
bool TESObjectREFR_GetRefPersists(TESObjectREFR *);
BSPointerHandle<TESObjectREFR> *TESObjectREFR_GetHandle(TESObjectREFR *,
                                              BSPointerHandle<TESObjectREFR> *);
void DeferredDeleter_Add_BSPointerHandle(const BSPointerHandle<TESObjectREFR> &);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
  void RemoveUnordered(unsigned index) {
    unsigned tail = size - index - 1;
    unsigned count = tail < 1u ? tail : 1u;
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
};
struct LockGuard {
  BSSpinLock *lock;
  LockGuard(BSSpinLock *l) : lock(l) { lock->Lock(); }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};
class Explosion::Manager {
public:
  struct TransientRefData {
    BSPointerHandle<TESObjectREFR> ref;
    float time;
  };
  unsigned singleton;
  BSSpinLock ManagerLock;
  BSTArray<BSPointerHandle<Explosion>> listData;
  BSTArray<TransientRefData> TransientRefA;
  void Update(float afSecondsElapsed);
};
// src: PC_PDB_2019 0x140faa160
void Explosion::Manager::Update(float afSecondsElapsed) {
  LockGuard guard(&ManagerLock);
  MemoryContext context(93);
  for (unsigned i = 0; i < listData.size; ++i) {
    Explosion *resolved = 0;
    BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(listData[i], resolved);
    NiPointer<Explosion> spref(resolved);
    if (spref.ptr) {
      if (!spref.ptr->IsDeleted())
        spref.ptr->methods->update(spref.ptr, afSecondsElapsed);
      if (spref.ptr->IsDeleted() && !TESObjectREFR_GetRefPersists(spref.ptr)) {
        BSPointerHandle<TESObjectREFR> handle;
        DeferredDeleter_Add_BSPointerHandle(*TESObjectREFR_GetHandle(spref.ptr, &handle));
        listData.RemoveUnordered(i--);
      }
    } else {
      listData.RemoveUnordered(i--);
    }
  }
  for (unsigned i = 0; i < TransientRefA.size; ++i) {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(TransientRefA[i].ref, resolved);
    NiPointer<TESObjectREFR> spref(resolved);
    bool remove = true;
    if (spref.ptr) {
      NiAVObject *scene;
      BSFadeNode *root;
      if (spref.ptr->methods->get3D(spref.ptr) &&
          (scene = spref.ptr->methods->get3D(spref.ptr))->testFlag(14) &&
          (root = scene->methods->asFadeNode(scene))) {
        TransientRefData &record = TransientRefA[i];
        if (TransientRefA[i].time < 0.0f) {
          if (!root->testFlag(15) && BSFadeNode_bFadeEnabled &&
              root->fCurrentFade < 1.0f) {
            spref.ptr->methods->set3D(spref.ptr, 0, true);
            if (!TESObjectREFR_GetRefPersists(spref.ptr)) {
              BSPointerHandle<TESObjectREFR> handle;
              DeferredDeleter_Add_BSPointerHandle(*TESObjectREFR_GetHandle(spref.ptr, &handle));
            }
          } else
            remove = false;
        } else {
          record.time -= afSecondsElapsed;
          if (TransientRefA[i].time < 0)
            root->eMultType = 9;
          remove = false;
        }
      } else if (spref.ptr->eModelState == 1)
        remove = false;
    }
    if (remove)
      TransientRefA.RemoveUnordered(i--);
  }
}
}   // namespace ns_Explosion_Manager_Update_float

// @f4 0x140faa520  game/ai/combat/Explosion.cpp:370
namespace ns_Explosion_Manager_SaveGame {
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};




template <class T> class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	NiPointer& operator=(NiPointer&& arOther)
	{
		if (this != &arOther)
		{
			T* pOld = m_pObject;
			m_pObject = arOther.m_pObject;
			arOther.m_pObject = 0;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};


template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSSaveGameBuffer
{
public:
	virtual ~BGSSaveGameBuffer();

	void SaveVariableSizedValue(unsigned int auiValue);
	void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

	void SaveData(float afValue)
	{
		const unsigned int uiNewPosition = iBufferPosition + sizeof(float);
		if (uiNewPosition > iBufferSize)
			ExpandBuffer(uiNewPosition);
		*(float*)(pBuffer + iBufferPosition) = afValue;
		iBufferPosition = uiNewPosition;
	}

protected:
	void ExpandBuffer(unsigned int auiNewSize);

public:
	char* pBuffer;
	unsigned int iBufferSize;
	unsigned int iBufferPosition;
};

class Explosion
{
public:
	class Manager
	{
	public:
		struct TransientRefData
		{
			BSPointerHandle<TESObjectREFR> hRef;
			float fTimer;
		};

		void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

		char pad00[0x4];
		BSSpinLock ManagerLock;
		BSTArray<BSPointerHandle<Explosion>, BSTArrayHeapAllocator> listData;
		BSTArray<TransientRefData, BSTArrayHeapAllocator> TransientRefA;
	};
};

// src: PC_PDB_2019 0x140faa520
void Explosion::Manager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
	BSTArray<TransientRefData, BSTArrayHeapAllocator>* pTransientRefs = &TransientRefA;
	const unsigned int uiCount = pTransientRefs ? TransientRefA.size : 0;
	apSaveGameBuffer->SaveVariableSizedValue(uiCount);
	for (unsigned int i = 0; i < uiCount; ++i)
	{
		TransientRefData& rData = (*pTransientRefs)[i];
		{
			NiPointer<TESObjectREFR> spRef;
			{
				NiPointer<TESObjectREFR> spTemp;
				BSPointerHandle<TESObjectREFR> hRef = rData.hRef;
				BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spTemp);
				spRef = static_cast<NiPointer<TESObjectREFR>&&>(spTemp);
			}
			apSaveGameBuffer->SaveFormID(spRef, 0);
		}
		apSaveGameBuffer->SaveData(rData.fTimer);
	}
}
}   // namespace ns_Explosion_Manager_SaveGame

// @f4 0x140faa6f0  game/ai/combat/Explosion.cpp:260
namespace ns_Explosion_Manager_RemoveAtChecked {
// addr: 0x140faa6f0
// src: public symbol Explosion::Manager::RemoveAtChecked, PC_PDB_2019 0x140faa6f0

extern __declspec(thread) uint32_t etMemContextS;

static inline void MoveNoThrow(BSTArrayBase* a, void* items, uint32_t d, uint32_t s, uint32_t c, uint32_t sz) throw()
{
    a->MoveItems(items, d, s, c, sz);
}

struct HandleSlot {
    uint32_t bits;
};
void BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy(HandleSlot* self) throw();

struct MemContext {
    uint32_t saved;
    MemContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~MemContext() throw() { etMemContextS = saved; }
};

struct Manager {
    void Explosion_Manager_RemoveAtChecked(uint32_t auiIndex);

    char pad00[4];
    BSSpinLock lock;
    char pad0c[4];
    HandleSlot* data;
    uint32_t capacity;
    uint32_t pad1c;
    BSTArrayBase arr;
};

void Manager::Explosion_Manager_RemoveAtChecked(uint32_t auiIndex)
{
    MemContext ctx(0x5d);
    BSAutoLock<BSSpinLock> guard(lock);
    BSPointerHandleManagerInterface_Explosion_HandleManager_Destroy(&data[auiIndex]);
    uint32_t size = arr.size;
    uint32_t n = 1;
    uint32_t remaining = size - auiIndex - 1;
    if (remaining < n)
        n = remaining;
    MoveNoThrow(&arr, data, auiIndex, size - n, n, 4);
    --arr.size;
}
}   // namespace ns_Explosion_Manager_RemoveAtChecked

// @f4 0x140fab970  game/ai/combat/Explosion.cpp:616
namespace ns_Explosion_SpawnExplosion {
class BGSExplosion;
class MagicItem;
class NiLight;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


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

extern __declspec(thread) unsigned int etMemContextS;
extern bool bExplosionFactoriesInitialized;
extern IExplosionFactory* pExplosionFactoriesA[2];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern Explosion::Manager* BSTSingletonSDMBase_pinstanceS_Explosion;

bool TESObjectREFR_CanBeMoved(TESObjectREFR* apRef);

struct AutoMemContext {
    unsigned int uiOldContext;
    AutoMemContext(unsigned int auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

static inline IExplosionFactory* GetExplosionFactory(unsigned char aucType) {
    if (!bExplosionFactoriesInitialized) {
        bExplosionFactoriesInitialized = true;
        memset(pExplosionFactoriesA, 0, sizeof(pExplosionFactoriesA));
    }
    return (aucType < 2) ? pExplosionFactoriesA[aucType] : NULL;
}

static inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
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

            if (arData.pExplodedRef && TESObjectREFR_CanBeMoved(arData.pExplodedRef))
                arData.pExplodedRef->AddChange(4);

            typedef void (__fastcall* InitializeFn)(Explosion*);
            (*reinterpret_cast<InitializeFn* const*>(pExplosion))[198](pExplosion);
            BSTSingletonSDMBase_pinstanceS_Explosion->Add(pExplosion);
        }
    }

    return pExplosion;
}
}   // namespace ns_Explosion_SpawnExplosion

// @f4 0x140fabc60  game/ai/combat/Explosion.cpp:688
namespace ns_Explosion_Initialize {
extern __declspec(thread) uint32_t etMemContextS;
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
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
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *);
class ExtraDataList {
  public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESBoundObject;
class TESDataHandler;
struct TESWorldSpace;
struct TESObjectCELL;
struct NiRefObject {
    virtual void destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
    void release() {
        long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
struct ReferenceMethods {
    void *pad[101];
    void (*SetActorCause)(TESObjectREFR *, ActorCause *);
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void ContainerItemExtra_dtor(void *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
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
        BSTArrayBase_dtor(this);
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
extern const INSTANCE_FILTER &INSTANCE_FILTER_operator_assign(INSTANCE_FILTER *self, const INSTANCE_FILTER &arSource);

struct ContainerItemExtra {
    char data[0x18];
    ~ContainerItemExtra() { ContainerItemExtra_dtor(this); }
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
    BGSPrimitive* addPrimitive;
    void *additionalData;
    struct ExtraOwner {
        ExtraDataList *ptr;
        ~ExtraOwner() {
            if (ptr)
                ptr->release();
        }
    } extra;
    INSTANCE_FILTER *instanceFilter;
    BGSObjectInstanceExtra* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};

class TESDataHandler {
  public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *, void *);
extern TESLeveledList *TESLeveledList_GetFormAsLeveledList(TESForm *apForm);
extern unsigned short Actor_GetLevel(Actor const *self);
extern void TESLeveledList_CalculateCurrentFormList(TESLeveledList *self, unsigned short asLevel, unsigned short asCount, void *arOutCont,
                          int aeAllBelowForce, bool abClampToPlayer, INSTANCE_FILTER *apInstanceFilter,
                          char const *apOverrideName);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void TESObjectREFR_SetWantsDelete(TESObjectREFR *self, bool abVal);
extern bool TES_IsCellLoaded(void *self, TESObjectCELL *apCell, bool abIgnorebuffered);
extern void Explosion_Manager_AddTransientRef(void *self, TESObjectREFR &arRef, float afDelay);
extern int BSModelDB_Request(char const *apNameText, void *arResult, void *arArgs, unsigned int auiPriority);
extern Actor *pPlayer_2;
extern void *tes_2;
extern void *BSTSingletonSDMBase_pinstanceS_Explosion;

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
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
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
extern ModelDBState *pSaveLoadGame;

class TESObjectREFR {
  public:
    ReferenceMethods *methods;
    char pad08[8];
    unsigned flags;
    char pad14[0xc];
    NiRefObject references;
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
    BSModelDB_Request(pData->model.GetModel(), &hExplosionDBHandle, &args, 0);
    if (pSaveLoadGame->Test(1))
        return;
    TESForm *pObject = pData->pPlacedObject;
    if (!pObject)
        return;
    TESLeveledList *list = TESLeveledList_GetFormAsLeveledList(pObject);
    INSTANCE_FILTER filter;
    if (list) {
        BSScrapArray<CALCED_OBJECT> calcobjA(0x10, 0x58);
        TESLeveledList_CalculateCurrentFormList(list, Actor_GetLevel(pPlayer_2), 1, &calcobjA, DEFAULT, true, &filter, 0);
        TESForm *pCalced;
        if (calcobjA.size && (pCalced = calcobjA[0].pForm))
            INSTANCE_FILTER_operator_assign(&filter, calcobjA[0].filter);
        else
            pCalced = 0;
        pObject = pCalced;
    }
    if (pObject) {
        TESObjectCELL *cell = pParentCell;
        TESWorldSpace *world = TESObjectREFR_GetWorldSpace(this);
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
        hCreatedRef = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(data);
        TESObjectREFR *spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hCreatedRef, &spref);
        struct { TESObjectREFR *p; } h = { spref };
        if (h.p) {
            h.p->flags |= 0x8000000;
            if (spActorCause)
                h.p->methods->SetActorCause(h.p, spActorCause);
            if (!pData->Test(9)) {
                TESObjectREFR_SetWantsDelete(h.p, true);
                if (TES_IsCellLoaded(tes_2, h.p->pParentCell, false) && pData->fAudioLifetime > 0.0f)
                    Explosion_Manager_AddTransientRef(BSTSingletonSDMBase_pinstanceS_Explosion, *h.p, pData->fAudioLifetime);
            }
            h.p->references.release();
        }
    }
}
}   // namespace ns_Explosion_Initialize

// @f4 0x140faca20  game/ai/combat/Explosion.cpp:2320
namespace ns_Explosion_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;


void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* dest, uint32_t size, uint32_t elementSize);
void BGSLoadGameBuffer_LoadData_NiPoint3A(BGSLoadGameBuffer* buffer, void* dest, uint32_t size);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* buffer, uint32_t* formID);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct ActorCause
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t iActorCauseID;
    long iRefCount;
};

ActorCause* ActorCause_GetActorCauseByID(uint32_t id);
void ActorCause_DecRefCount(ActorCause* object);

struct SharedPtr
{
    ActorCause* ptr;

    SharedPtr& operator=(ActorCause* object)
    {
        ActorCause* old = ptr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->iRefCount);
            }
            ptr = object;
            if (old) {
                ActorCause_DecRefCount(old);
            }
        }
        return *this;
    }
};



class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual void GetIsDualCasting();
    virtual void SetDualCasting();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    uint64_t hSounds_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pCurrentSpell;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
public:
    ExtraMagicCaster();
    virtual ~ExtraMagicCaster();
};

struct ObjectRefHandle
{
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    NonActorMagicCaster(TESObjectREFR* ref) : refr(ref) {}

    void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    void operator delete(void* object) { GetMemoryManager().Deallocate(object, false); }
    virtual ~NonActorMagicCaster();

    TESObjectREFR* refr;  // 60
    ObjectRefHandle blameActor;  // 68
};

struct Data
{
    uint64_t unk00;
    uint64_t unk08;

    void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(BGSLoadGameBuffer* buffer);
};

struct ContextScope
{
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


struct Explosion
{
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t Collector_m_hits_m_data;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t Collector_spLatentWorld;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t hExplosionDBHandle;
    uint32_t fAge;
    uint32_t f3dLifetime;
    uint32_t fAudioLifetime;
    uint32_t fBuildTime;
    uint32_t fInnerRadius;
    uint32_t fOuterRadius;
    uint32_t fImageSpaceRadius;
    uint32_t fDamageMult;
    uint64_t TargetList_m_item;
    uint64_t TargetList_m_pkNext;
    uint64_t unk558;
    uint64_t SoundHandleA_ExtendedBuffer_Core_Buffer;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    uint32_t hCreatedRef;
    uint32_t unk59C;
    SharedPtr spActorCause;
    NonActorMagicCaster* pCaster;
    Data WeaponSource;
    int32_t iFrameCount;
    uint32_t unk5C4;
    uint64_t unk5C8;
    NiPoint3A ClosestPoint;
    NiPoint3A ClosestPointNormal;
    uint32_t fCalculatedDamage;
    uint32_t fScale;
    uint32_t uiFlags;
};

void TESObjectREFR_LoadGame(Explosion* self, BGSLoadGameBuffer* buffer);

void Explosion_LoadGame(Explosion* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    ContextScope context(0x5d);
    TESObjectREFR_LoadGame(self, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fAge, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->f3dLifetime, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fInnerRadius, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fOuterRadius, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fImageSpaceRadius, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->uiFlags, 4, 4);
    self->uiFlags &= ~0x40u;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->iFrameCount, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fBuildTime, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fDamageMult, 4, 4);
    BGSLoadGameBuffer_LoadData_NiPoint3A(apLoadGameBuffer, &self->ClosestPoint, 0x10);
    BGSLoadGameBuffer_LoadData_NiPoint3A(apLoadGameBuffer, &self->ClosestPointNormal, 0x10);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fCalculatedDamage, 4, 4);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &self->hOwner);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &self->hExplodedRef);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &self->hCreatedRef);
    self->WeaponSource.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fScale, 4, 4);

    uint32_t iactorCauseID = 0xFFFFFFFF;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iactorCauseID, 4, 4);
    self->spActorCause = ActorCause_GetActorCauseByID(iactorCauseID);

    bool hasCaster = true;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasCaster, 1, 1);
    if (hasCaster) {
        if (!self->pCaster) {
            self->pCaster = new NonActorMagicCaster((TESObjectREFR*)self);
        }
        self->pCaster->LoadGame(apLoadGameBuffer);
    }

    if (self->iFrameCount > 0) {
        self->uiFlags |= 0xE;
    }
}
}   // namespace ns_Explosion_LoadGame

// @f4 0x140facf90  game/ai/combat/Explosion.cpp:1860
namespace ns_Explosion_GetDamage {
class ActorValueInfo {
public:
    uint8_t pad000[0x170];
    int32_t eType;   // +0x170
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    uint8_t pad008[0x50];
};

class Actor : public ActorBase, public ActorValueOwner {
};

class CombatFormulas {
public:
    static float GetDamageSkillMultiplier(const ActorValueOwner* owner, float skill);
};

// Instance data of a form; reference counted.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // +0x08
};

class Data : public TBO_InstanceData {
public:
    uint8_t pad010[0x110];
    ActorValueInfo* pSkill;   // +0x120
};


class TESObjectWEAP {
public:
    uint8_t pad000[0x198];
    Data WeaponData;   // +0x198
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pOld = pInstanceData;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    TESForm* pObject;                  // +0x00
    TBO_InstanceData* pInstanceData;   // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& other) : BGSObjectInstance(other) {}
    const ActorValueInfo* GetSkill() const
    {
        return pInstanceData ? ((const Data*)pInstanceData)->pSkill : ((T*)pObject)->WeaponData.pSkill;
    }
};

class BGSExplosion {
public:
    uint8_t pad000[0x120];
    float fDamage;   // +0x120
};

class Explosion {
public:
    float GetDamage();
    Actor* GetOwnerActor() const;

    uint8_t pad000[0xE0];
    BGSExplosion* pExplosion;         // +0x0E0
    uint8_t pad0E8[0x45C];
    float fDamageMult;                // +0x544
    uint8_t pad548[0x68];
    BGSObjectInstance WeaponSource;   // +0x5B0
    uint8_t pad5C0[0x30];
    float fDamage;                    // +0x5F0
};

float Explosion::GetDamage()
{
    if (fDamage >= 0.0f)
        return fDamage;
    {
        float damage = 0.0f;
        if (pExplosion)
            damage = pExplosion->fDamage;
        fDamage = damage * fDamageMult;
        TESForm* pWeapon;
        {
            BGSObjectInstance source(WeaponSource);
            pWeapon = source.pObject;
        }
        if (pWeapon) {
            Actor* pOwner = GetOwnerActor();
            if (pOwner) {
                BGSObjectInstanceT<TESObjectWEAP> weapon(WeaponSource);
                const ActorValueInfo* pSkill = weapon.GetSkill();
                if (pSkill && pSkill->eType == 2) {
                    fDamage *= CombatFormulas::GetDamageSkillMultiplier(pOwner, pOwner->GetActorValue(*pSkill));
                }
            }
        }
    }
    return fDamage;
}
}   // namespace ns_Explosion_GetDamage

// @f4 0x140fad140  game/ai/combat/Explosion.cpp:1327
namespace ns_Explosion_SetActorCause {
class ActorCause {
public:
    void IncRefCount() {
        _InterlockedIncrement(&iRefCount);
    }
    void DecRefCount();

    uint32_t hActor;
    NiPoint3 kOrigin;
    int32_t iActorCauseID;
    volatile long iRefCount;
};

template <class T>
struct BSTSmartPointerGamebryoRefCount {
    static void Increment(T* apPtr) {
        apPtr->IncRefCount();
    }
    static void Decrement(T* apPtr) {
        apPtr->DecRefCount();
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer() {
        if (pPtr)
            RefCountPolicy<T>::Decrement(pPtr);
    }

    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            if (pPtr)
                RefCountPolicy<T>::Decrement(pPtr);
            if (apPtr)
                RefCountPolicy<T>::Increment(apPtr);
            pPtr = apPtr;
        }
        return *this;
    }

    T* pPtr;
};

struct hknpClosestUniqueBodyIdHitCollector {
    uint64_t entries[130];
};

struct SoundHandleArrayData {
    uint64_t entries[6];
};

class NiLight;
class Explosion : public TESObjectREFR {
public:
    virtual void SetActorCause(ActorCause* apActorCause);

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
    void* targetListItem;
    void* targetListNext;
    SoundHandleArrayData SoundHandleA;
    NiLight* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    uint32_t hCreatedRef;
    BSTSmartPointer<ActorCause, BSTSmartPointerGamebryoRefCount> spActorCause;
};

static inline void AcquireRef(ActorCause* apCause)
{
    if (apCause)
        apCause->IncRefCount();
}

static inline void ReleaseRef(ActorCause* apCause)
{
    if (apCause)
        apCause->DecRefCount();
}

static inline void CompareAndSwap(
    BSTSmartPointer<ActorCause>& arDest,
    ActorCause* apExchange,
    BSTSmartPointer<ActorCause>& arResult)
{
    AcquireRef(apExchange);
    ActorCause* pOld = arDest.pPtr;
    AcquireRef(pOld);
    arResult = static_cast<ActorCause*>(
        _InterlockedCompareExchangePointer(reinterpret_cast<void**>(&arDest.pPtr), apExchange, pOld));
    if (arResult.pPtr == pOld && pOld != apExchange) {
        AcquireRef(apExchange);
        ReleaseRef(pOld);
    }
    ReleaseRef(pOld);
    ReleaseRef(apExchange);
}

// src: PC_PDB_2019 0x140fad140
void Explosion::SetActorCause(ActorCause* apActorCause)
{
    BSTSmartPointer<ActorCause> spResult;
    AcquireRef(apActorCause);
    CompareAndSwap(spActorCause, apActorCause, spResult);
    ReleaseRef(apActorCause);
}
}   // namespace ns_Explosion_SetActorCause

// @f4 0x140fad790  game/ai/combat/Explosion.cpp:1815
namespace ns_Explosion_AddTarget {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(void* apBase);

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&this->size);
}

// The game's main heap (only what this unit uses).
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);

    uint8_t aUnknown[0x480];
};

// The current thread's memory context, set for the lifetime of the object.
extern __declspec(thread) uint32_t etMemContextS;

class ScopedMemoryContext {
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { kHandle.uiHandle = 0; }

    Handle kHandle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESObjectREFR {
public:
    uint32_t QRefCount() const { return uiRefCount & 0x3ff; }

    uint8_t aUnknown[0x28];
    uint32_t uiRefCount;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class Explosion {
public:
    // One reference the explosion hits.
    class ExplosionTarget {
    public:
        ExplosionTarget() : uiFlags(0), fDistance(FLT_MAX) {}

        void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory);

        bool GetFlag1() const { return (uiFlags & 1) != 0; }
        bool GetFlag2() const { return ((uiFlags >> 1) & 1) != 0; }
        void SetFlag1(bool abValue) {
            if (abValue) {
                uiFlags |= 1;
            } else {
                uiFlags &= ~1;
            }
        }
        void SetFlag2(bool abValue) {
            if (abValue) {
                uiFlags |= 2;
            } else {
                uiFlags &= ~2;
            }
        }

        BSPointerHandle<TESObjectREFR> hRef;
        uint32_t uiFlags;
        float fDistance;
        BSTArray<void*> kLimbs;
    };

    ExplosionTarget* AddTarget(TESObjectREFR* apRef, bool abFlag1, bool abFlag2, float afDistance);

    uint8_t aUnknown[0x548];
    BSSimpleList<ExplosionTarget*> kTargets;
};

// A list node holding one target, with no successor yet.
struct ExplosionTargetNode : public BSSimpleList<Explosion::ExplosionTarget*> {
    ExplosionTargetNode(Explosion::ExplosionTarget* apItem) {
        m_item = apItem;
        m_pkNext = nullptr;
    }

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
};

inline BSSimpleList<Explosion::ExplosionTarget*>* InitNode(void* apMemory, Explosion::ExplosionTarget* apItem) {
    BSSimpleList<Explosion::ExplosionTarget*>* pNode = static_cast<BSSimpleList<Explosion::ExplosionTarget*>*>(apMemory);
    pNode->m_item = apItem;
    pNode->m_pkNext = nullptr;
    return pNode;
}

// Returns the target entry for the reference, adding one when the explosion has none yet.
// src: PC_PDB_2019 0x140fad790
Explosion::ExplosionTarget* Explosion::AddTarget(TESObjectREFR* apTargetRef, bool abWeakPoint, bool abMobile, float afHitFromExplosionSqrLen) {
    ScopedMemoryContext kContext(0x5d);
    BSSimpleList<ExplosionTarget*>* pList = &kTargets;
    BSSimpleList<ExplosionTarget*>* pNode = pList;
    BSPointerHandle<TESObjectREFR> hRef;
    if (apTargetRef && apTargetRef->QRefCount() == 0) {
        hRef.kHandle.uiHandle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle<TESObjectREFR> ahTargetRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apTargetRef);
        hRef = ahTargetRef;
    }
    for (; pNode; pNode = pNode->m_pkNext) {
        if (!pNode->m_pkNext && !pNode->m_item) {
            break;
        }
        ExplosionTarget* pTarget = pNode->m_item;
        if (pTarget && pTarget->hRef.kHandle.uiHandle == hRef.kHandle.uiHandle) {
            if (abWeakPoint && !pTarget->GetFlag1()) {
                pTarget->SetFlag1(true);
            }
            if (abMobile && !pTarget->GetFlag2()) {
                pTarget->SetFlag2(true);
            }
            if (!(afHitFromExplosionSqrLen >= pTarget->fDistance)) {
                pTarget->fDistance = afHitFromExplosionSqrLen;
            }
            return pTarget;
        }
    }
    ExplosionTarget* pTarget = new ExplosionTarget;
    pTarget->hRef = hRef;
    pTarget->SetFlag1(abWeakPoint);
    pTarget->SetFlag2(abMobile);
    pTarget->fDistance = afHitFromExplosionSqrLen;
    if (pList->m_item) {
        BSSimpleList<ExplosionTarget*>* pNewNode = new ExplosionTargetNode(pList->m_item);
        pNewNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNewNode;
        pList->m_item = pTarget;
    } else {
        pList->m_item = pTarget;
    }
    return pTarget;
}
}   // namespace ns_Explosion_AddTarget

// @f4 0x140fae220  game/ai/combat/Explosion.cpp:1452
#pragma push_macro("VSLOT")
namespace ns_Explosion_ApplyForces {
#define VSLOT(n) virtual void VirtualSlot##n();



// stand-in for hknpCollisionResult (0x60 bytes)
struct hknpCollisionResult
{
    uint8_t m_pad00[0x40];
    hknpBodyId m_hitBodyId;               // 40
    uint8_t m_pad44[0x4c - 0x44];
    uint32_t m_hitCollisionFilterInfo;    // 4C
    uint8_t m_pad50[0x60 - 0x50];
};

class hknpCollisionQueryCollector
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool hasHit() const;                          // +0x20
    virtual int getNumHits() const;                       // +0x28
    virtual const hknpCollisionResult* getHits() const;   // +0x30
};

class hknpClosestUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    uint8_t m_pad08[0x420 - 0x8];
};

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
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsBodyStaticOrKeyframed() const;

    NiAVObject* GetSceneObject() const { return m_pSceneObject; }

    uint8_t pad00[0x10];
    NiAVObject* m_pSceneObject;   // 10
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator!=(BSPointerHandle arRhs) const { return kHandle.iHandle != arRhs.kHandle.iHandle; }

    Handle kHandle;
};

class TESBoundObject : public TESForm
{
};

// stand-in for BGSExplosion
class BGSExplosion : public TESBoundObject
{
public:
    uint8_t pad020[0x134 - 0x20];
    unsigned int uiFlags;   // 134 (BGSExplosionData)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xe0 - 0xc0];
    TESBoundObject* pObjectReference;    // E0
    uint8_t pad0e8[0x110 - 0xe8];
};

enum ACTOR_CRITICAL_STAGE
{
    CS_NONE = 0,
    CS_GOO_START = 1
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad110[0x378 - 0x110];
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 378
};

class Explosion : public TESObjectREFR
{
public:
    void ApplyForces();

protected:
    void PushBody(bhkNPCollisionObject* apCollisionObject);

public:
    hknpClosestUniqueBodyIdHitCollector Collector;          // 110
    uint8_t pad530[0x594 - 0x530];
    BSPointerHandle<TESObjectREFR> hExplodedRef;            // 594
    uint8_t pad598[0x5f8 - 0x598];
    unsigned int uiFlags;                                   // 5F8
};

// src: PC_PDB_2019 0x140fae220
void Explosion::ApplyForces()
{
    bool bPushSourceRefOnly = (static_cast<BGSExplosion*>(pObjectReference)->uiFlags >> 5) & 1;
    hknpBSWorld* pWorld = pParentCell->GetHavokWorld()->pWorld;
    if (Collector.hasHit())
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        for (int i = 0; i < Collector.getNumHits(); ++i)
        {
            const hknpCollisionResult& kHit = Collector.getHits()[i];
            hknpBodyId kBodyId = kHit.m_hitBodyId;
            bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(pWorld, kBodyId);
            unsigned int uiLayer = kHit.m_hitCollisionFilterInfo & 0x7f;
            if (bPushSourceRefOnly || uiLayer == 0x20)
            {
                NiPointer<TESObjectREFR> spRef(TESObjectREFR::FindReferenceFor3D(pCollisionObject ? pCollisionObject->GetSceneObject() : 0));
                if (bPushSourceRefOnly && (!spRef || spRef->GetHandle() != hExplodedRef))
                    continue;
                if (spRef)
                {
                    TESForm* pActorForm = spRef->cFormType == 0x41 ? spRef.m_pObject : 0;
                    Actor* pActor = pActorForm ? static_cast<Actor*>(spRef.m_pObject) : 0;
                    if (pActor && pActor->eCriticalStage == CS_GOO_START)
                        continue;
                }
            }
            if (pCollisionObject && (!pCollisionObject->IsBodyStaticOrKeyframed() || uiLayer == 0x14) && uiLayer != 0x1e)
                PushBody(pCollisionObject);
        }
    }
    uiFlags |= 8;
}
}   // namespace ns_Explosion_ApplyForces
#pragma pop_macro("VSLOT")

// @f4 0x140fb0520  game/ai/combat/Explosion.cpp:745
namespace ns_Explosion_GetExplosionArtReady {
// src: PC_PDB_2019 0x140fb0520 (Explosion::GetExplosionArtReady, Game/AI/Combat/Explosion.cpp)
// True once the explosion has its 3D, or once its model entry has finished loading (the 3D is then loaded here).

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


namespace BSResource
{
    // src: PC_PDB_2019 (BSResource entry: the load state is in bits 28-30 of the control word)
    struct EntryBase
    {
        bool IsLoaded() const
        {
            uint32_t state = uiCtrl & 0x70000000;
            return state == 0x30000000 || state == 0x40000000;
        }

        char unk00[0xc];
        uint32_t uiCtrl;   // 0c
    };
}

// src: RTTI (TESObjectREFR); slots 134 (Load3D) and 140 (Get3D) from the vtable and the shared symbol map
class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual NiAVObject* Load3D(bool abBackgroundLoading) throw();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const throw();
};

// src: PC_PDB_2019 (Explosion)
class Explosion : public TESObjectREFR
{
public:
    bool GetExplosionArtReady();

    char unk008[0x520 - 0x8];
    BSResource::EntryBase* hExplosionDBHandle;   // 520
};

bool Explosion::GetExplosionArtReady()
{
    MemoryContextScope scope(0x5d);
    bool bReady = false;
    if (!hExplosionDBHandle || Get3D())
        bReady = true;
    else if (hExplosionDBHandle && hExplosionDBHandle->IsLoaded())
    {
        Load3D(false);
        bReady = true;
    }
    return bReady;
}
}   // namespace ns_Explosion_GetExplosionArtReady

// @f4 0x140fb05d0  game/ai/combat/Explosion.cpp:1705
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Explosion_PushBody {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMMask3, DirectX_g_XMInfinity, xmm_40a0000040a0000040a0000040a00000;
extern __m128 vHk2BSScaleSC_Explosion, vBS2HkScaleSC_Explosion;
extern float fBS2HkScaleSC_Explosion;
extern SettingT<INISettingCollection> fMaxLinearSpeedAfterExplosion;
extern SettingT<GameSettingCollection> fExplosionForceMultAngular, fExplosionForceMultLinear,
    fExplosionMaxImpulse, fExplosionSourceRefMult, fExplosionForceClutterUpBias;

static __forceinline __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// SIMD loads and stores require aligned point storage.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint operator-(const NiPoint3A& p) const { return _mm_sub_ps(_mm_load_ps(&x), p); }
};

static __forceinline AlignedPoint operator*(const AlignedPoint& point, float scale) {
    return _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(scale));
}

static __forceinline void Unitize(AlignedPoint& direction) {
    __m128 v = _mm_load_ps(&direction.x);
    __m128 square = dot3(v, v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    __m128 unit = _mm_div_ps(v, length);
    __m128 valid = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, valid);
    _mm_store_ps(&direction.x, _mm_and_ps(unit, finite));
}

static __forceinline hkVector4f PhysicsVector(const AlignedPoint& point) {
    hkVector4f v;
    v.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&point.x), vBS2HkScaleSC_Explosion), DirectX_g_XMMask3);
    return v;
}

class BGSExplosion {
  public:
    char components[0xd8];
    BGSExplosionData Data;
};
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);

class bhkRagdollPenetrationUtil : public BSIntrusiveRefCounted {
  public:
    virtual ~bhkRagdollPenetrationUtil();
    char state[0x3c];
    bool bAttemptToInitializeNextUpdate;
};
template <> class BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> {
  public:
    bhkRagdollPenetrationUtil* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        bhkRagdollPenetrationUtil* p = ptr;
        if (p && !p->DecRef())
            delete p;
    }
};

class hknpBSWorld;
class bhkNPCollisionObject {
  public:
    char objectState[0x10];
    NiAVObject* m_pkSceneObject;
    bool GetCenterOfMassInWorld(hkVector4f&) const;
    CFilter GetCollisionFilterInfo() const;
    float GetMass() const;
    bool ApplyLinearImpulse(const hkVector4f&);
    bool GetLinearVelocity(hkVector4f&) const;
    bool SetLinearVelocity(const hkVector4f&);
    hknpBodyId GetBodyId() const;
    bool ApplyAngularImpulse(const hkVector4f&);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Resolving a const handle leaves the input unchanged.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

namespace TESHavokUtilities {
float ScaleGameplayImpulseForce(float, CFilter, float, bool);
}
extern hknpBSWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject*);
namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}
extern bool Actor_GetRagdollPenetrationUtil(const Actor*,
                          BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>&);
namespace BSRandom {
float Float(float, float);
}
class Explosion : public TESObjectREFR {
  public:
    char explosionState[0x594 - 0x110];
    RefHandle hExplodedRef;

  protected:
    void PushBody(bhkNPCollisionObject*);
};

// src: PC_PDB_2019 0x140fb05d0
void Explosion::PushBody(bhkNPCollisionObject* apColObj) {
    if (!apColObj)
        return;
    float force = reinterpret_cast<BGSExplosion*>(data.pObjectReference)->Data.fForce;
    if (force > 0.0f) {
        hkVector4f tmp;
        apColObj->GetCenterOfMassInWorld(tmp);
        AlignedPoint rbLoc(_mm_mul_ps(_mm_load_ps(&tmp(0)), vHk2BSScaleSC_Explosion));
        AlignedPoint direction = rbLoc - data.Location;
        Unitize(direction);
        CFilter bodyFilter = apColObj->GetCollisionFilterInfo();
        unsigned layer = bodyFilter.uiFilter & 127;
        if (layer == 8 || layer == 32 || layer == 33)
            direction.z += fExplosionForceClutterUpBias.uValue.f;
        bool exploded = false;
        RefHandle handle = hExplodedRef;
        NiPointer<TESObjectREFR> spexpRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spexpRef);
        NiPointer<TESObjectREFR> bodyRef(TESObjectREFR_FindReferenceFor3D(apColObj->m_pkSceneObject));
        if (spexpRef && bodyRef && bodyRef == spexpRef) {
            force *= fExplosionSourceRefMult.uValue.f;
            exploded = true;
        }
        force = TESHavokUtilities::ScaleGameplayImpulseForce(force, bodyFilter, apColObj->GetMass(), true);
        if (!exploded && force >= fExplosionMaxImpulse.uValue.f)
            force = fExplosionMaxImpulse.uValue.f;
        AlignedPoint linImplNi = direction * force * fExplosionForceMultLinear.uValue.f;
        hkVector4f linImpl = PhysicsVector(linImplNi);
        apColObj->ApplyLinearImpulse(linImpl);
        hkVector4f linVel;
        apColObj->GetLinearVelocity(linVel);
        float maxSpeed = fMaxLinearSpeedAfterExplosion.uValue.f * fBS2HkScaleSC_Explosion;
        if (linVel.lengthSquared<3>().getReal() > maxSpeed * maxSpeed) {
            linVel.normalize<3>();
            linVel.m_quad = _mm_mul_ps(linVel.m_quad, _mm_set1_ps(maxSpeed));
            apColObj->SetLinearVelocity(linVel);
            if (bhkNPCollisionObject_GetWorld(apColObj)) {
                TESObjectREFR* ref =
                    TESHavokUtilities::FindBodyIdRef(*bhkNPCollisionObject_GetWorld(apColObj), apColObj->GetBodyId());
                if (ref) {
                    Actor* actor = ref->cFormType == 65 ? static_cast<Actor*>(ref) : 0;
                    BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>
                        spragdollPenUtil;
                    if (actor && Actor_GetRagdollPenetrationUtil(actor, spragdollPenUtil))
                        spragdollPenUtil.ptr->bAttemptToInitializeNextUpdate = true;
                }
            }
        }
        AlignedPoint kangularForce(
            NiPoint3(BSRandom::Float(-1, 1), BSRandom::Float(-1, 1), BSRandom::Float(-1, 1)));
        AlignedPoint angImplNi = kangularForce * force * fExplosionForceMultAngular.uValue.f;
        hkVector4f angImpl = PhysicsVector(angImplNi);
        hkSimdFloat32 maxAngular;
        maxAngular.m_real = xmm_40a0000040a0000040a0000040a00000;
        angImpl.setClampedToMaxLength(angImpl, maxAngular);
        apColObj->ApplyAngularImpulse(angImpl);
    }
}
}   // namespace ns_Explosion_PushBody
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fb0a60  game/ai/combat/Explosion.cpp:769
namespace ns_Explosion_CheckInit3D {
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

extern const __m128 DirectX_g_XMInfinity, DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A() {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A(const NiPoint3A &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
    NiPoint3A operator-(const NiPoint3A &p) const { return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x))); }
    float Length() const {
        __m128 sq = _mm_load_ps(&x);
        sq = _mm_mul_ps(sq, sq);
        __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
        sq = _mm_add_ss(sq, rest);
        rest = _mm_shuffle_ps(rest, rest, 0x55);
        sq = _mm_add_ss(sq, rest);
        sq = _mm_shuffle_ps(sq, sq, 0);
        __m128 len = _mm_sqrt_ps(sq);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(len, DirectX_g_XMInfinity), len));
    }
};

namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
    __m128 rows[4];
    static __forceinline RotationAxes aroundZ(float radians) {
        float sine, cosine;
        DirectX::XMScalarSinCos(&sine, &cosine, radians);
        __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
        RotationAxes a;
        a.rows[0] = x;
        a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX);
        a.rows[2] = DirectX_g_XMIdentityR2;
        a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
        return a;
    }
};
class NiMatrix3 {
  public:
    __m128 m_pEntry[3];
};


template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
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
    T *m_pObject;
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
  public:
    BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
class TESObjectREFR;
class Actor;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
  public:
    BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

extern unsigned int BSTArray_Add_ExtraDataObjects(void *self, ObjectRefHandle &amValue);

class BSFadeNode;
class NiAVObject;
template <class T, class Owner> class NiTFlags {
  public:
    T m_uFlags;
    bool GetBit(unsigned pos) const { return ((m_uFlags >> pos) & 1) != 0; }
    void SetBit(bool bVal, T uMask) {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
};
class NiAVObject {
  public:
    virtual ~NiAVObject();
    virtual void objectVf1(); virtual void objectVf2(); virtual void objectVf3(); virtual void objectVf4();
    virtual void objectVf5();
    virtual BSFadeNode *IsFadeNode();
    virtual void objectVf7(); virtual void objectVf8(); virtual void objectVf9(); virtual void objectVf10();
    virtual void objectVf11(); virtual void objectVf12(); virtual void objectVf13(); virtual void objectVf14();
    virtual void objectVf15(); virtual void objectVf16(); virtual void objectVf17(); virtual void objectVf18();
    virtual void objectVf19(); virtual void objectVf20(); virtual void objectVf21(); virtual void objectVf22();
    virtual void objectVf23(); virtual void objectVf24(); virtual void objectVf25(); virtual void objectVf26();
    virtual void objectVf27(); virtual void objectVf28(); virtual void objectVf29(); virtual void objectVf30();
    virtual void objectVf31(); virtual void objectVf32(); virtual void objectVf33(); virtual void objectVf34();
    virtual void objectVf35(); virtual void objectVf36(); virtual void objectVf37(); virtual void objectVf38();
    virtual void objectVf39(); virtual void objectVf40(); virtual void objectVf41(); virtual void objectVf42();
    virtual void objectVf43(); virtual void objectVf44();
    virtual void SetAppCulled(bool bAppCulled);
    char pad08[0x100];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    bool GetFlag(unsigned bit) const { return m_uFlags.GetBit(bit); }
};
class BSFadeNode : public NiAVObject {
  public:
    char pad110[0x1a0 - 0x110];
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fFadeDistance;
    int iFrameCounter;
    float fPreviousMaxA;
};

class TESBoundObject {};
class BGSExplosion : public TESBoundObject {};
extern int BGSExplosion_GetSoundLevelValue(const BGSExplosion *self); // BGSExplosion::GetSoundLevelValue
class TESObjectCELL {
  public:
    void AttachReference3D(TESObjectREFR *apRef, bool abOnTop, bool abQueueAttach);
    bool GetWaterHeight(const NiPoint3 &arPos, float &arHeight, ObjectRefHandle *aphOutWaterRef);
};
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
};
class ActorCause {
  public:
    ActorHandle hActor;
    ActorHandle GetActor() const { return hActor; }
};
class TESForm {
  public:
    virtual ~TESForm();
    virtual void formVf1(); virtual void formVf2(); virtual void formVf3(); virtual void formVf4();
    virtual void formVf5(); virtual void formVf6(); virtual void formVf7(); virtual void formVf8();
    virtual void formVf9(); virtual void formVf10(); virtual void formVf11(); virtual void formVf12();
    virtual void formVf13(); virtual void formVf14(); virtual void formVf15(); virtual void formVf16();
    virtual void formVf17(); virtual void formVf18(); virtual void formVf19(); virtual void formVf20();
    virtual void formVf21(); virtual void formVf22(); virtual void formVf23(); virtual void formVf24();
    virtual void formVf25(); virtual void formVf26(); virtual void formVf27(); virtual void formVf28();
    virtual void formVf29(); virtual void formVf30(); virtual void formVf31(); virtual void formVf32();
    virtual void formVf33(); virtual void formVf34(); virtual void formVf35(); virtual void formVf36();
    virtual void formVf37(); virtual void formVf38(); virtual void formVf39(); virtual void formVf40();
    virtual void formVf41(); virtual void formVf42(); virtual void formVf43(); virtual void formVf44();
    virtual void formVf45(); virtual void formVf46(); virtual void formVf47(); virtual void formVf48();
    virtual void formVf49(); virtual void formVf50(); virtual void formVf51(); virtual void formVf52();
    virtual void formVf53(); virtual void formVf54(); virtual void formVf55(); virtual void formVf56();
    virtual void formVf57(); virtual void formVf58(); virtual void formVf59(); virtual void formVf60();
    virtual void formVf61(); virtual void formVf62(); virtual void formVf63(); virtual void formVf64();
    virtual void formVf65(); virtual void formVf66(); virtual void formVf67(); virtual void formVf68();
    virtual void formVf69(); virtual void formVf70(); virtual void formVf71(); virtual void formVf72();
    virtual void formVf73(); virtual void formVf74(); virtual void formVf75(); virtual void formVf76();
    virtual void formVf77(); virtual void formVf78(); virtual void formVf79(); virtual void formVf80();
    virtual void formVf81(); virtual void formVf82(); virtual void formVf83(); virtual void formVf84();
    virtual void formVf85(); virtual void formVf86(); virtual void formVf87(); virtual void formVf88();
    virtual void formVf89(); virtual void formVf90(); virtual void formVf91(); virtual void formVf92();
    virtual void formVf93(); virtual void formVf94(); virtual void formVf95(); virtual void formVf96();
    virtual void formVf97(); virtual void formVf98(); virtual void formVf99(); virtual void formVf100();
    virtual void formVf101();
    virtual ActorCause *GetActorCause() const;
    virtual void formVf103(); virtual void formVf104(); virtual void formVf105(); virtual void formVf106();
    virtual void formVf107(); virtual void formVf108(); virtual void formVf109(); virtual void formVf110();
    virtual void formVf111(); virtual void formVf112(); virtual void formVf113(); virtual void formVf114();
    virtual void formVf115(); virtual void formVf116(); virtual void formVf117(); virtual void formVf118();
    virtual void formVf119(); virtual void formVf120(); virtual void formVf121(); virtual void formVf122();
    virtual void formVf123(); virtual void formVf124(); virtual void formVf125(); virtual void formVf126();
    virtual void formVf127(); virtual void formVf128(); virtual void formVf129(); virtual void formVf130();
    virtual void formVf131(); virtual void formVf132();
    virtual void InitHavok();
    virtual void formVf134(); virtual void formVf135(); virtual void formVf136(); virtual void formVf137();
    virtual void formVf138(); virtual void formVf139();
    virtual NiAVObject *Get3D() const;
    char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    ObjectRefHandle GetHandle();

    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padf0[0x110 - 0xf0];
};
class AIProcess {
  public:
    void SetActorsDetectionEvent(Actor *, const NiPoint3 &arLocation, int aiSoundLevel, TESObjectREFR *apRef);
};
class Actor : public TESObjectREFR {
  public:
    char pad110[0x300 - 0x110];
    AIProcess *pCurrentProcess;
};
class PlayerCamera {
  public:
    bool GetCameraPosition(NiPoint3 &arPosition, bool abAddPlayerPos);
};
class TESImageSpaceModifier {
  public:
    static TESImageSpaceModifier *GetExplosionInFace();
};
class ImageSpaceModifierInstanceForm {
  public:
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength,
                                                   NiAVObject *apTarget);
};
class CombatFormulas {
  public:
    static float CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance);
};
class BSTempEffectParticle {
  public:
    static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime, const char *apParticleFilename,
                                       const NiMatrix3 &aRotation, const NiPoint3 &aPosition, float afScale,
                                       unsigned int auiFlags, NiAVObject *apFollowObject);
};
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
  public:
    BGSObjectInstance(const BGSObjectInstance &);
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
  public:
    BGSObjectInstanceT(const BGSObjectInstanceT &rhs) : BGSObjectInstance(rhs) {}
};
namespace NVFlex {
void SpawnExplosion(TESObjectCELL *cell, BGSExplosion *expBase, BGSObjectInstanceT<TESObjectWEAP> weapInst,
                    const NiPoint3 &position, float radius, float bias, float lifetime);
}
float FindTimeForNoteKey(NiAVObject *pObject, const char *pcSequenceName, const char *pcKeyName);
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);

struct VATS {
    char pad00[0x40];
    unsigned eMode;
};
struct BGSSaveLoadManager {
    char pad000[0x360];
    unsigned uiFlags;
    bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TESObjectREFR *pPlayer_2;
extern BGSSaveLoadManager *pSaveLoadGame;
extern Setting fExplosionImageSpaceSwapPower, fCameraShakeExplosionDistMult, fExplosionSplashRadius, sExplosionSplashParticles, fExplosionForceClutterUpBias;
extern const char str_Hit[];
extern bool TESWaterSystem_bReflectExplosions_uValue_str;
extern BSTArrayBase TESWaterReflections_ExplosionsList;

class Explosion : public TESObjectREFR {
  public:
    bool TestExplosionUnderWater();
    void Init3D();
    void AttachLight();
    bool StartSounds();

  protected:
    bool GetExplosionArtReady();

  private:
    bool CheckInit3D();
    bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }

    char pad110[0x528 - 0x110];
    float fAge;
    float f3dLifetime;
    float fAudioLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    char pad540[0x594 - 0x540];
    ObjectRefHandle hExplodedRef;
    char pad598[0x5b0 - 0x598];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    char pad5c0[0x5f8 - 0x5c0];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140fb0a60
bool Explosion::CheckInit3D() {
    ScopedMemoryContext context(0x5d);
    if (!GetFlag(8))
        TestExplosionUnderWater();
    if (!GetExplosionArtReady())
        return false;
    bool bInit = GetFlag(6);
    {
        NiAVObject *p3D = Get3D();
        if (!bInit && p3D) {
            uiFlags |= 0x40;
            bInit = true;
            float fDistance;
            if (BSTSingletonSDMBase_pinstanceS_VATS->eMode != 0) {
                NiPoint3 cameraLoc;
                BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(cameraLoc, true);
                NiPoint3A offset;
                offset.x = cameraLoc.x - data.Location.x;
                offset.y = cameraLoc.y - data.Location.y;
                offset.z = cameraLoc.z - data.Location.z;
                fDistance = offset.Length();
            } else {
                fDistance = (pPlayer_2->data.Location - data.Location).Length();
            }
            float fPower = CombatFormulas::CalcExplosionPower(fInnerRadius, fOuterRadius, fDistance);
            if (fPower > fExplosionImageSpaceSwapPower.uValue.f && !GetFlag(4))
                ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetExplosionInFace(), 1.0f, 0);
            Init3D();
            if (fAge < f3dLifetime)
                AttachLight();
            InitHavok();
            p3D = Get3D();
            if (p3D && pParentCell) {
                p3D->SetAppCulled(fPower > fExplosionImageSpaceSwapPower.uValue.f && !GetFlag(4));
                pParentCell->AttachReference3D(this, false, true);
                if (p3D->GetFlag(14)) {
                    BSFadeNode *pFadeNode = p3D->IsFadeNode();
                    if (pFadeNode) {
                        pFadeNode->fPreviousMaxA = 1.0f;
                        pFadeNode->fCurrentDecalFade = 1.0f;
                        pFadeNode->fCurrentFade = 1.0f;
                        pFadeNode->m_uFlags.SetBit(true, 0x2000000000);
                    }
                }
            }
            fBuildTime = FindTimeForNoteKey(p3D, "SpecialIdle_AreaEffect", str_Hit);
            if (!pSaveLoadGame->GetFlag(1)) {
                ActorCause *pActorCause = GetActorCause();
                ActorSmartPointer spactorCause(pActorCause ? pActorCause->GetActor() : ActorHandle());
                if (spactorCause && spactorCause->pCurrentProcess) {
                    ObjectRefSmartPointer spexpRef(hExplodedRef);
                    AIProcess *pProcess = spactorCause->pCurrentProcess;
                    int iSoundLevel = BGSExplosion_GetSoundLevelValue(static_cast<BGSExplosion *>(data.pObjectReference));
                    pProcess->SetActorsDetectionEvent(spactorCause, data.Location, iSoundLevel, spexpRef);
                }
                if (StartSounds() && BSTSingletonSDMBase_pinstanceS_VATS->eMode == 0)
                    ShakeCamera(fCameraShakeExplosionDistMult.uValue.f * fOuterRadius, data.Location, 0.0f, 1.0f);
                if (pParentCell && GetFlag(5)) {
                    NiPoint3A splashLocation = data.Location;
                    pParentCell->GetWaterHeight(splashLocation, splashLocation.z, 0);
                    float fScale = fOuterRadius / fExplosionSplashRadius.uValue.f;
                    RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
                    NiMatrix3 rotation;
                    rotation.m_pEntry[0] = spin.rows[0];
                    rotation.m_pEntry[1] = spin.rows[1];
                    rotation.m_pEntry[2] = spin.rows[2];
                    BSTempEffectParticle::Spawn(pPlayer_2->pParentCell, 1.0f, sExplosionSplashParticles.uValue.str, rotation,
                                                splashLocation, fScale, 7, 0);
                }
                float fBias = fExplosionForceClutterUpBias.uValue.f;
                float fRadius = fOuterRadius;
                NVFlex::SpawnExplosion(pParentCell, static_cast<BGSExplosion *>(data.pObjectReference), WeaponSource,
                                       data.Location, fRadius, fBias, 0.0f);
            }
            if (TESWaterSystem_bReflectExplosions_uValue_str)
                BSTArray_Add_ExtraDataObjects(&TESWaterReflections_ExplosionsList, GetHandle());
        }
    }
    return bInit;
}
}   // namespace ns_Explosion_CheckInit3D

// @f4 0x140fb2ee0  game/ai/combat/Explosion.cpp:1408
namespace ns_Explosion_lambda_306420c5_operator_call {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long hkMonitorStream_m_instance; // monitor stream TLS slot
extern const float fHk2BSScaleSC_Explosion; // Havok to game length scale

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class NiNode;
class BGSBodyPartData;
class Explosion;
class hknpCollisionQueryDispatcherBase;

struct hknpShape
{
    char pad[0x14];
    float m_convexRadius;
};
struct hknpBody
{
    hkTransformf m_transform;
    unsigned m_pad40;
    unsigned m_flags;
    const hknpShape *m_shape;
};
class bhkNPCollisionObject;
class CFilter
{
  public:
    CFilter() : m_filter(0) {}
    CFilter(unsigned aFilter) : m_filter(aFilter) {}
    unsigned GetLayer() const { return m_filter & 0x7f; }
    bool GetNoCollide() const { return (m_filter >> 14) & 1; }
    unsigned m_filter;
};
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    void *m_userData;
};
class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape *shape, float maxDistance)
        : m_shape(shape), m_maxDistance(maxDistance), m_body(0)
    {
    }
    const hknpShape *m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    unsigned m_key;
    unsigned m_size;
};
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0.0f), m_shapeIsScaled(0), m_shapeScaleMode(0)
    {
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o, const hkTransformf *toWorld)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(toWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale), m_shapeScaleOffset(o.m_shapeScaleOffset)
    {
    }
    hkPadSpu<const void *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
        void clear()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    float getFraction() const { return m_fraction; }
};
class hknpCollisionQueryCollector
{
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
  public:
    hknpClosestHitCollector()
    {
        m_hints = 0;
        m_hit.m_queryType = 0;
        m_hit.m_hitResult = 0;
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.m_position.setZero();
        m_hit.m_normal.setZero();
        m_hit.m_fraction = 3.40282e38f;
        m_hit.m_queryBodyInfo.clear();
        m_hit.m_hitBodyInfo.clear();
        m_hasHit = false;
    }
    hknpCollisionResult m_hit;
    bool m_hasHit;
};
class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (m_flag == 0)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    hknpShapeTagCodec* m_pad8;
    hkReferencedObject *m_queryTriangle;
    hkReferencedObject *m_targetTriangle;
    int m_flag;
};

class hknpBSWorld
{
  public:
    char pad0[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
};
struct FilterSource
{
    char pad[0xc];
    unsigned m_info;
};
struct NiAVObject
{
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode *GetAsNiNode();
};
class bhkNPCollisionObject
{
  public:
    char pad[0x10];
    NiAVObject *m_sceneObject;
};
struct ExplodedLimb
{
    int m_limb;
    void *m_data;
    float m_dist;
};
struct ExplosionTarget;
class ActorValueInfo;
struct BGSBodyPart
{
    char pad[0x100];
    ActorValueInfo* m_data;
};

extern const hknpBody *bhkNPCollisionObject_GetBody(const bhkNPCollisionObject *self);
extern int Actor_GetDamageLocation(Actor *self, NiNode *apNode);
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *self);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *self, int aType);
extern void hknpCollisionQueryDispatcherBase_getClosestPoints(const hknpCollisionQueryDispatcherBase *self, hknpCollisionQueryContext *queryContext,
                          const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
extern void Explosion_AddLimbTarget(Explosion *self, ExplosionTarget *arTarget, const ExplodedLimb *arLimb);

class Explosion
{
  public:
    char pad[0x53c];
    float m_radius;
};

struct lambda_306420c5eee27fd4f6ba5b54c687ec85
{
    Actor *&pActor;
    const hknpShape *&pShape;
    FilterSource &filter;
    hknpBSWorld *&pWorld;
    const hkTransformf &xform;
    Explosion *pExplosion;
    ExplosionTarget *&pTarget;
    int operator()(bhkNPCollisionObject *apCollisionObject) const;
};

static __forceinline void getClosestPointsWithShapeInfo(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpShapeQueryInfo &tmpQ,
                                const hknpBody &body, const hknpShape &targetShape,
                                const hknpQueryFilterData &targetFilter, const hknpShapeQueryInfo &tmpT,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    monitor->timer("TtGetClosestPoints");
    hknpShapeQueryInfo queryInfo(tmpQ, &xform);
    queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
    hknpShapeQueryInfo targetInfo(tmpT, &body.m_transform);
    targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    float maxDistance = query.m_maxDistance;
    hkSimdFloat32 maxDist;
    maxDist.setFromFloat(maxDistance);
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
    hknpCollisionQueryDispatcherBase_getClosestPoints(ctx->m_dispatcher, ctx, query, queryInfo, &targetShape, targetFilter, targetInfo, queryToTarget,
                  false, collector);
    monitor->timer("Et");
}

static __forceinline void getClosestPoints(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpBody &body, hknpClosestHitCollector *collector)
{
    const hknpShape *targetShape = body.m_shape;
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    monitor->timer("TtGetClosestPoints");
    const hknpShape *queryShape = query.m_shape;
    hknpShapeQueryInfo tmpQ;
    tmpQ.m_shapeConvexRadius = queryShape->m_convexRadius;
    hknpQueryFilterData targetFilter;
    hknpShapeQueryInfo tmpT;
    getClosestPointsWithShapeInfo(ctx, query, xform, tmpQ, body, *targetShape, targetFilter, tmpT, collector);
    monitor->timer("Et");
}

// src: PC_PDB_2019 0x140fb2ee0
int lambda_306420c5eee27fd4f6ba5b54c687ec85::operator()(bhkNPCollisionObject *apCollisionObject) const
{
    const hknpBody *body = bhkNPCollisionObject_GetBody(apCollisionObject);
    if (body)
    {
        CFilter flags(body->m_flags);
        unsigned type = flags.GetLayer();
        if (type == 8 || type - 0x20 <= 1)
        {
            if (!flags.GetNoCollide())
            {
                NiNode *node = apCollisionObject->m_sceneObject ? apCollisionObject->m_sceneObject->GetAsNiNode() : 0;
                int limb = Actor_GetDamageLocation(pActor, node);
                BGSBodyPart *part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(Actor_GetBodyPartData(pActor), limb);
                if (part && part->m_data)
                {
                    hknpClosestHitCollector collector;
                    hknpCollisionQueryContext context;
                    hknpClosestPointsQuery localQuery(pShape, 0.0f);
                    localQuery.m_filterData.m_collisionFilterInfo = filter.m_info;
                    context.m_dispatcher = pWorld->m_collisionQueryDispatcher;
                    getClosestPoints(&context, localQuery, xform, *body, &collector);
                    if (collector.m_hasHit)
                    {
                        ExplodedLimb exploded;
                        Explosion *explosion = pExplosion;
                        exploded.m_limb = limb;
                        exploded.m_data = part->m_data;
                        exploded.m_dist = collector.m_hit.getFraction() * fHk2BSScaleSC_Explosion + explosion->m_radius;
                        Explosion_AddLimbTarget(explosion, pTarget, &exploded);
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_Explosion_lambda_306420c5_operator_call

// @f4 0x142ab4f00  game/ai/combat/Explosion.cpp:129
namespace ns_init_iExplosionDebug {
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
}   // namespace ns_init_iExplosionDebug

// @f4 0x142be86a0
// src: PC_PDB_2019 0x142ab4f00: iExplosionDebug. One definition, two functions: its dynamic initializer 0x142ab4f00 and its atexit
// destructor 0x142be86a0.
SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);

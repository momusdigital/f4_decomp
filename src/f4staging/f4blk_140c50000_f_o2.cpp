// src/f4staging/f4blk_140c50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140c5f0a0
namespace f4m_140c5f0a0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
};

extern uint32_t DAT_1438cce04;

Object* FUN_140c5ee30(Object* object, const Source* source);

Object* FUN_140c5f0a0(Object* object, const Source* source)
{
    if (source && (source->unknown028 & 0x3ff) == 0) {
        object->unknown000 = DAT_1438cce04;
        return object;
    }
    FUN_140c5ee30(object, source);
    return object;
}
}   // namespace f4m_140c5f0a0

// @f4 0x140c5f0e0
namespace f4m_140c5f0e0 {
// src: PC_PDB_2019 0x140c5f0e0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry DAT_1438cd030[];

// Owns the slot table DAT_1438cd030; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c5f0e0(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c5f0e0(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c5f0e0

// @f4 0x140c5f300
namespace f4m_140c5f300 {
// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Hazard;
class TESObjectREFR;
class Actor;

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x140c5f300 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class ActiveEffect;

// src: PC_PDB_2019 ReferenceEffectController
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

class NiNode;
class MagicItem;
class EffectItem;
class MagicTarget;
class TESBoundObject;
class ReferenceEffect;
template <class T>
class BSSimpleList;

// A counted pointer.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
    // src: PC_PDB_2019 MagicSystem::CastingSource
    enum CastingSource {
    };
}

// A magic effect active on a target.  src: PC_PDB_2019 ActiveEffect
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 ActiveEffect::ConditionStatus
    enum ConditionStatus {
    };

    virtual ~ActiveEffect();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    ConditionStatus eConditionStatus;
    uint16_t usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

class TESQuest;
class TESQuestTarget;

// The quest target closest to the player.  src: PC_PDB_2019 ClosestQuestTarget
class ClosestQuestTarget {
public:
    TESQuest* pQuest;
    TESQuestTarget* pTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrackingRef;
};

// A BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray
class Unknown140c5f300HazardArray {
public:
    // BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator>::SetSize.  src: f4decomp_symbols.json
    bool FUN_140c5f4c0(uint32_t auiSize);

    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >*>(allocator.data)[auiIndex];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An effect that guides the player toward a quest target past hazards.  src: PC_PDB_2019 GuideEffect
class GuideEffect : public ActiveEffect {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ClosestQuestTarget closestTarget;
    Unknown140c5f300HazardArray hazardsA;
};

// Reads the hazards to avoid (saves from version 52 on), then the active effect.  src: PC_PDB_2019 0x140c5f300
void GuideEffect::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 52) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        hazardsA.FUN_140c5f4c0(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(hazardsA[i]);
        }
    }
    ActiveEffect::LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140c5f300

// @f4 0x140c5f4c0
namespace f4m_140c5f4c0 {
struct Array_140c5f4c0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_140c5f4c0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_140c5f4c0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_140c5f4c0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_140c5f4c0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_140c5f4c0

// @f4 0x140c5f780
namespace f4m_140c5f780 {
class GuideEffect;

// src: RTTI (slot 5 of GuideEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c5f780(GuideEffect* object)
{
}
}   // namespace f4m_140c5f780

// @f4 0x140c5f790
namespace f4m_140c5f790 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140c5f790(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c5f790

// @f4 0x140c5f7b0
namespace f4m_140c5f7b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140c5f7b0(void **item);
};

bool HolderStub::FUN_140c5f7b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c5f7b0

// @f4 0x140c5f7f0
namespace f4m_140c5f7f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c5f7f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c5f7f0

// @f4 0x140c5f800
namespace f4m_140c5f800 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5f800(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5f800

// @f4 0x140c5f850
namespace f4m_140c5f850 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void FUN_14000e040(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char FUN_140c5f850(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        FUN_14000e040((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_140c5f850

// @f4 0x140c5f8b0
namespace f4m_140c5f8b0 {
struct Manager140c5f8b0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140c5f8b0* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void FUN_140006840(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140c5f8b0 {
    uint32_t id;

    bool FUN_140c5f8b0(void* const* object);
};

bool Visitor140c5f8b0::FUN_140c5f8b0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006840(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140c5f8b0

// @f4 0x140c5f930
namespace f4m_140c5f930 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5f930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5f930

// @f4 0x140c5f9b0
namespace f4m_140c5f9b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5f9b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5f9b0

// @f4 0x140c5fa40
namespace f4m_140c5fa40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c5fa40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c5fa40

// @f4 0x140c5fa60
namespace f4m_140c5fa60 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c5fa60(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c5fa60

// @f4 0x140c5fab0
namespace f4m_140c5fab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5fab0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5fab0

// @f4 0x140c5fb00
namespace f4m_140c5fb00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5fb00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5fb00

// @f4 0x140c5fb60
namespace f4m_140c5fb60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5fb60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5fb60

// @f4 0x140c5fbb0
namespace f4m_140c5fbb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c5fbb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c5fbb0

// @f4 0x140c5fc10
namespace f4m_140c5fc10 {
void FUN_140c8a820();
char* FUN_140c4eb80(char*);
extern char DAT_142d2f668[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c5fc10(char* arg0)
{
    FUN_140c8a820();
    *reinterpret_cast<char**>(arg0) = DAT_142d2f668;
    char* result2 = FUN_140c4eb80(arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x78));
    if (value3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((value3 + 0x1A));
        if (value4 == 0xC) {
            char* value5 = *reinterpret_cast<char**>((value3 + 0x20));
            *reinterpret_cast<char**>((arg0 + 0x98)) = value5;
        }
    }
    return arg0;
}
}   // namespace f4m_140c5fc10

// @f4 0x140c5fc70
namespace f4m_140c5fc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ImmunityEffect;

void FUN_140c4e550(ImmunityEffect* object);  // ImmunityEffect's destructor

// src: RTTI (slot 0 of ImmunityEffect's vtable, .?AVImmunityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ImmunityEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c5fc70

// @f4 0x140c5fcd0
namespace f4m_140c5fcd0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142d2f668[];
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall FUN_140c8a820(void* mem, void* a, void* b, void* c);
struct Setting_140c5fcd0* __fastcall FUN_140c4eb80(void* obj);
}

struct Form_140c5fcd0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[5];
    uint64_t f20;
};

struct Setting_140c5fcd0 {
    uint8_t pad00[0x78];
    Form_140c5fcd0* form;
};

struct AutoTag_140c5fcd0 {
    uint32_t prev;
    AutoTag_140c5fcd0(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~AutoTag_140c5fcd0() { DAT_146a8c9c0 = prev; }
};

struct Effect_140c5fcd0 {
    void* vtbl;
    uint8_t pad08[0x90];
    uint64_t f98;
};

// Allocates and initializes an active effect instance under guarded TLS tag 0x5c.
// src: PC_PDB_2019 0x140c5fcd0
void* CreateEffect_140c5fcd0(void* a, void* b, void* c) {
    AutoTag_140c5fcd0 guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Effect_140c5fcd0* obj = reinterpret_cast<Effect_140c5fcd0*>(FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, false));
    if (obj) {
        FUN_140c8a820(obj, a, b, c);
        obj->vtbl = DAT_142d2f668;
        Form_140c5fcd0* form = FUN_140c4eb80(obj)->form;
        if (form && form->formType == 0xc) {
            obj->f98 = form->f20;
        }
        return obj;
    }
    return 0;
}
}   // namespace f4m_140c5fcd0

// @f4 0x140c5fe30
namespace f4m_140c5fe30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c5fe30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c5fe30

// @f4 0x140c5fe80
namespace f4m_140c5fe80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c5fe80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c5fe80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c5fe80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c5fe80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c5fe80(void* context, Entry140c5fe80** item)
{
    EntryManager140c5fe80* manager = DAT_1458cd0a0;
    Entry140c5fe80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c5fe80

// @f4 0x140c5fed0
namespace f4m_140c5fed0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2f8a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c5fed0();
};
// Base class constructor.
void FUN_140c8a820(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c5fed0()
{
    FUN_140c8a820(this);
    vftable = DAT_142d2f8a8;
    return this;
}
}   // namespace f4m_140c5fed0

// @f4 0x140c5ff00
namespace f4m_140c5ff00 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2f8a8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c8a820(void* mem, void* a, void* b, void* c);
}

struct _140c5ff00_Tls {
    uint32_t prev;
    _140c5ff00_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c5ff00_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c5ff00_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c5ff00(void* a, void* b, void* c) {
    _140c5ff00_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c5ff00_Obj* obj = (_140c5ff00_Obj*)FUN_141b0efd0(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        FUN_140c8a820(obj, a, b, c);
        obj->vtbl = DAT_142d2f8a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c5ff00

// @f4 0x140c5ffc0
namespace f4m_140c5ffc0 {
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

namespace MagicSystem
{
    // src: PC_PDB_2019 0x14007b900
    float GetInvisibilityMaxRefraction();
    // src: PC_PDB_2019 0x14007b910
    float GetInvisibilityMinRefraction();
}

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);
    virtual void OnAdd(MagicTarget* apTarget);
    virtual void OnRemove();
    virtual TESObjectREFR* GetVisualsTarget() const;
    virtual void Update(float afDelta);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3& arLocation);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class ValueModifierEffect : public ActiveEffect
{
};

class InvisibilityEffect : public ValueModifierEffect
{
public:
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Actor virtual slots not yet declared in Actor.h: SetAlpha (slot 252, +0x7e0) and SetRefraction (slot 232, +0x740).
typedef void (*ActorSetAlphaFn)(Actor*, float);
typedef void (*ActorSetRefractionFn)(Actor*, bool, float);

// Q14: separate min/max inline helpers with !(afValue >= afMin) so the lower clamp keeps `comiss xmm7, xmm6; jae` under both /O2 and /O2 /fp:fast
static inline float ClampUpperFloat(float afValue, float afMax)
{
    return afValue > afMax ? afMax : afValue;
}

static inline float ClampLowerFloat(float afValue, float afMin)
{
    return !(afValue >= afMin) ? afMin : afValue;
}

// src: PC_PDB_2019 0x140c5ffc0
void InvisibilityEffect::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    (*(ActorSetAlphaFn**)pActor)[252](pActor, 1.0f);

    ActorValueInfo* pInvisibility = ActorValue::QInstance().pINVISIBILITY;
    float fInvisibility = static_cast<ActorValueOwner*>(pActor)->GetActorValue(*pInvisibility) * 0.01f;

    float fRefraction = 0.0f;
    // Q14: clamp inside the condition so the compiler threads the 1.0f branch past the > 0.0f test and places the upper check after the tail jump
    if ((fInvisibility = ClampUpperFloat(ClampLowerFloat(fInvisibility, 0.0f), 1.0f)) > 0.0f)
    {
        float fMaxRefraction = MagicSystem::GetInvisibilityMaxRefraction();
        float fMinRefraction = MagicSystem::GetInvisibilityMinRefraction();
        fRefraction = (fMaxRefraction - fMinRefraction) * (1.0f - fInvisibility) + fMinRefraction;
    }

    (*(ActorSetRefractionFn**)pActor)[232](pActor, true, fRefraction);
}
}   // namespace f4m_140c5ffc0

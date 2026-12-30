// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include "TESForm.h"
#include <windows.h>
#include <emmintrin.h>
#include <stddef.h>
#include "shared/ActorHandle.h"
#include "shared/ArrayCount.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/ChildLink.h"
#include "shared/Collector.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/ConstructedObject.h"
#include "shared/CountedList.h"
#include "shared/DispatchObject.h"
#include "shared/EntryFilter.h"
#include "shared/HandleOwner.h"
#include "shared/InstancePool.h"
#include "shared/KeyObject.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member38_Object.h"
#include "shared/Member40_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PoolState.h"
#include "shared/ReadWriteLock.h"
#include "shared/Registrant.h"
#include "shared/SortedRange.h"
#include "shared/FixedString.h"
#include "Actor.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstance.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorAction.h"
#include "TESObjectREFR.h"
#include "shared/Form.h"
#include "AIProcess.h"
#include "BaseFormComponent.h"
#include "shared/Less.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "fields/CombatAcquireObject.h"
#include "fields/CombatBehaviorThread.h"
#include "fields/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextAcquireObject.h"
#include "types/OpEquals.h"
#include "types/CombatBehavior.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/TBO_InstanceData.h"
#include "types/CombatAcquireObject.h"
#include "types/BGSInventoryItem.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadFormBuffer.h"
#include "AITimer.h"
#include "shared/CombatRange.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "BSIntrusiveRefCounted.h"
#include "types/CombatBehaviorAccessors.h"
#include "enums/BSContainer.h"

// @f4 0x1410cc4e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAcquire_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_3917b636_operator_call

// @f4 0x1410cc530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4b841932_operator_call

// @f4 0x1410cc760  game/ai/combat/CombatBehaviorAcquire.cpp:163
namespace ns_CombatAcquireObject_LoadGame {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* stream, void* object);
void BGSObjectInstance_LoadGame_BSPointerHandle(void* list, void* stream, const uint32_t& count);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t elementSize);

// src: reasoned
struct CombatAcquireObject
{
    void CombatAcquireObject_LoadGame(BGSLoadGameBuffer* stream);

    int32_t  hRef;      // 0x00
    uint32_t unk04;
    uint8_t  list[0x10]; // 0x08
    float    fRadius;      // 0x18
    float    point[3];   // 0x1C
    float    fAngle;      // 0x28
};

// Writes the record to the stream.
void CombatAcquireObject::CombatAcquireObject_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, this);
    BGSObjectInstance_LoadGame_BSPointerHandle(list, apLoadGameBuffer, hRef);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fRadius, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, point, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fAngle, 4, 4);
}
}   // namespace ns_CombatAcquireObject_LoadGame

// @f4 0x1410ccae0  game/ai/combat/CombatBehaviorAcquire.cpp:232
namespace ns_CombatBehaviorContextAcquireObject_Update {
class CombatBehaviorContextAcquireObject;
extern "C" bool CombatBehaviorContextAcquireObject_CheckObject(void* self, void* other);
extern "C" void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void* self);

extern "C" void CombatBehaviorContextAcquireObject_Update(CombatBehaviorContextAcquireObject* self)
{
    if (CombatBehaviorContextAcquireObject_CheckObject(self, self)) {
        if (CombatBehaviorContextAcquireObject_CheckObject(self, reinterpret_cast<uint8_t*>(self) + 0x30)) {
            return;
        }
    }
    CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(self);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_Update

// @f4 0x1410ccff0  game/ai/combat/CombatBehaviorAcquire.cpp:291
namespace ns_CombatBehaviorContextAcquireObject_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorContextAcquireObject;
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(void* self);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorContextAcquireObject_SaveGame(void* self, void* apSaveGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(p);
    CombatAcquireObject_SaveGame(p, apSaveGameBuffer);
    CombatAcquireObject_SaveGame(p + 0x30, apSaveGameBuffer);
    void* v = *reinterpret_cast<void**>(p + 0x60);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, v);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SaveGame

// @f4 0x1410cd040  game/ai/combat/CombatBehaviorAcquire.cpp:302
namespace ns_CombatBehaviorContextAcquireObject_LoadGame {
uint64_t CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject();
uint64_t CombatAcquireObject_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatBehaviorContextAcquireObject_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject();
    CombatAcquireObject_LoadGame(self, apLoadGameBuffer);
    CombatAcquireObject_LoadGame(self + 0x30, apLoadGameBuffer);
    const uint64_t callResult471 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    if (value521 == callResult471) {
        return callResult471;
    } else {
        if (!(callResult471 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult471)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x60) = callResult471;
        if (value521 == 0) {
            return callResult471;
        } else {
            const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
            if (atomicValue791 != 0) {
                return callResult471;
            } else {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value521);
                const uint64_t callResult881 = reinterpret_cast<NiRefObject*>(value521)->Invoke();
                return callResult881;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextAcquireObject_LoadGame

// @f4 0x1410cda70  game/ai/combat/CombatBehaviorAcquire.cpp:863
namespace ns_CombatBehaviorFindObject_SaveGame {
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAcquireObject;
class CombatBehaviorFindObject;
class BGSSaveGameBuffer {
    friend class CombatBehaviorFindObject;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class CombatAcquireObject {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatBehaviorFindObject {
public:
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
};

void CombatObjectT_Save_CombatObject(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1410cda70
void CombatBehaviorFindObject::SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    uint32_t v2;
    uint8_t *this_00;
    uint64_t v3;
    int64_t index;

    index = 0;
    if (self != (uint8_t *)0x0) {
        v2 = *(uint32_t *)(self + 0x10);
    }
    else {
        v2 = 0;
    }
    ((BGSSaveGameBuffer *)(a1))->SaveVariableSizedValue(v2);
    if (v2 != 0) {
        v3 = (uint64_t)v2;
        do {
            this_00 = (uint8_t *)(*(int64_t *)self + index);
            ((CombatAcquireObject *)(this_00))->SaveGame((BGSSaveGameBuffer *)(a1));
            ((CombatAcquireObject *)(this_00 + 0x30))->SaveGame((BGSSaveGameBuffer *)(a1));
            v1 = *(float *)(this_00 + 0x60);
            v2 = *(int *)(a1 + 0x14) + 4;
            if (v2 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)(a1))->ExpandBuffer(v2);
            }
            index = index + 0x68;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v2;
            v3 = v3 - 1;
        } while (v3 != 0);
    }
    CombatObjectT_Save_CombatObject(a1,*(uint8_t **)(self + 0x18));
    return;
}
}   // namespace ns_CombatBehaviorFindObject_SaveGame

// @f4 0x1410cdb40  game/ai/combat/CombatBehaviorAcquire.cpp:878
namespace ns_CombatBehaviorFindObject_LoadGame {
struct Path{virtual void Delete(unsigned);virtual void Release();long refs;};Path* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(struct Buffer*);
struct Buffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BSPointerHandle(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize_CombatBehaviorFindObject(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(Buffer*);};
struct Object{Array entries;Path* path;void CombatBehaviorFindObject_LoadGame(Buffer*);};
// src: PC_PDB_2019 0x1410cdb40
void Object::CombatBehaviorFindObject_LoadGame(Buffer* apLoadGameBuffer){unsigned count=apLoadGameBuffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize_CombatBehaviorFindObject(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame_BSPointerHandle(apLoadGameBuffer,&h);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.second.handle);unsigned h2=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame_BSPointerHandle(apLoadGameBuffer,&h2);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);++i;}while(--remaining);}Path* loaded=CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);Path* old=path;if(old!=loaded){if(loaded)_InterlockedIncrement(&loaded->refs);path=loaded;if(old&&!_InterlockedDecrement(&old->refs))old->Release();}}
}   // namespace ns_CombatBehaviorFindObject_LoadGame

// @f4 0x1410cfd20  game/ai/combat/CombatBehaviorAcquire.cpp:995
namespace ns_CombatBehaviorAcquireItem_SaveGame {
struct CombatBehaviorAcquireItem;


struct CombatBehaviorAcquireItem
{
	unsigned __int64 spPath;
	CombatAcquireObject Item;
	Member38_Object k38;
	Member40_Object k40;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireItem::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatAcquireObject_SaveGame(&Item, apSaveGameBuffer);
	AITimer_SaveGame(&k40, apSaveGameBuffer);
	AITimer_SaveGame(&k38, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireItem_SaveGame

// @f4 0x1410cfd70  game/ai/combat/CombatBehaviorAcquire.cpp:1007
namespace ns_CombatBehaviorAcquireItem_LoadGame {




// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};


// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
struct Unknown_RefHandle {
    uint32_t uiHandle;
};


// The object an actor goes to pick up.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_RefHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};


// The behavior context action base of an acquire behavior.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>)
class Unknown_ContextAction {
};

// A behavior that picks up an item.  src: PC_PDB_2019 CombatBehaviorAcquireItem
class CombatBehaviorAcquireItem : public Unknown_ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
};

// Reads the path, the item and both timers from a save game.  src: PC_PDB_2019 0x1410cfd70
void CombatBehaviorAcquireItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Item.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
    PickupTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireItem_LoadGame

// @f4 0x1410d0650  game/ai/combat/CombatBehaviorAcquire.cpp:1126
namespace ns_CombatBehaviorAcquireFurniture_SaveGame {
struct CombatBehaviorAcquireFurniture;

struct CombatBehaviorAcquireFurniture
{
	unsigned __int64 spPath;
	char pad08[0x8];
	Member10_Object k10;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireFurniture::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatAcquireObject_SaveGame(&k10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireFurniture_SaveGame

// @f4 0x1410d0690  game/ai/combat/CombatBehaviorAcquire.cpp:1136
namespace ns_CombatBehaviorAcquireFurniture_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void CombatAcquireObject_LoadGame(CombatAcquireObject* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +0x10, both set from one source by CombatBehaviorAcquireFurniture_LoadGame.
class CombatAimController;
struct CombatBehaviorAcquireFurniture
{
	NiPointer<NiRefObject> m_pointer;  // 00
	CombatAimController*                  spAimController;    // 08
	CombatAcquireObject               Furniture;   // 10

	void CombatBehaviorAcquireFurniture_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	CombatAcquireObject_LoadGame(&Furniture, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireFurniture_LoadGame

// @f4 0x1410d0710  game/ai/combat/CombatBehaviorAcquire.cpp:1164
namespace ns_CombatBehaviorUseTurret_Update {
// src: reasoned names for the portions of the object layouts used here.
template <unsigned Size>
struct UnmappedRegion {
    UnmappedRegion<Size / 2> first;
    UnmappedRegion<Size - Size / 2> second;
};

template <>
struct UnmappedRegion<1> {
    unsigned char storage;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result;
        result.z = z - other.z;
        result.y = y - other.y;
        result.x = x - other.x;
        return result;
    }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float GetZAngleFromVector() const;
};

struct CombatHeadingDirection {
    NiPoint3 kDirection;
    float fUnused0c;
};

class Actor;

struct ActorVirtuals {
    UnmappedRegion<0x638> precedingVirtuals;
    float (*GetHeading)(Actor* actor);
    UnmappedRegion<0x188> interveningVirtuals;
    void (*ExitFurniture)(Actor* actor);
};


class Actor {
public:
    ActorVirtuals* virtuals;
    UnmappedRegion<0x18> formData;
    BSHandleRefObject handleRef;
    UnmappedRegion<0xa0> referenceData;
    NiPoint3 position;

    float GetHeading() { return virtuals->GetHeading(this); }
    float GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction);
    void ExitFurniture() { virtuals->ExitFurniture(this); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}

    void Release() const {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : value(handle) {}
    operator bool() const { return value != 0; }
    uint32_t NativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};


template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern const NiPoint3 NiPoint3_ZERO;
extern float AITimer_fTimer;
extern const float DEG_1_CombatBehaviorAcquire;
extern SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold;
extern SettingT<GameSettingCollection> fCombatUseTurretUpdateTime;

template <class T>
struct CombatHandlePtrProxy {
    T* actor;
    BSPointerHandle<T> handle;

    CombatHandlePtrProxy(T* actor, BSPointerHandle<T> handle)
        : actor(actor), handle((actor ? BSUntypedPointerHandle_21_5_hNull : handle).NativeHandle()) {}
};

template <class T>
class CombatHandlePtr {
public:
    T* Resolve(const CombatHandlePtrProxy<T>& reference) {
        T* selectedActor = reference.actor;
        if (reference.handle) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(reference.handle, resolvedActor);
            selectedActor = resolvedActor.get();
        }
        actor = selectedActor;
        return selectedActor;
    }

    T* getResolvedActor() const { return resolvedActor.get(); }

    NiPointer<T> resolvedActor;
    T* volatile actor;
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

class CombatInventory {
public:
    UnmappedRegion<0x98> inventoryData;
    uint32_t itemCount;
};

class CombatController {
public:
    UnmappedRegion<0x40> controllerData;
    CombatInventory* inventory;
    CombatState* state;
    UnmappedRegion<0x18> targetingData;
    BSPointerHandle<Actor> attackerHandle;
    UnmappedRegion<0x10c> behaviorData;
    Actor* attacker;

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(attacker, attackerHandle);
    }

};

class CombatBehaviorController {
public:
    UnmappedRegion<0x68> behaviorData;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    UnmappedRegion<0x158> threadData;
    CombatBehaviorController* controller;

    CombatController* GetCombatController() const { return controller->combatController; }
    CombatState* GetCombatState() const { return GetCombatController()->state; }
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct ActionInput {
    struct Data {
        float value;

        explicit Data(float value) : value(value) {}
    };
};

class CombatAnimation {
public:
    enum ANIM {
        ANIM_EXIT_TURRET = 0x23
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data);
};

float GetAngleDelta(float angle, float heading);

inline float Actor::GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction) {
    direction.kDirection = target - position;
    return GetAngleDelta(direction.kDirection.GetZAngleFromVector(), GetHeading());
}

inline float AbsoluteAngle(float angle) {
    return angle < 0.0f ? -angle : angle;
}

class AITimer {
public:
    bool IsFinished() const { return AITimer_fTimer - startTime >= duration; }

    void Start(float interval) {
        startTime = AITimer_fTimer;
        duration = interval;
    }

private:
    float startTime;
    float duration;
};


class CombatBehaviorUseTurret : public CombatBehaviorAction {
public:
    void Update();

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410d0710
void CombatBehaviorUseTurret::Update() {
    if (!UpdateTimer.IsFinished()) {
        return;
    }

    const CombatHandlePtrProxy<Actor> attackerReference = CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> spattacker;
    Actor* attacker = spattacker.Resolve(attackerReference);
    Actor* ownedAttacker = spattacker.getResolvedActor();
    NiPoint3 targetLastSuspectedLocation = NiPoint3_ZERO;
    CombatHeadingDirection direction;

    if (!CombatBehaviorController_pCurrentThread->GetCombatState()->GetTargetLastSuspectedLocation(targetLastSuspectedLocation) ||
        AbsoluteAngle(attacker->GetHeadingAngleTo(targetLastSuspectedLocation, direction)) >
            fCombatUseTurretTargetAngleThreshold.uValue.f * DEG_1_CombatBehaviorAcquire ||
        CombatBehaviorController_pCurrentThread->GetCombatController()->inventory->itemCount > 0) {
        if (!CombatAnimation::Execute(attacker, CombatAnimation::ANIM_EXIT_TURRET, ActionInput::Data(0.0f))) {
            attacker->ExitFurniture();
        }
        CombatBehaviorController_pCurrentThread->Ascend();
    }

    UpdateTimer.Start(fCombatUseTurretUpdateTime.uValue.f);
    if (ownedAttacker) {
        ownedAttacker->handleRef.DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorUseTurret_Update

// @f4 0x1410d0970  game/ai/combat/CombatBehaviorAcquire.cpp:1228
namespace ns_CombatAcquireSearchDebugData_ctor {
struct TESObjectREFR
{
    const NiPoint3& GetPosition() const
    {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0xD0);
    }
};


extern long NiRefObject_ms_uiObjects;
extern NiPoint3 NiPoint3_ZERO;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};


template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct SearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// src: RTTI
class CombatAcquireSearchDebugData : public CombatObject
{
public:
    CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatRange& key);

    SearchArray searches;
    NiPoint3 searcherPosition;
    NiPoint3 targetPosition;
    CombatRange targetKey;
};

CombatAcquireSearchDebugData::CombatAcquireSearchDebugData(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget, const CombatRange& arAcquireRange)
{
    searches.Construct();
    searcherPosition = apAttacker ? apAttacker->GetPosition() : NiPoint3_ZERO;
    targetPosition = apTarget ? apTarget->GetPosition() : NiPoint3_ZERO;
    targetKey = arAcquireRange;
}
}   // namespace ns_CombatAcquireSearchDebugData_ctor

// @f4 0x1410d0a40  game/ai/combat/CombatBehaviorAcquire.cpp:1233
namespace ns_CombatAcquireSearchDebugData_dtor {
struct Member10
{
	char data[0x8];
};

struct CombatAcquireSearchDebugData
{
	void** pVtable;
	char pad08[0x8];
	Member10 ObjectDataArray;
};
extern void* CombatAcquireSearchDebugData_vftable[];
void BSTArray_dtor_CombatAcquireSearchDebugData(void* apThis);
void CombatObjectBase_dtor(CombatAcquireSearchDebugData* apThis);

void CombatAcquireSearchDebugData_dtor(CombatAcquireSearchDebugData* apThis)
{
	apThis->pVtable = CombatAcquireSearchDebugData_vftable;
	BSTArray_dtor_CombatAcquireSearchDebugData(&apThis->ObjectDataArray);
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatAcquireSearchDebugData_dtor

// @f4 0x1410d0a70  game/ai/combat/CombatBehaviorAcquire.cpp:1270
namespace ns_CombatAcquireSearchDebugData_SaveGame {




// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: PC_PDB_2019 (CombatAcquireObject)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (CombatAcquireSearchDebugData)
class CombatAcquireSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatAcquireSearchDebugData::ObjectData)
    struct ObjectData
    {
        enum RESULT
        {
        };

        CombatAcquireObject Object;         // 00 src: reasoned name
        CombatAcquireObject BestObject;     // 30 src: reasoned name
        float fScore;                       // 60 src: reasoned name
        RESULT eResult;                     // 64 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<ObjectData> ObjectDataArray;   // 10
    NiPoint3 AttackerLocation;              // 28
    NiPoint3 TargetLocation;                // 34
    CombatRange AcquireRange;               // 40
};

// src: PC_PDB_2019 0x1410d0a70
void CombatAcquireSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    const BSTArray<ObjectData>* objects = &ObjectDataArray;
    const uint32_t count = objects ? ObjectDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const ObjectData& data = (*objects)[i];
        data.Object.SaveGame(apSaveGameBuffer);
        data.BestObject.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(TargetLocation);
    AcquireRange.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatAcquireSearchDebugData_SaveGame

// @f4 0x1410d0c10  game/ai/combat/CombatBehaviorAcquire.cpp:1288
namespace ns_CombatAcquireSearchDebugData_LoadGame {
struct BGSLoadGameBuffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame_BSPointerHandle(BGSLoadGameBuffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize_CombatAcquireSearchDebugData(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(BGSLoadGameBuffer*);};
struct CombatAcquireSearchDebugData{void* vtable;unsigned long long unk08;Array entries;Vec attacker,target;Range range;void CombatObjectT_LoadGame_CombatObject(BGSLoadGameBuffer*);void CombatAcquireSearchDebugData_LoadGame(BGSLoadGameBuffer*);};
// src: PC_PDB_2019 0x1410d0c10
void CombatAcquireSearchDebugData::CombatAcquireSearchDebugData_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){CombatObjectT_LoadGame_CombatObject(apLoadGameBuffer);unsigned count=apLoadGameBuffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize_CombatAcquireSearchDebugData(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame_BSPointerHandle(apLoadGameBuffer,&h);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&data.second.handle);h=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame_BSPointerHandle(apLoadGameBuffer,&h);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&data.field64,4,4);++i;}while(--remaining);}apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&attacker,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&target,12,4);range.CombatRange_LoadGame(apLoadGameBuffer);}
}   // namespace ns_CombatAcquireSearchDebugData_LoadGame

// @f4 0x1410d0dc0  game/ai/combat/CombatBehaviorAcquire.cpp:1263
namespace ns_CombatAcquireSearchDebugData_GetObjectType {
extern uint32_t CombatAcquireSearchDebugData_GetClassType_local_static_guard, CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatAcquireSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetObjectType() {
    if (!(CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAcquireSearchDebugData);
    }
    return CombatAcquireSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatAcquireSearchDebugData_GetObjectType

// @f4 0x1410d0e40  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorAcquire_lambda_9b620738_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAcquire_lambda_9b620738_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_9b620738_operator_call

// @f4 0x1410d0eb0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_8e0b3fbf_operator_call

// @f4 0x1410d0f20  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorAcquire_lambda_a7480feb_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorAcquire_lambda_a7480feb_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_a7480feb_operator_call

// @f4 0x1410d0f90  game/ai/AIProcess.h:1380
namespace ns_CombatBehaviorAcquire_lambda_54e2f1ec_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorAcquire_lambda_54e2f1ec_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_54e2f1ec_operator_call

// @f4 0x1410d0fc0  game/ai/AIProcess.h:1395
namespace ns_CombatBehaviorAcquire_lambda_0c94fe23_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* object);

// Releases the object held by the handle and reports success.
uint32_t CombatBehaviorAcquire_lambda_0c94fe23_operator_call(void** handle)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*handle);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_0c94fe23_operator_call

// @f4 0x1410d22b0  game/ai/combat/CombatBehaviorAcquire.cpp:541
namespace ns_GetTurretWeapon {
extern "C" void BGSObjectInstance_ctor_TESForm(void* self, void* arg, uint32_t flags);

extern "C" void* GetTurretWeapon(void* self, void* apTurret)
{
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apTurret) + 0xE0);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0x180);
    if (target == nullptr || *(reinterpret_cast<uint8_t*>(target) + 0x1A) != 0x2B) {
        target = nullptr;
    }
    BGSObjectInstance_ctor_TESForm(self, target, 0);
    return self;
}
}   // namespace ns_GetTurretWeapon

// @f4 0x1410d2480  game/ai/combat/CombatBehaviorAcquire.cpp:1086
namespace ns_CombatBehaviorAcquire_lambda_8f0b60fd_operator_call {
extern "C" bool PowerArmor_IsPowerArmorBattery(void* self);

extern "C" uint32_t CombatBehaviorAcquire_lambda_8f0b60fd_operator_call(void** self, void** arInventoryItem)
{
    void* key = *arInventoryItem;
    bool found = PowerArmor_IsPowerArmorBattery(key);
    void* value = found ? *arInventoryItem : nullptr;
    void** slot = static_cast<void**>(*self);
    *slot = value;
    return *static_cast<void**>(*self) == nullptr ? 1U : 0U;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_8f0b60fd_operator_call

// @f4 0x1410d24e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAcquire_lambda_bfa4880d_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorAcquire_lambda_bfa4880d_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bfa4880d_operator_call

// @f4 0x1410d2560  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAcquire_lambda_b374c293_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_b374c293_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_b374c293_operator_call

// @f4 0x1410d25e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorAcquire_lambda_42959f1a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorAcquire_lambda_42959f1a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_42959f1a_operator_call

// @f4 0x1410d2670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorAcquire_lambda_4e82dc08_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_operator_call

// @f4 0x1410d2690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_4e82dc08_helper_func_cdecl

// @f4 0x1410d26e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_b1b0eda0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_b1b0eda0_operator_call

// @f4 0x1410d2730  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_b1b0eda0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1410d27b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_operator_call

// @f4 0x1410d2800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_bb0e0f4f_helper_func_cdecl

// @f4 0x1410d2880  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorAcquire_lambda_1a534f6c_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorAcquire_lambda_1a534f6c_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_1a534f6c_operator_call

// @f4 0x1410d28c0  game/ai/AIProcess.h:1453
namespace ns_CombatBehaviorAcquire_lambda_b26707be_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorAcquire_lambda_b26707be_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_b26707be_operator_call

// @f4 0x1410d2a00  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_CombatBehaviorAcquire_lambda_3305ca87_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    void* m0;
};

unsigned char PowerArmor_IsPowerArmorBattery(__int64);

int CombatBehaviorAcquire_lambda_3305ca87_operator_call(Object* apArg1, Object2* apContObj)
{
    uint32_t result = 1;
    if (apContObj != 0)
    {
        Object3* slot = apArg1->m0;
        void* form = apContObj->m8;
        uint32_t count = (uint32_t)apContObj->m0;
        slot->m0 = form;
        Object4* node = slot->m8;
        if (node != 0)
        {
            if (count < result)
                count = result;
            node->m20 = count;
        }
        Object3* value = apArg1->m0;
        Object5* value4 = apArg1->m8;
        void* chosen;
        if (PowerArmor_IsPowerArmorBattery((__int64)value->m0) != 0)
        {
            chosen = value->m0;
        }
        else
        {
            chosen = 0;
        }
        value4->m0->m0 = chosen;
        result = (value4->m0->m0 == 0);
    }
    return result;
}
}   // namespace ns_CombatBehaviorAcquire_lambda_3305ca87_operator_call

// @f4 0x1410d2ab0  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorAcquire_lambda_ee113a09_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CombatBehaviorAcquire_lambda_ee113a09_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatBehaviorAcquire_lambda_ee113a09_operator_call

// @f4 0x1410d2b20  game/ai/combat/CombatBehaviorExpression.h:67
namespace ns_CombatBehaviorExpression_operator_eq_CombatBehaviorContextAcquireObject {
// src: PC_PDB_2019 0x1410d2b20 (Game/AI/Combat/CombatBehaviorAcquire.cpp)

class __single_inheritance CombatBehaviorContextAcquireObject;

struct OpEquals;

// An expression that calls a member function of the context.
template <class Context, class Func>
class CombatBehaviorMemberFunc {
public:
    Func m_func;
};

// lhs <Op> value, with the value kept in its own 8-byte slot.
template <class Lhs, class Value, class Op>
class CombatBehaviorBinaryExpression {
public:
    struct Operand {
        union {
            Value value;
            uint64_t storage;
        };

        Operand(const Value& v) { value = v; }
    };

    CombatBehaviorBinaryExpression(Lhs lhs, const Value& value) : m_lhs(lhs), m_value(value) {}

    Lhs m_lhs;
    Operand m_value;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T& expr) : m_expr(expr) {}

    template <class Value>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > operator==(const Value& arValue1);

    T m_expr;
};

template <class T>
template <class Value>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > CombatBehaviorExpression<T>::operator==(const Value& arValue1)
{
    return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> >(
        CombatBehaviorBinaryExpression<T, Value, OpEquals>(m_expr, arValue1));
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> AcquireObjectFunc;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<AcquireObjectFunc, bool, OpEquals> >
CombatBehaviorExpression<AcquireObjectFunc>::operator==<bool>(const bool& arValue1);
}   // namespace ns_CombatBehaviorExpression_operator_eq_CombatBehaviorContextAcquireObject

// @f4 0x1410d2b50  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry* pEntries;
        Entry kEntries[1];
    };
    Entry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef {
    Stack* pStack;
    unsigned int uiIndex;
};

struct Thread {
    char pad000[0x128];
    StackRef kCurrent;
};

extern __declspec(thread) Thread* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorContextAcquireObject {
    bool Get();
};

struct Expr {
    bool (CombatBehaviorContextAcquireObject::*fn)();
    bool value;
    unsigned int CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const;
};

unsigned int Expr::CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const
{
    Thread* pThread = CombatBehaviorController_pCurrentThread;
    StackRef kRef = pThread->kCurrent;
    CombatBehaviorContextAcquireObject* pObj = (CombatBehaviorContextAcquireObject*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject

// @f4 0x1410d2bb0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry* pEntries;
        Entry kEntries[1];
    };
    Entry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef {
    Stack* pStack;
    unsigned int uiIndex;
};

struct Thread {
    char pad000[0x128];
    StackRef kCurrent;
};

extern __declspec(thread) Thread* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorContextAcquireObject {
    bool Get();
};

struct Expr {
    bool (CombatBehaviorContextAcquireObject::*fn)();
    bool value;
    unsigned int CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const;
};

unsigned int Expr::CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject() const
{
    Thread* pThread = CombatBehaviorController_pCurrentThread;
    StackRef kRef = pThread->kCurrent;
    CombatBehaviorContextAcquireObject* pObj = (CombatBehaviorContextAcquireObject*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextAcquireObject

// @f4 0x1410d2e80  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatAcquireObject_CombatAcquireObject {
struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    ObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
    uint32_t eType;
    BGSObjectInstance kObject;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

class CombatBehaviorContextAcquireObject
{
public:
    const CombatAcquireObject& GetAcquireObject() const;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2e80
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>::operator CombatAcquireObject() const;
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatAcquireObject_CombatAcquireObject

// @f4 0x1410d2f20  game/ai/combat/CombatBehaviorExpression.h:63
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorExpression_operator_cast_bool_bool_AIProcess(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}

// @f4 0x1410d2f90  game/ai/combat/CombatBehaviorExpression.h:144
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorMemberFunc_operator_cast_bool_bool_AIProcess(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}

// @f4 0x1410d3050  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1410d3050


// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x1410d3050
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR>, float>(BSPointerHandle<TESObjectREFR> aP0, float aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPointerHandle<TESObjectREFR>, float>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR>, float>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d30d0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_CombatBehaviorFindObject {
struct TBO_InstanceData {
    virtual void unk00(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct CopyPart {
    uint64_t unk00;
    TBO_InstanceData* owner;
};

struct Element {
    uint32_t unk00;
    CopyPart part;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
};

struct Owner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(CopyPart* destination, const CopyPart* source);

void BSTArray_ConstructItems_CombatBehaviorFindObject(Owner* owner, uint32_t index, uint32_t flag,
                   const Element& first, const Element& second,
                   float factor);

static inline void ReleaseOwner(TBO_InstanceData* owner)
{
    if (owner && _InterlockedDecrement(&owner->uiRefCount) == 0)
        owner->unk00(1);
}

uint32_t BSTArray_Add_CombatBehaviorFindObject(Owner* array, Element* aP0,
                       Element* aP1, float aP2)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x68);

    if (index != -1)
    {
        Element secondCopy;
        secondCopy.unk00 = aP1->unk00;
        BGSObjectInstance_ctor(&secondCopy.part, &aP1->part);
        secondCopy.unk18 = aP1->unk18;
        secondCopy.unk1c = aP1->unk1c;
        secondCopy.unk20 = aP1->unk20;
        secondCopy.unk24 = aP1->unk24;
        secondCopy.unk28 = aP1->unk28;

        Element firstCopy;
        firstCopy.unk00 = aP0->unk00;
        BGSObjectInstance_ctor(&firstCopy.part, &aP0->part);
        firstCopy.unk18 = aP0->unk18;
        firstCopy.unk1c = aP0->unk1c;
        firstCopy.unk20 = aP0->unk20;
        firstCopy.unk24 = aP0->unk24;
        firstCopy.unk28 = aP0->unk28;

        BSTArray_ConstructItems_CombatBehaviorFindObject(array, index, 1, firstCopy, secondCopy, aP2);
    }

    ReleaseOwner(aP0->part.owner);
    ReleaseOwner(aP1->part.owner);
    return index;
}
}   // namespace ns_BSTArray_Add_CombatBehaviorFindObject

// @f4 0x1410d3300  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextAcquireObject {
// Fixed-size interned string used by the engine.  src: RTTI (??0BSFixedString@@QEAA@PEBD@Z)
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
};

// Conditional node produced by CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject; the debug name is stored at offset 8.
// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode...)
struct CombatBehaviorTreeConditionalNode {
    void* vtable;
    BSFixedString name;
};

// Engine helper that formats a buffer with a printf-style format string.  src: symbol ?FormatTextBuffer@@YAHPEAD_KPEBDZZ
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

void* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(void* object, bool flag);
void BSFixedString_operator_assign_2(BSFixedString* destination, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* str);
void CombatBehaviorTreeNode_AddChild(void* node, void* argument);
void CombatBehaviorTree_AddNode(void* owner, const char* text, void* argument);

// CombatBehaviorTreeConditionalNode::Describe - builds the debug label for a conditional
// node and stores it on the node.  src: conditional-node RTTI and the "ConditionalNode - %s"
// string literal in the executable.
void* CombatBehaviorTreeConditionalNode__Describe(void* owner, const char* apName, void* arCondition, void* apNode)
{
    void* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(arCondition, false);

    char pname[260];
    FormatTextBuffer(pname, sizeof(pname), "ConditionalNode - %s", apName);

    auto* typedNode = reinterpret_cast<CombatBehaviorTreeConditionalNode*>(node);
#ifdef __clang__
    BSFixedString name(pname);
    BSFixedString_operator_assign_2(&typedNode->name, name);

    BSFixedString_dtor(&name);
#else
    BSFixedString_operator_assign_2(&typedNode->name, BSFixedString(pname));

    // The temporary string built above is released; it occupies the slot just past the label.
    BSFixedString_dtor(reinterpret_cast<BSFixedString*>(pname + 0x120));
#endif

    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(owner, apName, apNode);
    return owner;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorContextAcquireObject

// @f4 0x1410d33b0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextAcquireObject(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}

// @f4 0x1410d34d0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture {
// class key unknown (no RTTI)
class CombatBehaviorAcquireFurniture {
public:
    // CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireFurniture* CombatBehaviorAcquireFurniture_ctor();

    uint8_t data[0x40];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireFurniture) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireFurniture* object = reinterpret_cast<CombatBehaviorAcquireFurniture*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireFurniture_ctor();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture

// @f4 0x1410d3610  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem {
// class key unknown (no RTTI)
class CombatBehaviorAcquireItem {
public:
    // CombatBehaviorAcquireItem::CombatBehaviorAcquireItem  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireItem* CombatBehaviorAcquireItem_ctor();

    uint8_t data[0x48];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireItem) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireItem* object = reinterpret_cast<CombatBehaviorAcquireItem*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireItem_ctor();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem

// @f4 0x1410d3760  game/ai/combat/CombatBehaviorStack.inl:113
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS {
struct CombatBehaviorStack;
struct Arg1;
struct Arg3;
struct Blob3;
struct Arg4;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4);
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);
void CombatBehaviorAcquireResource_ctor_BSFixedString(Blob3*, unsigned __int64, unsigned int, unsigned int);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource(unsigned __int64 arData1, Arg3* arData2, Arg4* arData3)
{
	unsigned int v0 = this->uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob3* v2 = (Blob3*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorAcquireResource_ctor_BSFixedString(v2, arData1, arData2->u0, arData3->u0);
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS

// @f4 0x1410d3850  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindObject {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorFindObject(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    BSTArrayHeapAllocator_ctor((static_cast<uint64_t>(value3) + value7));
    BSTArrayBase_ctor((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindObject

// @f4 0x1410d38c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath {
// class key unknown (no RTTI)
class CombatBehaviorFollowPath {
public:
    // CombatBehaviorFollowPath::CombatBehaviorFollowPath  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* CombatBehaviorFollowPath_ctor_CombatBehaviorMisc();

    uint8_t data[0x8];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFollowPath) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorFollowPath* object = reinterpret_cast<CombatBehaviorFollowPath*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorFollowPath_ctor_CombatBehaviorMisc();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFollowPath

// @f4 0x1410d39b0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_float {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct AITimer {
    AITimer() : time(-FLT_MAX) {}

    float time;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat(float delay) : flags(3), delay(delay) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t flags;
    float delay;
    AITimer startTime;
    AITimer endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_float

// @f4 0x1410d3a30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUseTurret {
struct CombatBehaviorStack;
struct FloatPairHandle
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    FloatPairHandle CombatBehaviorStack_Allocate_CombatBehaviorUseTurret();
};

struct FloatPair
{
    float first;
    float second;

    FloatPair(float firstValue, float secondValue)
        : first(firstValue), second(secondValue) {}
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t requiredCapacity);

FloatPairHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorUseTurret()
{
    const uint32_t newSize = uiSize + sizeof(FloatPair);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = uiSize;
    FloatPairHandle handle = { this, offset };
    uiSize = newSize;
    new (pBuffer + offset) FloatPair(-FLT_MAX, -FLT_MAX);
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUseTurret

// @f4 0x1410d3a90  game/ai/combat/CombatBehaviorExpression.h:22
namespace ns_OpEquals_Apply_CombatBehaviorContextAcquireObject {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpEquals {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x1410d3a90
template<>
bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool >(const CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>& arValue1, const bool& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*arValue1.Function)() == arValue2;
}
}   // namespace ns_OpEquals_Apply_CombatBehaviorContextAcquireObject

// @f4 0x1410d3af0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_CombatBehaviorFindObject {

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        bool operator<(const ObjectData& other) const { return fScore < other.fScore; }
    };
};

template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value < pivot; }
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef CombatBehaviorFindObject::ObjectData ObjectData;
typedef ArrayQuickSortFunctor<ObjectData> ObjectOrder;

template <>
// src: PC_PDB_2019 0x1410d3af0
unsigned ArrayPartitionRecursive(BSTArray<ObjectData, BSTArrayHeapAllocator>& arArray,
                                 const ObjectOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObjectData& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObjectData)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_CombatBehaviorFindObject

// @f4 0x1410d3c50  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_CombatBehaviorFindObject {
unsigned int ArrayPartitionRecursive_CombatBehaviorFindObject(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_CombatBehaviorFindObject(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_CombatBehaviorFindObject(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_CombatBehaviorFindObject(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_CombatBehaviorFindObject

// @f4 0x1410d3d70  game/ai/combat/CombatUtilities.h:209
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_TESObjectREFR(the subject's +8 object, *key) with a cleared second dword.
FloatResult CombatUtilities_CheckDistance_CombatBehaviorAcquire(FloatResultSubject* subject, void* const* key)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(subject->object, *key));
}

// @f4 0x1410d3da0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation(TargetObject* self, void* arArg1, void* arArg2) {
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_BGSWorldLocation(arArg1, arArg2);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace ns_CombatUtilities_CheckDistance_BGSWorldLocation_BGSWorldLocation

// @f4 0x1410d3dd0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410d3dd0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<RefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, RefHandle aP0, float aP1)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d3f50  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_AIProcess {
struct StringEntry;
struct BehaviorNode;

typedef bool (AIProcess::*ProcessPredicate)() const;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatBehaviorTreeConditionalNode_vftable_AIProcess[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    ProcessPredicate predicate;
    bool invert;
};

void CombatBehaviorTreeNode_ctor(ConditionalNode* node);

ConditionalNode* CombatBehaviorTree_CreateConditionalNode_AIProcess(const ProcessPredicate& arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ConditionalNode* node = static_cast<ConditionalNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeConditionalNode_vftable_AIProcess;
        const ProcessPredicate test = arCondition;
        node->invert = abFail;
        node->predicate = test;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_AIProcess

// @f4 0x1410d3fe0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextAcquireObject

// @f4 0x1410d4070  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAcquireObject {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextAcquireObject;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d4130  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireFurniture

// @f4 0x1410d41b0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireItem

// @f4 0x1410d4230  game/ai/combat/CombatBehaviorTree.inl:130
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_CombatBehaviorResource_FLAGS {
struct MemoryManager;
struct BSFixedString;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern const void* CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource; // virtual function table of the acquire-resource tree node

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* BSFixedString_ctor_2(void* destination, const BSFixedString* source);

// Tree node that acquires a combat resource: a name, a priority and flags.
struct AcquireResourceNode
{
    const void* vtable;
    uint8_t base[0x20];
    uint8_t name[8];
    int32_t priority;
    int32_t flags;
};

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);

AcquireResourceNode* CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource_PRIORITY_FLAGS(const BSFixedString* arData1, const int32_t* arData2, const int32_t* arData3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    AcquireResourceNode* node = (AcquireResourceNode*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(AcquireResourceNode), 0, false);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(node->name, arData1);
        node->priority = *arData2;
        node->flags = *arData3;
    }
    return node;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_CombatBehaviorResource_FLAGS

// @f4 0x1410d42d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindObject {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindObject;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFindObject

// @f4 0x1410d4340  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFollowPath

// @f4 0x1410d43c0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float {
// CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> from the
// small-block pool holding the given float argument.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorRepeat;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> BehaviorNode;

struct BehaviorNodeArgs
{
    BehaviorNode* CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float();

    float argument;
};

BehaviorNode* BehaviorNodeArgs::CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BehaviorNode* node = static_cast<BehaviorNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node) {
        node->CombatBehaviorTreeNode_ctor();
        node->BehaviorNode::~CombatBehaviorTreeNodeObject1();
        node->argument = argument;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_float

// @f4 0x1410d4440  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUseTurret {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorUseTurret;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUseTurret

// @f4 0x1410d44b0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture {
struct Object2;
struct TBO_InstanceData;
struct NiRefObject;
struct Object5;


struct Object2
{
    Object5* m0; // +0x0
    NiRefObject* m8; // +0x8
    uint8_t pad10[0x10];
    TBO_InstanceData* m20; // +0x20
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(CombatBehaviorStack* apArg1)
{
    Object2* sub = (Object2*)(apArg1->pBuffer + ((unsigned __int64)(unsigned int)(apArg1->uiSize - 0x40)));
    if (sub->m20 != 0)
    {
        TBO_InstanceData* value2 = sub->m20;
        long count0 = _InterlockedDecrement((long*)&sub->m20->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m8 != 0)
    {
        NiRefObject* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->uiSize += -0x40;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture

// @f4 0x1410d4530  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireItem {
struct CombatBehaviorStack;
struct Object2;
struct TBO_InstanceData;
struct NiRefObject;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x10];
    TBO_InstanceData* m18; // +0x18
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x48)));
    if (sub->m18 != 0)
    {
        TBO_InstanceData* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->uiRefCount);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        NiRefObject* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m_uiRefCount) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x48;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireItem

// @f4 0x1410d4590  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAcquireObject {
struct AllocHeader
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t alignedSize;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

AllocHeader* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
void CombatBehaviorContextAcquireObject_dtor(uint8_t* address);

void CombatBehaviorStack::Deallocate()
{
    AllocHeader* header = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t blockSize = (header->alignedSize + 3) & 0xfffffffc;
    blockSize += 0x68;
    uint32_t offset = uiSize - blockSize;
    CombatBehaviorContextAcquireObject_dtor(pBuffer + offset);
    uint32_t aligned = (blockSize + 3) & 0xfffffffc;
    uiSize -= aligned;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextAcquireObject

// @f4 0x1410d45d0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindObject {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

class EntryArray
{
public:
    void Clear() throw();

    char pad00[0x18];
    NiRefObject* shared;       // 0x18
};

struct Stack
{
    char* data;                     // 0x00
    char pad08[4];
    uint32_t used;                  // 0x0c

    void CombatBehaviorStack_Deallocate_CombatBehaviorFindObject();
};

void Stack::CombatBehaviorStack_Deallocate_CombatBehaviorFindObject()
{
    EntryArray* entry = (EntryArray*)(data + (used - 0x20));
    NiRefObject* s = entry->shared;
    if (s)
    {
        if (AtomicDecrement(&s->refCount) == 0)
            s->Destroy();
    }
    entry->Clear();
    used -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFindObject

// @f4 0x1410d4620  game/ai/combat/CombatBehaviorStack.inl:138
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_CombatBehaviorFollowPath(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorFollowPath_dtor(target_ptr);
    *field_ptr -= 8;
}

// @f4 0x1410d4660  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd {
bool PowerArmor_IsPowerArmorBattery(void* object);

struct Entry
{
    void* object;       // 0x00
    void* extra;        // 0x08
};

struct Result
{
    void* value;
};

struct EntryList
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

// Finds the first entry whose object passes the check; returns 1 when none matched.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(EntryList* list, Result** functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        void* found = PowerArmor_IsPowerArmorBattery(it->object) ? it->object : 0;
        (*functor)->value = found;
        result = (*functor)->value == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd

// @f4 0x1410d46f0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_8f0b60fd {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_8f0b60fd(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_8f0b60fd(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8f0b60fd(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8f0b60fd

// @f4 0x1410d4750  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ActorUtils {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


namespace ActorUtils {
// Adds up the armor rating of inventory items.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitorBase {
public:
    // ActorUtils::ArmorRatingVisitorBase::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult ActorUtils_ArmorRatingVisitorBase_operator_call(BGSInventoryItem& item, uint32_t stackIndex);
};

// The visitor for every stack of an item.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& item) { return ActorUtils_ArmorRatingVisitorBase_operator_call(item, 0xffffffff); }
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ActorUtils

// @f4 0x1410d47d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_ActorUtils(void* items, void* argument) throw();

// Run BSTArray_ForEach_ActorUtils on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_ActorUtils(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_ActorUtils_ArmorRatingVisitor

// @f4 0x1410d4820  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_0fdc3fe5 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESBoundObject;
template<class T>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;}};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
namespace ActorUtils { class ArmorRatingVisitorBase {public:BSContainer::ForEachResult operator()(const BGSInventoryItem&,unsigned int);}; }
struct ContainerArmorVisitor {
 BGSInventoryItem& item;ActorUtils::ArmorRatingVisitorBase& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item,~0u);
  }
  return result;
 }
};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// src: PC_PDB_2019 0x1410d4820
// src: reasoned name for the container armor visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorVisitor>(const ContainerArmorVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_0fdc3fe5

// @f4 0x1410d48c0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3305ca87 {
// src: PC_PDB_2019 0x1410d48c0

class TESBoundObject;

namespace BSContainer
{
	enum ForEachResult
	{
		kBreak    = 0,
		kContinue = 1
	};
}

namespace PowerArmor
{
	bool IsPowerArmorBattery(TESBoundObject const* apObject);
}

// One entry of a container: how many of it the container holds and the form itself.
class ContainerObject
{
public:
	uint32_t        level;      // 0x00
	uint32_t        unk04;      // 0x04
	TESBoundObject* object;     // 0x08
};

// The part of the owning item that keeps the stack count used by the search.
class Stack
{
public:
	uint64_t unk00;             // 0x00
	uint64_t unk08;             // 0x08
	uint64_t spNextStack;             // 0x10
	uint64_t spExtra;             // 0x18
	uint32_t uiCount;             // 0x20
};

// The match found so far and the item that owns it.
class BGSInventoryItem
{
public:
	TESBoundObject* pObject;     // 0x00
	Stack*    spStackData;      // 0x08
};

// What the search remembers between container entries.
struct AcquireFunctor
{
	BGSInventoryItem* pSlot;         // 0x00
	TESBoundObject*** ppFound;      // 0x08

	int operator()(ContainerObject* pObject) const
	{
		BGSInventoryItem* pSlot = this->pSlot;
		uint32_t level = pObject->level;

		pSlot->pObject = pObject->object;
		if (pSlot->spStackData)
			pSlot->spStackData->uiCount = level < 1 ? 1 : level;

		BGSInventoryItem* pCallSlot = this->pSlot;
		TESBoundObject*** ppFound = this->ppFound;
		**ppFound = PowerArmor::IsPowerArmorBattery(pCallSlot->pObject) ? pCallSlot->pObject : nullptr;
		return **ppFound == nullptr;
	}
};

class TESContainer
{
public:
	uint64_t          unk00;                  // 0x00 (BaseFormComponent)
	ContainerObject** pContainerObjectsA;     // 0x08
	uint32_t          uiNumContainerObjects;  // 0x10
	uint32_t          unk14;                  // 0x14

	BSContainer::ForEachResult ForEachContainerObject(AcquireFunctor const& arFunc);
};

BSContainer::ForEachResult TESContainer::ForEachContainerObject(AcquireFunctor const& arFunc)
{
	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;

	for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
	{
		ContainerObject* pObject = pContainerObjectsA[i];
		BSContainer::ForEachResult eIterResult = BSContainer::ForEachResult::kContinue;

		if (pObject)
			eIterResult = static_cast<BSContainer::ForEachResult>(arFunc(pObject));

		eResult = eIterResult;

		if (eIterResult != BSContainer::ForEachResult::kContinue)
			i = uiNumContainerObjects;
	}

	return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3305ca87

// @f4 0x1410d4b90  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_0a74d5cb {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_e7075648(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_e7075648(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_0a74d5cb

// @f4 0x1410d4d20  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d4d40  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d4dc0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_CombatBehaviorFindObject {
uint32_t ArrayPartitionRecursive_CombatBehaviorFindObject(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_CombatBehaviorFindObject(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_CombatBehaviorFindObject(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_CombatBehaviorFindObject(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_CombatBehaviorFindObject(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_CombatBehaviorFindObject(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_CombatBehaviorFindObject

// @f4 0x1410d4e40  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator {

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator();
};

uint32_t ArrayPartitionRecursive_CombatBehaviorFindObject(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_CombatBehaviorFindObject(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_CombatBehaviorFindObject(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_CombatBehaviorFindObject(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_CombatBehaviorFindObject(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator()
{
    SortAll(this, &Less());
}
}   // namespace ns_QuickSort_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator

// @f4 0x1410d4ec0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatAcquireSearchDebugData;
extern char AutoRegisterCombatObject_CombatAcquireSearchDebugData_vftable;
extern unsigned int CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern unsigned int CombatAcquireSearchDebugData_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(Registrant* object)
{
    if ((CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1) == 0) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatAcquireSearchDebugData");
    }
    unsigned int handle;
    unsigned int id = CombatAcquireSearchDebugData_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatAcquireSearchDebugData;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatAcquireSearchDebugData_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor

// @f4 0x1410d4fb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatAcquireSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5000  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatAcquireSearchDebugData {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5050  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ctor_BSPointerHandle_float {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>>: a BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>.
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BSPointerHandle_float

// @f4 0x1410d50c0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_CombatBehaviorAcquire {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_CombatBehaviorAcquire

// @f4 0x1410d5130  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CombatAcquireSearchDebugData {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_CombatAcquireSearchDebugData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_CombatAcquireSearchDebugData

// @f4 0x1410d5150  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410d51b0
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_ctor

// @f4 0x1410d5290
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject {
void CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d52b0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_AIProcess {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeConditionalNode_vftable_AIProcess;

struct CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct {
    void* vtable;
    uint64_t unk08[4];
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct* CombatBehaviorTreeConditionalNode_ctor_AIProcess(CombatBehaviorTreeConditionalNode_ctor_AIProcess_Struct* self, uint64_t* arCondition, uint8_t abFail)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeConditionalNode_vftable_AIProcess;
    self->unk28 = *arCondition;
    self->unk30 = abFail;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_AIProcess

// @f4 0x1410d5300  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject {
// `vftable` of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
extern const unsigned char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject[];

struct CombatBehaviorTreeNode;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const unsigned char* __vftable;        // 0x00
    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pParent;       // 0x10
    CombatBehaviorTreeNode** pChildArray;  // 0x18
    uint32_t uiChildCount;                 // 0x20
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* pThis);

class CombatBehaviorContextAcquireObject;

// CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const>  // src: PDB 1.10.155
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatBehaviorContextAcquireObject* pThis);
};

// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> >  // src: PDB 1.10.155
struct CombatBehaviorExpression
{
    CombatBehaviorMemberFunc Value;
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
struct CombatBehaviorTreeConditionalNode : CombatBehaviorTreeNode
{
    CombatBehaviorExpression Condition;  // 0x28
    bool bFail;                          // 0x30
};

// CombatBehaviorTreeConditionalNode<...>::CombatBehaviorTreeConditionalNode<...>  // src: PDB 1.10.155
CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject(CombatBehaviorTreeConditionalNode* pThis, const CombatBehaviorExpression* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(pThis);
    pThis->__vftable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextAcquireObject;
    pThis->Condition.Value = arCondition->Value;
    pThis->bFail = abFail;
    return pThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5350
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAcquireObject;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextAcquireObject;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5380  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireFurniture;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireFurniture

// @f4 0x1410d53c0  game/ai/combat/CombatBehaviorTreeNode.h:110
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorAcquireItem(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorAcquireItem;
	apThis[5] = *apFunc;
	return apThis;
}

// @f4 0x1410d5400  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorFollowPath;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorFollowPath

// @f4 0x1410d5440  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_vftable;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_ctor

// @f4 0x1410d5480  game/ai/combat/CombatBehaviorTreeNode.h:135
namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource {
struct StringEntry;
struct BehaviorNode;


struct AcquireResourceNode
{
    const void* dispatch;
    FixedString nodeName;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

extern const char CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);
void BSFixedString_ctor_2(FixedString* destination, const FixedString* source);

AcquireResourceNode* CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource(AcquireResourceNode* node, const FixedString* arData1,
                                   const uint32_t* arData2, const uint32_t* arData3)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = &CombatBehaviorTreeNodeObject3_vftable_CombatBehaviorAcquireResource;
    BSFixedString_ctor_2(&node->resourceName, arData1);
    node->priority = *arData2;
    node->flags = *arData3;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_ctor_CombatBehaviorAcquireResource

// @f4 0x1410d54e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_ctor

// @f4 0x1410d5510
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_ctor

// @f4 0x1410d5540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_ctor

// @f4 0x1410d5570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_ctor

// @f4 0x1410d55a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_ctor

// @f4 0x1410d55d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_ctor

// @f4 0x1410d5600
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_ctor

// @f4 0x1410d5630  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextAcquireObject;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5680  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x68 is described by a layout.
struct LayoutData40 {
    char unk00[0x68];
    char block[1];  // 68
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextAcquireObject

// @f4 0x1410d5700
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextAcquireObject(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410d5740
namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire {
struct BGSObjectInstance
{
    void BGSObjectInstance_ctor(const BGSObjectInstance* other) throw();
    char pad[0x10];
};

struct CombatAcquireObject
{
    uint32_t hRef;
    uint32_t pad04;
    BGSObjectInstance Object;    // 0x08
    uint32_t fRadius;
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
    uint32_t fAngle;
};

CombatAcquireObject* CombatAcquireObject_ctor_CombatBehaviorAcquire(CombatAcquireObject* self, const CombatAcquireObject& other)
{
    self->hRef = other.hRef;
    self->Object.BGSObjectInstance_ctor(&other.Object);
    self->fRadius = other.fRadius;
    self->Location_x = other.Location_x;
    self->Location_y = other.Location_y;
    self->Location_z = other.Location_z;
    self->fAngle = other.fAngle;
    return self;
}
}   // namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire

// @f4 0x1410d5790  game/ai/combat/CombatBehaviorAcquire.h:42
namespace ns_CombatAcquireObject_ctor_BSPointerHandle {
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);

uint64_t CombatAcquireObject_ctor_BSPointerHandle(uint64_t self, uint64_t ahRef, uint64_t arObject, float afRadius, uint64_t arLocation, float afAngle)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahRef);
    *reinterpret_cast<uint32_t*>((self + 8) - 0x8) = value1;
    BGSObjectInstance_ctor((self + 8), arObject);
    *reinterpret_cast<float*>(self + 0x18) = afRadius;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arLocation);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arLocation + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arLocation + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value9;
    *reinterpret_cast<float*>(self + 0x28) = afAngle;
    return self;
}
}   // namespace ns_CombatAcquireObject_ctor_BSPointerHandle

// @f4 0x1410d57f0  game/ai/combat/CombatBehaviorAcquire.h:41
namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire_2 {
// src: PC_PDB_2019 0x1410d57f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f() : unk00(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject
{
public:
    CombatAcquireObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f hRef;   // 00 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BGSObjectInstance Object;   // 08
    float fRadius;   // 18
    NiPoint3 Location;   // 1C NiPoint3
    float fAngle;   // 28
};

CombatAcquireObject::CombatAcquireObject()
    : hRef(), Object(0, 0), fRadius(-1.0f), Location(NiPoint3_ZERO), fAngle(-340282346638528859811704183484516925440.0f)
{
}
}   // namespace ns_CombatAcquireObject_ctor_CombatBehaviorAcquire_2

// @f4 0x1410d5850  game/ai/combat/CombatBehaviorAcquire.h:157
namespace ns_CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject {
struct CombatBehaviorAcquireFurniture;
struct CombatAcquireObject;

struct BGSObjectInstance
{
	char data[0x10];
};

struct CombatBehaviorAcquireFurniture
{
	unsigned __int64 spPath;
	unsigned __int64 spAimController;
	unsigned int Furniture_hRef;
	char pad14[0x4];
	BGSObjectInstance Furniture_Object;
	unsigned int Furniture_fRadius;
	unsigned int Furniture_Location_x;
	unsigned int Furniture_Location_y;
	unsigned int Furniture_Location_z;
	unsigned int Furniture_fAngle;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct CombatAcquireObject
{
	unsigned int hRef;
	char pad04[0x4];
	Member8_Arg1 Object;
	unsigned int fRadius;
	unsigned int Location_x;
	unsigned int Location_y;
	unsigned int Location_z;
	unsigned int fAngle;
};

void BGSObjectInstance_ctor(void*, void*);

CombatBehaviorAcquireFurniture* CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject(CombatBehaviorAcquireFurniture* apThis, CombatAcquireObject* arFurniture)
{
	apThis->spPath = 0;
	apThis->spAimController = 0;
	apThis->Furniture_hRef = arFurniture->hRef;
	BGSObjectInstance_ctor(&apThis->Furniture_Object, &arFurniture->Object);
	apThis->Furniture_fRadius = arFurniture->fRadius;
	apThis->Furniture_Location_x = arFurniture->Location_x;
	apThis->Furniture_Location_y = arFurniture->Location_y;
	apThis->Furniture_Location_z = arFurniture->Location_z;
	apThis->Furniture_fAngle = arFurniture->fAngle;
	return apThis;
}
}   // namespace ns_CombatBehaviorAcquireFurniture_ctor_CombatAcquireObject

// @f4 0x1410d58b0  game/ai/combat/CombatBehaviorAcquire.h:156
namespace ns_CombatBehaviorAcquireFurniture_ctor {

// src: PDB 1.10.155 - NiPoint3
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155 - NiPointer<T>
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
};

struct CombatPath;
struct CombatAimController;


// src: PDB 1.10.155 - BGSObjectInstance::BGSObjectInstance
extern "C" void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apThis, void* apObject, void* apInstanceData);

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO  // src: PDB 1.10.155

// src: PDB 1.10.155 - BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155 - BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle : BSUntypedPointerHandle
{
};

// src: PDB 1.10.155 - CombatAcquireObject
struct CombatAcquireObject
{
    BSPointerHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};




// src: PDB 1.10.155 - CombatBehaviorAcquireFurniture
struct CombatBehaviorAcquireFurniture : CombatBehaviorAction
{
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;

    CombatBehaviorAcquireFurniture();
};

// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: PDB 1.10.155
CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture()
{
    Furniture.hRef.iBits = 0;
    BGSObjectInstance_ctor_TESForm(&Furniture.Object, nullptr, nullptr);
    Furniture.fRadius = -1.0f;
    Furniture.Location = NiPoint3_ZERO;
    Furniture.fAngle = -FLT_MAX;
}
}   // namespace ns_CombatBehaviorAcquireFurniture_ctor

// @f4 0x1410d5920  game/ai/combat/CombatBehaviorAcquire.h:133
namespace ns_CombatBehaviorAcquireItem_ctor_CombatAcquireObject {
class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

class TESForm;
class TBO_InstanceData;
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};


class CombatAcquireObject
{
public:
    BSPointerHandle hRef;     // 0x00
    BGSObjectInstance Object;           // 0x08
    float fRadius;                      // 0x18
    NiPoint3 Location;                  // 0x1c
    float fAngle;                       // 0x28
};

class AITimer
{
public:
    AITimer() : fTimer(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fTimer;
    float fTargetTime;
};

class CombatBehaviorContextAcquireObject;

template <class T>
class CombatBehaviorContextAction {};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem);

    NiPointer<CombatPath> spPath;   // 0x00
    CombatAcquireObject Item;       // 0x08
    AITimer PickupTimer;            // 0x38
    AITimer WaitTimer;              // 0x40
};

// src: PC_PDB_2019 0x1410d5920
CombatBehaviorAcquireItem::CombatBehaviorAcquireItem(const CombatAcquireObject& arItem)
    : Item(arItem)
{
}
}   // namespace ns_CombatBehaviorAcquireItem_ctor_CombatAcquireObject

// @f4 0x1410d59a0  game/ai/combat/CombatBehaviorAcquire.h:132
namespace ns_CombatBehaviorAcquireItem_ctor {

class CombatPath;
struct CombatBehaviorAcquireItem {
    CombatPath* spPath;
    uint32_t Item_hRef;
    BGSObjectInstance Item_Object;
    float Item_fRadius;
    float origin[3];
    float Item_fAngle;
    uint32_t unk34;
    float PickupTimer_fStartTime;
    float PickupTimer_fTargetTime;
    float WaitTimer_fStartTime;
    float WaitTimer_fTargetTime;
};

extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* sub, uint32_t a, uint32_t b);

CombatBehaviorAcquireItem* CombatBehaviorAcquireItem_ctor(CombatBehaviorAcquireItem* self)
{
    self->spPath = 0;
    self->Item_hRef = 0;
    BGSObjectInstance_ctor_TESForm(&self->Item_Object, 0, 0);
    self->Item_fRadius = -1.0f;
    self->origin[0] = NiPoint3_ZERO;
    self->origin[1] = NiPoint3_ZERO_y;
    self->origin[2] = NiPoint3_ZERO_z;
    self->Item_fAngle = -3.402823466e+38f;
    self->PickupTimer_fStartTime = -3.402823466e+38f;
    self->PickupTimer_fTargetTime = -3.402823466e+38f;
    self->WaitTimer_fStartTime = -3.402823466e+38f;
    self->WaitTimer_fTargetTime = -3.402823466e+38f;
    return self;
}
}   // namespace ns_CombatBehaviorAcquireItem_ctor

// @f4 0x1410d5a20
namespace ns_CombatBehaviorContextAcquireObject_ctor {
// src: PC_PDB_2019 0x1410d5a20
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class T> class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatPath;
class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorContextAcquireObject();
    unsigned int uiState;              // +0x00
    BGSObjectInstance kCurrentObject;  // +0x08
    float fCurrentDistance;            // +0x18
    NiPoint3 kCurrentLocation;         // +0x1c
    float fCurrentScore;               // +0x28
    unsigned int pad2c;
    unsigned int uiCount;              // +0x30
    BGSObjectInstance kBestObject;     // +0x38
    float fBestDistance;               // +0x48
    NiPoint3 kBestLocation;            // +0x4c
    float fBestScore;                  // +0x58
    unsigned int pad5c;
    CombatPath* pTimer;                      // +0x60
};

CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject()
    : uiState(0), kCurrentObject(0, 0), fCurrentDistance(-1.0f), kCurrentLocation(NiPoint3_ZERO), fCurrentScore(-3.402823466e+38f),
      uiCount(0), kBestObject(0, 0), fBestDistance(-1.0f), kBestLocation(NiPoint3_ZERO), fBestScore(-3.402823466e+38f), pTimer(0)
{
}
}   // namespace ns_CombatBehaviorContextAcquireObject_ctor

// @f4 0x1410d5ae0
namespace ns_CombatBehaviorFindObject_ctor {
struct Member10
{
	char data[0x8];
};

struct CombatBehaviorFindObject
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 spPath;
};
void BSTArrayHeapAllocator_ctor(CombatBehaviorFindObject* apThis);
void BSTArrayBase_ctor(void* apThis);

CombatBehaviorFindObject* CombatBehaviorFindObject_ctor(CombatBehaviorFindObject* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->spPath = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorFindObject_ctor

// @f4 0x1410d5b30  game/ai/combat/CombatBehaviorAcquire.cpp:93
namespace ns_CombatBehaviorTreeAcquireObject_ctor {
class CombatBehaviorTree;
void CombatBehaviorTree_ctor(CombatBehaviorTree* tree, const char* name);

// The base of the combat behavior trees.  src: RTTI (base class of the tree built here; name reasoned)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTree {
public:
    CombatBehaviorTree(const char* name) { CombatBehaviorTree_ctor(this, name); }

    virtual void Unknown0();
};

// The behavior tree for acquiring an object.  src: RTTI
class CombatBehaviorTreeAcquireObject : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAcquireObject();

    virtual void Unknown0();
};

// src: RTTI (the vtable this constructor installs), STRING "AcquireObject"
CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject")
{
}
}   // namespace ns_CombatBehaviorTreeAcquireObject_ctor

// @f4 0x1410d5b80  game/ai/combat/CombatBehaviorAcquire.h:200
namespace ns_CombatAcquireSearchDebugData_ObjectData_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void BGSObjectInstance_ctor_TESForm(void*, int, int);

struct ObjectData {
    int field0;
    uint8_t pad4[0x14];
    float field18;
    float field1c;
    float field20;
    float field24;
    uint32_t field28;
    uint8_t pad2c[0x4];
    uint32_t field30;
    uint8_t pad34[0x4];
    float field38;
    uint8_t pad3c[0xc];
    float field48;
    float field4c;
    float field50;
    float field54;
    uint32_t field58;
};

ObjectData* CombatAcquireSearchDebugData_ObjectData_ctor(ObjectData* data)
{
    data->field0 = 0;
    BGSObjectInstance_ctor_TESForm((void*)((uint8_t*)data + 8), 0, 0);
    data->field18 = -1.0f;
    data->field1c = NiPoint3_ZERO;
    data->field20 = NiPoint3_ZERO_y;
    (&data->field24)[0] = NiPoint3_ZERO_z;
    data->field28 = 0xff7fffffu;
    data->field30 = 0;
    BGSObjectInstance_ctor_TESForm((void*)((uint8_t*)data + 0x38), 0, 0);
    data->field48 = -1.0f;
    data->field4c = NiPoint3_ZERO;
    data->field50 = NiPoint3_ZERO_y;
    (&data->field54)[0] = NiPoint3_ZERO_z;
    data->field58 = 0xff7fffffu;
    return data;
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_ctor

// @f4 0x1410d5c30  game/ai/combat/CombatBehaviorAcquire.cpp:417
namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatAcquireObject {
struct CombatAcquireObject;
struct ObjectData;
struct Object3;

struct CombatAcquireObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

struct ObjectData
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    float m60; // +0x60
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

void BGSObjectInstance_ctor(void*, void*);

void* CombatBehaviorFindObject_ObjectData_ctor(ObjectData* apArg1, CombatAcquireObject* arObject, Object3* arSecondaryObject, float afScore)
{
    apArg1->m0 = arObject->m0;
    BGSObjectInstance_ctor(&apArg1->m8, &arObject->m8);
    apArg1->m18 = arObject->m18;
    apArg1->m1c = arObject->m1c;
    apArg1->m20 = arObject->m20;
    apArg1->m24 = arObject->m24;
    apArg1->m28 = arObject->m28;
    apArg1->m30 = arSecondaryObject->m0;
    BGSObjectInstance_ctor(&apArg1->m38, &arSecondaryObject->m8);
    apArg1->m48 = arSecondaryObject->m18;
    apArg1->m4c = arSecondaryObject->m1c;
    apArg1->m50 = arSecondaryObject->m20;
    apArg1->m54 = arSecondaryObject->m24;
    apArg1->m58 = arSecondaryObject->m28;
    (&apArg1->m60)[0] = afScore;
    return apArg1;
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatAcquireObject

// @f4 0x1410d5cd0  game/ai/combat/CombatBehaviorAcquire.cpp:415
namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatBehaviorAcquire {
class TBO_InstanceData;

class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
	NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

	float x;
	float y;
	float z;
};

// A shared NiPoint3 constant (no symbol yet).
extern const NiPoint3 NiPoint3_ZERO_global;

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
	CombatAcquireObject() :
		iType(0),
		ObjectInstance(0, 0),
		fRadius(-1.0f),
		Location(NiPoint3_ZERO_global),
		fPriority(-FLT_MAX)
	{
	}

	unsigned int iType;
	BGSObjectInstance ObjectInstance;
	float fRadius;
	NiPoint3 Location;
	float fPriority;
};

class CombatBehaviorFindObject
{
public:
	class ObjectData
	{
	public:
		ObjectData();

		CombatAcquireObject Object;
		CombatAcquireObject SecondaryObject;
		float fScore;
	};
};

// src: PC_PDB_2019 0x1410d5cd0
CombatBehaviorFindObject::ObjectData::ObjectData()
{
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_ctor_CombatBehaviorAcquire

// @f4 0x1410d5db0
namespace ns_BSScrapArray_dtor_BSTTuple {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_BSTTuple();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_BSTTuple()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_dtor_BSTTuple

// @f4 0x1410d5de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d5e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatAcquireSearchDebugData {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_dtor_CombatAcquireSearchDebugData(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)arr + 0x10);
    BSTArrayHeapAllocator_dtor(arr);
}
}   // namespace ns_BSTArray_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d5ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct Entry {
    RefCounted* a;
    uint8_t pad8[0x28];
    RefCounted* b;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear();
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

static inline void Release(RefCounted* p)
{
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            ((void (*)(RefCounted*, int))p->vtable[0])(p, 1);
        }
    }
}

void EntryArray::Clear()
{
    if (data) {
        if (size) {
            Entry* e = (Entry*)((uint8_t*)data + 0x10);
            uint64_t n = size;
            do {
                Release(e->b);
                Release(e->a);
                e = (Entry*)((uint8_t*)e + 0x68);
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)this + 0x10);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor

// @f4 0x1410d5f50
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor {
// Describes one member of an object: handler with the member's offset at 0x10.
class MemberHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Apply(void* member);  // slot 4

    void* unk08;
    uint32_t offset;  // 0x10
};

// BSTArray<MemberHandler*, BSTArrayHeapAllocator>.
struct MemberHandlerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MemberHandler** items() const { return static_cast<MemberHandler**>(data); }
};

MemberHandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(char* object);

// Runs every member handler of the object's type on its member.
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor(char* object)
{
    MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (handlers->size) {
        for (uint32_t i = 0; i < handlers->size; ++i) {
            MemberHandler* handler = handlers->items()[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_dtor

// @f4 0x1410d5fb0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6080
namespace ns_CombatBehaviorTreeNodeObject3_dtor {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject3_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_dtor

// @f4 0x1410d6120  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6180
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d61e0
namespace ns_CombatBehaviorAcquireFurniture_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class TBO_InstanceData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

struct CombatBehaviorAcquireFurniture {
    uint64_t spPath;
    uint64_t spAimController;
    uint8_t unknown10[16];
    uint64_t Furniture_Object_spInstanceData;
};

void CombatBehaviorAcquireFurniture_dtor(const CombatBehaviorAcquireFurniture* typed1)
{
    const uint64_t value131 = typed1->Furniture_Object_spInstanceData;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<TBO_InstanceData*>(value131)->Invoke(1);
        }
    }
    const uint64_t value381 = typed1->spAimController;
    if (!(value381 == 0)) {
        const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
        if (!(atomicValue471 != 0)) {
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<NiRefObject*>(value381)->Invoke();
        }
    }
    const uint64_t value591 = typed1->spPath;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace ns_CombatBehaviorAcquireFurniture_dtor

// @f4 0x1410d6240
namespace ns_CombatBehaviorAcquireItem_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class TBO_InstanceData
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x18 (deleted through its first virtual, the deleting destructor).
struct CombatBehaviorAcquireItem
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	uint64_t Item_Object_pObject;  // 10
	NiPointer<TBO_InstanceData> m_second;  // 18

	void CombatBehaviorAcquireItem_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void CombatBehaviorAcquireItem::CombatBehaviorAcquireItem_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAcquireItem_dtor

// @f4 0x1410d6290
namespace ns_CombatBehaviorContextAcquireObject_dtor {
class CombatBlackboardEntry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Destroy(void* context);

    uint64_t unk08;
    uint32_t contextOffset;
};

struct CombatBlackboardEntryArray {
    CombatBlackboardEntry** items;
    uint64_t unk08;
    uint32_t count;
};

CombatBlackboardEntryArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

class CombatRefObject {
public:
    virtual void DestroyThis(int flags);
    virtual void DeleteThis();

    long refCount;
};

struct CombatAcquireObject {
    uint64_t unk00;
    uint64_t unk08;
    CombatRefObject* ref;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CombatBehaviorContextAcquireObject {
    CombatAcquireObject object;
    CombatAcquireObject secondaryObject;
    CombatRefObject* path;
};

void CombatBehaviorContextAcquireObject_dtor(uint8_t* self)
{
    CombatBehaviorContextAcquireObject* context = (CombatBehaviorContextAcquireObject*)self;

    CombatRefObject* path = context->path;
    if (path != 0) {
        long remaining = _InterlockedDecrement(&path->refCount);
        if (remaining == 0)
            path->DeleteThis();
    }

    CombatRefObject* second = context->secondaryObject.ref;
    if (second != 0) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (remaining == 0)
            second->DestroyThis(1);
    }

    CombatRefObject* first = context->object.ref;
    if (first != 0) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (remaining == 0)
            first->DestroyThis(1);
    }

    CombatBlackboardEntryArray* entries = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t count = entries->count;
    if (count != 0) {
        for (uint32_t i = 0; i < entries->count; ++i) {
            CombatBlackboardEntry* entry = entries->items[i];
            entry->Destroy(self + entry->contextOffset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextAcquireObject_dtor

// @f4 0x1410d6330
namespace ns_CombatBehaviorFindObject_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct CombatBehaviorFindObject
{
	char pad00[0x18];
	NiRefObject* spPath;
};
void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(CombatBehaviorFindObject* apThis);

void CombatBehaviorFindObject_dtor(CombatBehaviorFindObject* apThis)
{
	if (NiRefObject* p18 = apThis->spPath)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(apThis);
}
}   // namespace ns_CombatBehaviorFindObject_dtor

// @f4 0x1410d6380
namespace ns_CombatAcquireSearchDebugData_ObjectData_dtor {
typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct TBO_InstanceData {
    void** vtable;
    volatile long refCount;
};

struct ObjectData {
    uint64_t unk00;
    uint64_t unk08;
    TBO_InstanceData* ptr10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TBO_InstanceData* ptr40;
};

extern "C" void CombatAcquireSearchDebugData_ObjectData_dtor(ObjectData* self)
{
    TBO_InstanceData* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(p40->vtable[0]);
            dtor(p40, 1);
        }
    }
    TBO_InstanceData* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(p10->vtable[0]);
            dtor(p10, 1);
        }
    }
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_dtor

// @f4 0x1410d63d0
namespace ns_CombatBehaviorFindObject_ObjectData_dtor {
class TBO_InstanceData
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t uiRefCount;              // 0x08
};

struct ObjectData
{
    void CombatBehaviorFindObject_ObjectData_dtor();

    char pad00[0x10];
    TBO_InstanceData* first;    // 0x10
    char pad18[0x28];
    TBO_InstanceData* second;   // 0x40
};

void ObjectData::CombatBehaviorFindObject_ObjectData_dtor()
{
    TBO_InstanceData* a = second;
    if (a && _InterlockedDecrement((long*)&a->uiRefCount) == 0)
        a->Destroy(1);
    TBO_InstanceData* b = first;
    if (b && _InterlockedDecrement((long*)&b->uiRefCount) == 0)
        b->Destroy(1);
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_dtor

// @f4 0x1410d6420
namespace ns_CombatAcquireObject_operator_assign {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_operator_assign(void*, void*);

Object* CombatAcquireObject_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_operator_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	return apThis;
}
}   // namespace ns_CombatAcquireObject_operator_assign

// @f4 0x1410d64f0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAcquireSearchDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatAcquireSearchDebugData> : public AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAcquireSearchDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAcquireSearchDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAcquireSearchDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6540
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d65e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatAcquireSearchDebugData

// @f4 0x1410d6630
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_AIProcess {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AIProcess;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VAIProcess@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_AIProcess

// @f4 0x1410d6690
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d66f0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAcquireObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6750
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireFurniture {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireFurniture;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireFurniture@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireFurniture

// @f4 0x1410d67b0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireItem;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireItem@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorAcquireItem

// @f4 0x1410d6810
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFollowPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

class CombatBehaviorFollowPath;

class CombatPath;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFollowPath@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA?AV?$NiPointer@VCombatPath@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFollowPath

// @f4 0x1410d6870
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorRepeat_float {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorRepeat;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorRepeat@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorRepeat_float

// @f4 0x1410d68d0
namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAcquireResource

// @f4 0x1410d6940
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFindObject

// @f4 0x1410d69a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUseTurret {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUseTurret

// @f4 0x1410d6a00
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireFurniture {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireFurniture@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireFurniture

// @f4 0x1410d6a60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireItem@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireItem

// @f4 0x1410d6ac0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFindObject

// @f4 0x1410d6b20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFollowPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFollowPath@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFollowPath

// @f4 0x1410d6b80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUseTurret {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUseTurret

// @f4 0x1410d6be0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAcquireObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextAcquireObject

// @f4 0x1410d6c40
namespace ns_CombatAcquireSearchDebugData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// vtable of CombatAcquireSearchDebugData
extern const void* const CombatAcquireSearchDebugData_vftable;

struct CombatAcquireSearchDebugData {
    const void* vtable;
    void* unk08;
    uint8_t searchData[1];
};

void BSTArray_dtor_CombatAcquireSearchDebugData(void* searchData);
void CombatObjectBase_dtor(CombatAcquireSearchDebugData* debugData);

// src: RTTI (CombatAcquireSearchDebugData vtable slot 0, the scalar deleting destructor)
CombatAcquireSearchDebugData* CombatAcquireSearchDebugData_ScalarDeletingDestructor(CombatAcquireSearchDebugData* debugData,
                                                                                    uint32_t flags)
{
    debugData->vtable = &CombatAcquireSearchDebugData_vftable;
    BSTArray_dtor_CombatAcquireSearchDebugData(debugData->searchData);
    CombatObjectBase_dtor(debugData);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, debugData, 0);
    }
    return debugData;
}
}   // namespace ns_CombatAcquireSearchDebugData_scalar_deleting_dtor

// @f4 0x1410d6cb0
namespace ns_CombatBehaviorAcquireFurniture_scalar_deleting_dtor {
struct CombatBehaviorAcquireFurniture;
struct TBO_InstanceData;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorAcquireFurniture
{
    CombatPath* m0; // +0x0
    CombatAimController* m8; // +0x8
    uint8_t pad10[0x10];
    TBO_InstanceData* m20; // +0x20
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireFurniture_scalar_deleting_dtor(CombatBehaviorAcquireFurniture* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        TBO_InstanceData* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        CombatAimController* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        CombatPath* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorAcquireFurniture_scalar_deleting_dtor

// @f4 0x1410d6d50
namespace ns_CombatBehaviorAcquireItem_scalar_deleting_dtor {
struct CombatBehaviorAcquireItem;
struct TBO_InstanceData;
struct CombatPath;

struct CombatBehaviorAcquireItem
{
    CombatPath* spPath; // +0x0
    uint8_t pad8[0x10];
    TBO_InstanceData* Item_Object_spInstanceData; // +0x18
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireItem_scalar_deleting_dtor(CombatBehaviorAcquireItem* apArg1, int apArg2)
{
    if (apArg1->Item_Object_spInstanceData != 0)
    {
        TBO_InstanceData* value = apArg1->Item_Object_spInstanceData;
        long count0 = _InterlockedDecrement((long*)&apArg1->Item_Object_spInstanceData->uiRefCount);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->spPath != 0)
    {
        CombatPath* value2 = apArg1->spPath;
        if (_InterlockedDecrement((long*)&apArg1->spPath->m_uiRefCount) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorAcquireItem_scalar_deleting_dtor

// @f4 0x1410d6de0
namespace ns_CombatBehaviorContextAcquireObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextAcquireObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextAcquireObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextAcquireObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_scalar_deleting_dtor

// @f4 0x1410d6e40
namespace ns_CombatBehaviorFindObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorFindObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindObject_scalar_deleting_dtor

// @f4 0x1410d6eb0
namespace ns_CombatBehaviorFollowPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFollowPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFollowPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFollowPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatBehaviorFollowPath_scalar_deleting_dtor

// @f4 0x1410d6f10
namespace ns_CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor {
// src: PDB 1.10.155
struct TBO_InstanceData
{
	virtual ~TBO_InstanceData();       // vtable slot 0: scalar deleting destructor
	volatile long refCount;            // 0x08
};

// src: PDB 1.10.155
struct ObjectData
{
	unsigned char pad00[0x10];             // 0x00
	TBO_InstanceData* pObjectData;         // 0x10 instance data of the primary object
	unsigned char pad18[0x28];             // 0x18
	TBO_InstanceData* pSecondaryData;      // 0x40 instance data of the secondary object
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* pBuffer, unsigned* puiInitFence);
extern void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// CombatAcquireSearchDebugData::ObjectData::`scalar deleting destructor'  // src: PDB 1.10.155
ObjectData* CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor(ObjectData* pObjectData, int uiFlags)
{
	TBO_InstanceData* pInstanceData = pObjectData->pSecondaryData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	pInstanceData = pObjectData->pObjectData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	if ((uiFlags & 1) != 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pObjectData, false);
	}
	return pObjectData;
}
}   // namespace ns_CombatAcquireSearchDebugData_ObjectData_scalar_deleting_dtor

// @f4 0x1410d6fa0
namespace ns_CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TBO_InstanceData {
    void** vtable;
    volatile long refCount;
};

struct ObjectData {
    uint64_t unk00;
    uint64_t unk08;
    TBO_InstanceData* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    TBO_InstanceData* unk40;
};

extern "C" ObjectData* CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor(ObjectData* self, uint32_t flags)
{
    TBO_InstanceData* p40 = self->unk40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            reinterpret_cast<void(*)(TBO_InstanceData*, int)>(p40->vtable[0])(p40, 1);
        }
    }
    TBO_InstanceData* p10 = self->unk10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            reinterpret_cast<void(*)(TBO_InstanceData*, int)>(p10->vtable[0])(p10, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatBehaviorFindObject_ObjectData_scalar_deleting_dtor

// @f4 0x1410d7030  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort {
class CombatBehaviorContextAcquireObject;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410d7030
template <> void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort

// @f4 0x1410d70a0  game/ai/combat/CombatBehaviorTreeNode.inl:287
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d70a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d70a0 {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject(BehaviorThread1410d70a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d70a0::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextAcquireObject(BehaviorThread1410d70a0* thread)
{
    CombatBehaviorContext_CombatBehaviorContextAcquireObject_Abort(thread->stack + thread->frameOffset);
}

// @f4 0x1410d70b0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Abort

// @f4 0x1410d70e0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Abort

// @f4 0x1410d7110  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Abort

// @f4 0x1410d7140  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Abort

// @f4 0x1410d7170  game/ai/combat/CombatBehaviorTreeNode.inl:48
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1410d71a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_Add_CombatBehaviorAcquire

// @f4 0x1410d7200  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d7240  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatBehaviorFindObject {
struct CombatBehaviorFindObject_ObjectData;  // CombatBehaviorFindObject::ObjectData

// BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>
struct CombatBehaviorFindObject_ObjectDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorFindObject_ObjectDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CombatBehaviorFindObject::ObjectData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatBehaviorFindObject

// @f4 0x1410d7290  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d72c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatAcquireSearchDebugData {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_Clear_CombatAcquireSearchDebugData(EntryArray* arr, uint8_t abFreeMemory)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        if (abFreeMemory) {
            arr->Deallocate();
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatAcquireSearchDebugData

// @f4 0x1410d7360  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Clear {
inline long AtomicDecrement(volatile long* v) { return _InterlockedDecrement(v); }

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long m_uiRefCount;
};

namespace CombatBehaviorFindObject
{
    struct ObjectData
    {
        char pad00[0x10];
        NiRefObject* first;       // 0x10
        char pad18[0x28];
        NiRefObject* second;      // 0x40
        char pad48[0x20];
    };
}

template <class T, class A> class BSTArray;

template <>
class BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1410d7360
void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    CombatBehaviorFindObject::ObjectData* items = (CombatBehaviorFindObject::ObjectData*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            CombatBehaviorFindObject::ObjectData* it = items;
            do
            {
                NiRefObject* b = it->second;
                if (b && AtomicDecrement(&b->m_uiRefCount) == 0)
                    b->DeleteThis(1);
                NiRefObject* a = it->first;
                if (a && AtomicDecrement(&a->m_uiRefCount) == 0)
                    a->DeleteThis(1);
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Clear

// @f4 0x1410d7400  game/ai/combat/CombatBehaviorAcquire.h:53
namespace ns_CombatAcquireObject_Clear {
// src: PC_PDB_2019 0x1410d7400 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
uint8_t* BGSObjectInstance_operator_assign(uint8_t*, uint8_t*);
void BGSObjectInstance_ctor_TESForm(uint8_t*, uint8_t*, uint8_t*);

void CombatAcquireObject_Clear(uint8_t* self)
{
    uint64_t l18[2];
    uint64_t t0;
    int32_t interlockedDecrement;
    *(uint32_t*)(self) = BSUntypedPointerHandle_21_5_hNull;
    BGSObjectInstance_ctor_TESForm(((uint8_t*)l18), 0, 0);
    BGSObjectInstance_operator_assign((self + 0x8), ((uint8_t*)l18));
    t0 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    if ((t0 != (uint64_t)0)) {
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    *(uint32_t *)&((fields::CombatAcquireObject *)self)->fRadius = 0xbf800000u;
    ((fields::CombatAcquireObject *)self)->Location_x = NiPoint3_ZERO;
    ((fields::CombatAcquireObject *)self)->Location_y = NiPoint3_ZERO_y;
    ((fields::CombatAcquireObject *)self)->Location_z = NiPoint3_ZERO_z;
    ((uint32_t*)(self + 0x28))[0] = 0xff7fffffu;
}
}   // namespace ns_CombatAcquireObject_Clear

// @f4 0x1410d77a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatAcquireSearchDebugData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410d77c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator()
{
}

// @f4 0x1410d77d0  bscore/BSTArray.inl:1452
class Object_1410d77d0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Ref_1410d77d0
{
    Object_1410d77d0* p;
    ~Ref_1410d77d0() throw()
    {
        Object_1410d77d0* o = p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Delete(1);
    }
};

struct Elem_1410d77d0
{
    char pad0[0x10];
    Ref_1410d77d0 a;        // 0x10
    char pad18[0x28];
    Ref_1410d77d0 b;        // 0x40
    char pad48[0x20];
};

struct Array_1410d77d0
{
    Elem_1410d77d0* data;

    void BSTArray_DestructItems_CombatAcquireSearchDebugData(uint32_t first, uint32_t count);
};

void Array_1410d77d0::BSTArray_DestructItems_CombatAcquireSearchDebugData(uint32_t first, uint32_t count)
{
    Elem_1410d77d0* e = data + first;
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Elem_1410d77d0();
}

// @f4 0x1410d7840  bscore/BSTArray.inl:1452
struct RefObject_1410d7840
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1410d7840
{
    RefObject_1410d7840* object;
    ~Ptr_1410d7840() throw()
    {
        RefObject_1410d7840* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Element_1410d7840
{
    char pad00[0x10];
    Ptr_1410d7840 first;        // 0x10
    char pad18[0x40 - 0x18];
    Ptr_1410d7840 second;       // 0x40
    char pad48[0x68 - 0x48];
};

struct Array_1410d7840
{
    Element_1410d7840* data;    // 0x00
};

void BSTArray_DestructItems_CombatBehaviorFindObject(Array_1410d7840* array, uint32_t first, uint32_t count)
{
    Element_1410d7840* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1410d7840();
}

// @f4 0x1410d78b0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_AIProcess {
extern "C" void* CombatBehaviorController_GetCurrentAttackerProcess(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_1410d78b0 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_AIProcess(Cls_1410d78b0* self, void* apThread)
{
    void* r = CombatBehaviorController_GetCurrentAttackerProcess(self);
    if (self->fn28(r)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->unk30 != 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x148) = 1;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_AIProcess

// @f4 0x1410d7910  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject(int64_t self,int64_t apThread)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextAcquireObject

// @f4 0x1410d7a30  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;        // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture(CombatBehaviorThread* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireFurniture_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireFurniture_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture(ScratchFrameOwner* owner, CombatBehaviorThread* apThread)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_CombatBehaviorAcquireFurniture(apThread, &scratch, owner->part);
    }
    CombatBehaviorAcquireFurniture_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireFurniture

// @f4 0x1410d7a60  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;        // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem(CombatBehaviorThread* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireItem_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireItem_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem(ScratchFrameOwner* owner, CombatBehaviorThread* apThread)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_CombatBehaviorAcquireItem(apThread, &scratch, owner->part);
    }
    CombatBehaviorAcquireItem_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorAcquireItem

// @f4 0x1410d7b20  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter {
struct Range_1410d7b20
{
    Range_1410d7b20() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo, hi;
};

struct CombatBehaviorRepeat
{
    CombatBehaviorRepeat(float limit) throw() : state(3), limit(limit) {}
    uint32_t state; float limit; Range_1410d7b20 range;
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                 // 0x000
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;               // 0x00C
};

struct RepeatNode_1410d7b20
{
    void* vtable;               // 0x00
    char pad08[0x28 - 0x8];
    float limit;                // 0x28
};

struct CombatThreadData_1410d7b20
{
    char pad000[0x8f0];
    void* current;              // 0x8f0
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);
void CombatBehaviorThread_Descend_uint(void* context, void* arg);

void CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter(RepeatNode_1410d7b20* node, CombatBehaviorThread* apThread)
{
    uint32_t top = apThread->Stack_uiSize + sizeof(CombatBehaviorRepeat);
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) CombatBehaviorRepeat(node->limit);
    CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, 0);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float_Enter

// @f4 0x1410d7bb0  game/ai/combat/CombatBehaviorTreeNode.inl:131
namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource {

class CombatBehaviorResource;
struct CombatBehaviorAcquireResource
{
    CombatBehaviorResource* spResource;
    uint32_t uiPriority;
    uint32_t Flags;
    CombatBehaviorThread* pChildThread;
};

struct CombatBehaviorThread;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t requiredSize);
CombatBehaviorAcquireResource* CombatBehaviorAcquireResource_ctor_BSFixedString(CombatBehaviorAcquireResource* record, const FixedString& resourceName,
                                   uint32_t priority, uint32_t flags);
void CombatBehaviorAcquireResource_Enter(CombatBehaviorAcquireResource* record);

struct CombatBehaviorThread
{
    unsigned char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    std::aligned_storage<0x108, 8>::type writerState;
    uint32_t StackFrameArray_iSize;
    uint32_t recordOffset;
    uint32_t uiStackPosition;

    CombatBehaviorAcquireResource* AppendResource()
    {
        const uint32_t newSize = Stack_uiSize + sizeof(CombatBehaviorAcquireResource);
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = Stack_uiSize;
        Stack_uiSize = newSize;
        return reinterpret_cast<CombatBehaviorAcquireResource*>(Stack_pBuffer + offset);
    }
};

struct AcquireResourceNode
{
    std::aligned_storage<0x28, 8>::type nodeState;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

void CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource(const AcquireResourceNode* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorAcquireResource* record = apThread->AppendResource();
    if (record)
        CombatBehaviorAcquireResource_ctor_BSFixedString(record, node->resourceName, node->priority, node->flags);

    CombatBehaviorAcquireResource_Enter(reinterpret_cast<CombatBehaviorAcquireResource*>(apThread->Stack_pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAcquireResource

// @f4 0x1410d7c10  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorFindObject_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter(void* self, CombatBehaviorThread* apThread)
{
    uint32_t old = apThread->Stack_uiSize;
    uint32_t newOffset = old + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t prev = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newOffset;
    uint8_t* p = apThread->Stack_pBuffer + prev;
    if (p != nullptr) {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    void* target = apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatBehaviorFindObject_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindObject_Enter

// @f4 0x1410d7c70  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;
// The value of a game setting.  src: reasoned (.data, a setting's value at +8)
extern float fCombatUseTurretInitialUpdateTime_uValue_str;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct AITimer {
    AITimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that uses a turret.  src: RTTI (name); layout src: reasoned (one timer)
class CombatBehaviorUseTurret {
public:
    // Starts the turret timer.  src: reasoned
    void Enter() { timer.Start(fCombatUseTurretInitialUpdateTime_uValue_str); }

    AITimer timer;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorUseTurret))) CombatBehaviorUseTurret;
    thread->GetObject<CombatBehaviorUseTurret>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUseTurret_Enter

// @f4 0x1410d7ce0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)





// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorController* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// The context CombatBehaviorContextAcquireObject behaviors run in.  src: RTTI
class CombatBehaviorContextAcquireObject {
public:
    // CombatBehaviorContextAcquireObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextAcquireObject_Enter();
    void Enter() { CombatBehaviorContextAcquireObject_Enter(); }

    // CombatBehaviorContextAcquireObject::CheckObject(CombatAcquireObject&)  // src: modding community (Buffout 4 PDB)
    bool CombatBehaviorContextAcquireObject_CheckObject(CombatAcquireObject& object);
    // CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail();

    // Fails when either object can no longer be acquired.  src: reasoned
    void Update()
    {
        if (!CombatBehaviorContextAcquireObject_CheckObject(first) || !CombatBehaviorContextAcquireObject_CheckObject(second)) {
            CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail();
        }
    }

    CombatAcquireObject first;
    CombatAcquireObject second;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextAcquireObject* context = apContextPtr.Get<CombatBehaviorContextAcquireObject>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d7dc0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit
// Pops the caller's saved thread context off the behaviour thread's stack, exits the
// acquire context and releases the context frame it occupied.  // src: PDB 1.10.155

struct CombatBehaviorThread;


struct ObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        uint32_t uiStackIndex;           // 0x08
        uint64_t uiStackIndexAndPad;     // 0x08: popped and restored with its padding as one value
    };
};

struct BSTSmallArrayHeapAllocatorCore          // src: PDB 1.10.155
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame                // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  src: PDB 1.10.155
{
    const void* pNode;
    uint32_t uiOffset;
    uint32_t uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    uint8_t InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    uint32_t uiSize;                                           // 0x108
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    ObjectPtr ContextPtr;            // 0x128
};

// CombatStaticBlackboardMemberArray<...>  src: PDB 1.10.155
struct CombatStaticBlackboardMemberArray
{
    BSTArrayHeapAllocator MemberArray;   // 0x00
    BSTArrayBase MemberArrayBase;        // 0x10
    uint32_t uiPad;                      // 0x14
    uint32_t uiMemberSize;               // 0x18
};

void CombatBehaviorContextAcquireObject_Exit(void* pContext);                  // CombatBehaviorContextAcquireObject::Exit
void CombatBehaviorContextAcquireObject_dtor(void* pContext);                  // CombatBehaviorContextAcquireObject::~CombatBehaviorContextAcquireObject
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();  // CombatStaticBlackboardMemberArray<...>::QInstance

void CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject(void* pNode, CombatBehaviorThread* apThread)
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - 16);
    CombatBehaviorThread* pSavedThread = *reinterpret_cast<CombatBehaviorThread**>(pFrame);
    uint64_t uiSavedStackIndex = *reinterpret_cast<uint64_t*>(pFrame + 8);
    apThread->Stack.uiSize -= 16;

    CombatBehaviorThread* pContextThread = apThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);

    CombatBehaviorContextAcquireObject_Exit(pContextThread->Stack.pBuffer + pFrames[apThread->ContextPtr.uiStackIndex].uiOffset);

    uint32_t uiMemberSize = (BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject()->uiMemberSize + 3) & 0xFFFFFFFC;
    uint32_t uiFrameSize = uiMemberSize + 104;

    CombatBehaviorContextAcquireObject_dtor(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiFrameSize));

    uint32_t uiPaddedFrameSize = (uiFrameSize + 3) & 0xFFFFFFFC;
    uint32_t* pStackSize = &apThread->Stack.uiSize;

    *pStackSize -= uiPaddedFrameSize;
    apThread->ContextPtr.pThread = pSavedThread;
    apThread->ContextPtr.uiStackIndexAndPad = uiSavedStackIndex;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextAcquireObject

// @f4 0x1410d7e70  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit {
extern void CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit(void*, void* apThread)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorAcquireFurniture(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Exit

// @f4 0x1410d7e80  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit {
struct CombatBehaviorThread;
struct Object2;
struct TBO_InstanceData;
struct NiRefObject;

struct CombatBehaviorThread
{
    void* Stack_pBuffer; // +0x0
    uint8_t pad8[0x4];
    int Stack_uiSize; // +0xc
};

struct Object2
{
    NiRefObject* m0; // +0x0
    uint8_t pad8[0x10];
    TBO_InstanceData* m18; // +0x18
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit(void* apArg1, CombatBehaviorThread* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->Stack_pBuffer + ((unsigned __int64)(unsigned int)(apArg2->Stack_uiSize - 0x48)));
    if (sub->m18 != 0)
    {
        TBO_InstanceData* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->uiRefCount);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        NiRefObject* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m_uiRefCount) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->Stack_uiSize += -0x48;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Exit

// @f4 0x1410d7ee0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit {
extern "C" void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(void* self);

struct Cls_1410d7ee0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct RefObj_1410d7ee0 {
    void** vtable;
    volatile long refCount;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit(void* self, CombatBehaviorThread* apThread)
{
    Cls_1410d7ee0* obj = reinterpret_cast<Cls_1410d7ee0*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x20));
    RefObj_1410d7ee0* p = static_cast<RefObj_1410d7ee0*>(obj->ptr18);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(void*)>(p->vtable[1])(p);
        }
    }
    BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_dtor(obj);
    apThread->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Exit

// @f4 0x1410d7f30  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit(TargetObject* self, TargetObject* apThread) {
    uint32_t size = apThread->unk_field_2;
    void* base = apThread->unk_field_0;

    size -= 8;
    void* target_ptr = (uint8_t*)base + size;

    CombatBehaviorFollowPath_dtor(target_ptr);

    apThread->unk_field_2 -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Exit

// @f4 0x1410d7f60  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Exit {
// src: RTTI
class CombatBehaviorUseTurret;

template<typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

// Virtual slot 3: decrements the signed child counter at +0x0C of the given
// node by 8. Named after the identical twin bound at 0x14086fe70.
// src: reasoned name
template<typename T>
void CombatBehaviorTreeNodeObjectBase<T>::ShrinkChildCount(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -8;
}

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::ShrinkChildCount(void* node);
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Exit

// @f4 0x1410d7f70  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail {
struct ScrapStackEntry_1410d7f70
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410d7f70
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410d7f70* heap;
        ScrapStackEntry_1410d7f70 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410d7f70* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410d7f70& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410d7f70 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail

// @f4 0x1410d7fe0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextAcquireObject

// @f4 0x1410d80c0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_AIProcess {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess;
extern unsigned char CombatBehaviorTreeConditionalNode_type_AIProcess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess();

void* CombatBehaviorTreeConditionalNode_GetClassType_AIProcess()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess = CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_AIProcess, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_AIProcess);
    }
    return CombatBehaviorTreeConditionalNode_type_AIProcess;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_AIProcess

// @f4 0x1410d8120  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextAcquireObject

// @f4 0x1410d8180  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireFurniture

// @f4 0x1410d81e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType

// @f4 0x1410d8240  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType

// @f4 0x1410d82a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType

// @f4 0x1410d8300  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType

// @f4 0x1410d8360  game/ai/combat/CombatBehaviorAcquire.h:224
namespace ns_CombatAcquireSearchDebugData_GetClassType {
extern uint32_t CombatAcquireSearchDebugData_GetClassType_local_static_guard, CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern const char str_CombatAcquireSearchDebugData[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetClassType() {
    if (!(CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAcquireSearchDebugData);
    }
    return CombatAcquireSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatAcquireSearchDebugData_GetClassType

// @f4 0x1410d83f0  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAcquireObject {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d8440  bscore/BSTArray.inl:519
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8450  bscore/BSTArray.inl:519
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8460  bscore/BSTArray.inl:519
__int64 BSTArray_GetFirst_CombatBehaviorFindObject(const __int64* value)
{
    return *value;
}

// @f4 0x1410d8470  shared/tesforms/world/BGSLoadedReferenceCollection.h:125
// BGSLoadedReferenceCollection_GetFurnitureMap: returns address 0x188 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BGSLoadedReferenceCollection_GetFurnitureMap(void* self) { return (char*)self + 0x188; }

// @f4 0x1410d8480  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d84a0  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextAcquireObject

// @f4 0x1410d84d0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_AIProcess {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess;
extern unsigned char CombatBehaviorTreeConditionalNode_type_AIProcess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess();

void* CombatBehaviorTreeConditionalNode_GetType_AIProcess()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess = CombatBehaviorTreeConditionalNode_local_static_guard_AIProcess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_AIProcess, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_AIProcess);
    }
    return CombatBehaviorTreeConditionalNode_type_AIProcess;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_AIProcess

// @f4 0x1410d8530  game/ai/combat/CombatBehaviorTreeNode.h:230
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextAcquireObject()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextAcquireObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
}

// @f4 0x1410d8590  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireFurniture | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType

// @f4 0x1410d85f0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireItem | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType

// @f4 0x1410d8650  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType

// @f4 0x1410d86b0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFollowPath | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType

// @f4 0x1410d8710  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUseTurret | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType

// @f4 0x1410d8770  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAcquireObject {
struct CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410d8770
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals > > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*Value.Expression.Operand1.Function)() == Value.Expression.Operand2;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextAcquireObject

// @f4 0x1410d87e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_float_BSScrapArrayAllocator

// @f4 0x1410d8820  game/ai/combat/CombatBehaviorAcquire.h:79
namespace ns_CombatBehaviorContextAcquireObject_IsFurniture {
class CombatBehaviorContextAcquireObject
{
public:
    bool IsFurniture() const;

    uint64_t unk00;
    TESForm* object;        // 0x08
};

// Condition of the combat behavior tree: the object to acquire has the form type 0x2a or 0x37.
bool CombatBehaviorContextAcquireObject::IsFurniture() const
{
    if (object)
    {
        const int formType = object->cFormType;
        if (formType == 0x2a || formType == 0x37)
            return true;
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_IsFurniture

// @f4 0x1410d8a90  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned __int64 u18;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorFindObject_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x20;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	}
	CombatBehaviorFindObject_LoadGame((Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame

// @f4 0x1410d8b00  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t newOffset = apThread->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->offset0c;
    apThread->offset0c = newOffset;
    void* dst = apThread->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(dst);
    }
    void* dst2 = apThread->data + apThread->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame

// @f4 0x1410d8b60  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame {
// The byte buffer grown by this node's slot-7 handler: a data pointer, a
// capacity and a byte count, plus an offset used by the child update.
struct TurretNodeBuffer {
    char* data;
    uint32_t capacity;
    uint32_t size;
    char reserved[0x110];
    uint32_t childOffset;
};

void CombatBehaviorStack_CheckBuffer(TurretNodeBuffer* buffer, uint32_t count);
void AITimer_LoadGame(void* target, void* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame(void* /*self*/, TurretNodeBuffer* apThread, void* apLoadGameBuffer)
{
    uint32_t oldSize = apThread->size;
    uint32_t newSize = oldSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    uint32_t prevSize = apThread->size;
    apThread->size = newSize;

    int* entry = reinterpret_cast<int*>(apThread->data + prevSize);
    if (entry) {
        entry[0] = static_cast<int>(0xff7fffff);
        entry[1] = static_cast<int>(0xff7fffff);
    }

    void* child = apThread->data + apThread->childOffset;
    AITimer_LoadGame(child, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame

// @f4 0x1410d8bc0  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d8d00  game/ai/combat/CombatBehaviorAcquire.h:80
namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject {
    struct CombatBehaviorContextAcquireObject { unsigned char unknown[0x48]; float value;
    bool QHasSecondaryObject() const;
};

bool CombatBehaviorContextAcquireObject::QHasSecondaryObject() const
{
    return !(value < 0.0f);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject

// @f4 0x1410d8d10  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextAcquireObject |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextAcquireObject = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject

// @f4 0x1410d8e10  game/ai/combat/CombatBehaviorAcquire.h:75
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* CombatBehaviorContextAcquireObject_QObject(void* value)
{
    return value;
}

// @f4 0x1410d8e60  game/ai/combat/CombatBehaviorAcquire.h:76
// Same code as 0x1425d6290 (matched). Original name unknown.

void* CombatBehaviorContextAcquireObject_QSecondaryObject(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}

// @f4 0x1410d8e70  game/ai/combat/CombatBehaviorAcquire.h:89
namespace ns_CombatBehaviorContextAcquireObject_RetrievePath {
struct RefCounted {
    void* vtable;
    long refCount;
};

struct Holder {
    uint64_t unk00[12];
    RefCounted* ptr;
};

extern "C" RefCounted** CombatBehaviorContextAcquireObject_RetrievePath(Holder* self, RefCounted** out)
{
    RefCounted* p = self->ptr;
    *out = p;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    RefCounted* old = self->ptr;
    *out = p;
    if (old != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(old->vtable);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
        }
    }
    return out;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_RetrievePath

// @f4 0x1410d8ed0  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(void* self, void* arg);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject(void* self, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(base, apSaveGameBuffer);
    CombatAcquireObject_SaveGame(base, apSaveGameBuffer);
    CombatAcquireObject_SaveGame(base + 0x30, apSaveGameBuffer);
    void* v = *reinterpret_cast<void**>(base + 0x60);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, v);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d8f20  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame {
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t CombatAcquireObject_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame(uint64_t self, uint64_t apThread, uint64_t apSaveGameBuffer)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apThread);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value3);
    return CombatAcquireObject_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame

// @f4 0x1410d8f60  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame {
// Combat object save: writes the packed object state into a save buffer.
extern "C" void CombatObjectT_Save_CombatObject(void* apSaveBuffer, unsigned __int64 aObject);
// CombatAcquireObject::SaveGame  // src: PDB 1.10.155
extern "C" void CombatAcquireObject_SaveGame(void* apObject, void* apSaveBuffer);
// AITimer::SaveGame  // src: PDB 1.10.155
extern "C" void AITimer_SaveGame(void* apTimer, void* apSaveBuffer);

// Combat behavior thread: script stack used by the behavior tree nodes.
struct CombatBehaviorThread
{
    unsigned char* pBuffer;         // 0x00
    char pad[0x120 - sizeof(void*)];
    unsigned int uiStackPosition;   // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame(void*, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    unsigned char* pNodeData = &apThread->pBuffer[apThread->uiStackPosition];

    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *(unsigned __int64*)pNodeData);
    CombatAcquireObject_SaveGame(pNodeData + 8, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x40, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x38, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame

// @f4 0x1410d8fb0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorFindObject_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorFindObject_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x1410d8fd0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorFollowPath_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame

// @f4 0x1410d8ff0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame {
struct Context;
struct Arg;

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    AITimer_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame

// @f4 0x1410d9010  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextAcquireObject(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextAcquireObject

// @f4 0x1410d90d0  game/ai/combat/CombatBehaviorAcquire.h:82
namespace ns_CombatBehaviorContextAcquireObject_SetObject {
struct CombatAcquireObject;
struct CombatBehaviorContextAcquireObject;


struct CombatAcquireObject
{
	unsigned int u0;
	char pad04[0x4];
	BGSObjectInstance k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int fAngle;
};

struct BGSObjectInstance
{
	char data[0x10];
};

struct CombatBehaviorContextAcquireObject
{
	unsigned int u0;
	char pad04[0x4];
	BGSObjectInstance k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int Object_fAngle;
    void SetObject(CombatAcquireObject* apArg1);
};

void BGSObjectInstance_operator_assign(void*, void*);

void CombatBehaviorContextAcquireObject::SetObject(CombatAcquireObject* arObject)
{
	u0 = arObject->u0;
	BGSObjectInstance_operator_assign(&k8, &arObject->k8);
	u18 = arObject->u18;
	u1c = arObject->u1c;
	u20 = arObject->u20;
	u24 = arObject->u24;
	unsigned int u282 = arObject->fAngle;
	Object_fAngle = u282;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SetObject

// @f4 0x1410d9130  game/ai/combat/CombatBehaviorAcquire.h:83
namespace ns_CombatBehaviorContextAcquireObject_SetSecondaryObject {
struct CombatAcquireObject;
struct CombatBehaviorContextAcquireObject;

struct BGSObjectInstance
{
	char data[0x10];
};

struct CombatAcquireObject
{
	unsigned int hRef;
	char pad04[0x4];
	BGSObjectInstance Object;
	unsigned int fRadius;
	unsigned int Location_x;
	unsigned int Location_y;
	unsigned int Location_z;
	unsigned int fAngle;
};


struct CombatBehaviorContextAcquireObject
{
	char pad00[0x30];
	unsigned int SecondaryObject_hRef;
	char pad34[0x4];
	BGSObjectInstance SecondaryObject_Object;
	unsigned int SecondaryObject_fRadius;
	unsigned int SecondaryObject_Location_x;
	unsigned int SecondaryObject_Location_y;
	unsigned int SecondaryObject_Location_z;
	unsigned int SecondaryObject_fAngle;
    void SetSecondaryObject(CombatAcquireObject* apArg1);
};

void BGSObjectInstance_operator_assign(void*, void*);

void CombatBehaviorContextAcquireObject::SetSecondaryObject(CombatAcquireObject* arObject)
{
	SecondaryObject_hRef = arObject->hRef;
	BGSObjectInstance_operator_assign(&SecondaryObject_Object, &arObject->Object);
	SecondaryObject_fRadius = arObject->fRadius;
	SecondaryObject_Location_x = arObject->Location_x;
	SecondaryObject_Location_y = arObject->Location_y;
	SecondaryObject_Location_z = arObject->Location_z;
	unsigned int u282 = arObject->fAngle;
	SecondaryObject_fAngle = u282;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_SetSecondaryObject

// @f4 0x1410d93f0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap {
struct Entry {
    uint8_t unk00[0x68];
};

struct EntryArray {
    Entry* data;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t itemSize);

void BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap(EntryArray* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Entry temp;
    Entry* data = array->data;
    BSTArrayInternal_SwapElements(&data[aiIndex1], &data[aiIndex2], &temp, sizeof(Entry));
}
}   // namespace ns_BSTArray_CombatBehaviorFindObject_ObjectData_BSTArrayHeapAllocator_Swap

// @f4 0x1410d9430  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap {
void BSTArrayInternal_SwapElements(void* a, void* b, void* buffer, uint32_t size);

void BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap(void* apItem1, void* apItem2)
{
    uint8_t tempBuffer[0x68];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_CombatBehaviorFindObject_ObjectData_104_Swap

// @f4 0x1410d9450  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireFurniture_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update(BehaviorThread* apThread)
{
    CombatBehaviorAcquireFurniture_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Update

// @f4 0x1410d9460  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireItem_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update(BehaviorThread* apThread)
{
    CombatBehaviorAcquireItem_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Update

// @f4 0x1410d9470  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindObject_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Update

// @f4 0x1410d9480  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update(BehaviorThread* apThread)
{
    CombatBehaviorFollowPath_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Update

// @f4 0x1410d9490  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorUseTurret_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update(BehaviorThread* apThread)
{
    CombatBehaviorUseTurret_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Update

// @f4 0x1410d94a0  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
unsigned char CombatBehaviorContextAcquireObject_CheckObject(void*, void*);
void CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(void*);

void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject(void* apArg1, void* apThread, Object* apContext)
{
    void* value = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = apThread;
    if ((CombatBehaviorContextAcquireObject_CheckObject(apContext, apContext)) == 0 || (CombatBehaviorContextAcquireObject_CheckObject(apContext, &apContext->m30)) == 0)
    {
        CombatBehaviorContext_CombatBehaviorContextAcquireObject_Fail(apContext);
    }
    CombatBehaviorController_pCurrentThread = value;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAcquireObject

// @f4 0x1410d9510  game/ai/combat/CombatBehaviorTreeNode.inl:231
// CombatBehaviorTreeConditionalNode_Validate_AIProcess: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_AIProcess(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410d9520  game/ai/combat/CombatBehaviorTreeNode.inl:231
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAcquireObject(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410d9530  game/ai/combat/CombatBehaviorTreeNode.inl:319
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAcquireObject(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410d9540  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate {
class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_Validate

// @f4 0x1410d9550  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1410d9560  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate {
class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_Validate

// @f4 0x1410d9570  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate {
class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_Validate

// @f4 0x1410d9580  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate {
class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_Validate

// @f4 0x142abc550  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAcquire

// @f4 0x142abc580  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAcquire()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abc590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire

// @f4 0x142abc5a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire

// @f4 0x142abc5b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire

// @f4 0x142abc5c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire

// @f4 0x142abc5d0  game/ai/combat/CombatBehaviorAcquire.cpp:82
namespace ns_init_AcquireObjectTimerKey {
extern char str_AcquireObjectTimer;

extern KeyObject AcquireObjectTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_AcquireObjectTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_AcquireObjectTimerKey() {
    CombatBlackboardMemberBase_ctor(&AcquireObjectTimerKey, &str_AcquireObjectTimer);
    AcquireObjectTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &AcquireObjectTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_AcquireObjectTimerKey);
}
}   // namespace ns_init_AcquireObjectTimerKey

// @f4 0x142abc650  game/ai/combat/CombatBehaviorAcquire.cpp:138
namespace ns_init_AcquireObjectTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAcquireObject {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAcquireObject AcquireObjectTree;
// vtable of CombatBehaviorTreeAcquireObject (src: RTTI)
extern const void* const CombatBehaviorTreeAcquireObject_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_AcquireObjectTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "AcquireObject": dynamic initializer of the global CombatBehaviorTreeAcquireObject
void InitCombatBehaviorTreeAcquireObject()
{
    CombatBehaviorTree_ctor(&AcquireObjectTree, "AcquireObject");
    AcquireObjectTree.vtable = CombatBehaviorTreeAcquireObject_vftable;
    atexit_atonexit(atexit_AcquireObjectTree);
}
}   // namespace ns_init_AcquireObjectTree

// @f4 0x142abc690  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float DEG_15_CombatBehaviorAcquire;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorAcquire()
{
    DEG_15_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorAcquire

// @f4 0x142abc6b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorAcquire {
extern float DEG_TO_RAD_CombatBehaviorAcquire;
extern float DEG_1_CombatBehaviorAcquire;

void init_DEG_1_CombatBehaviorAcquire()
{
    DEG_1_CombatBehaviorAcquire = DEG_TO_RAD_CombatBehaviorAcquire;
}
}   // namespace ns_init_DEG_1_CombatBehaviorAcquire

// @f4 0x142abc6d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorAcquire[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAcquire()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorAcquire, 0);
}

// @f4 0x142abc6e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire {
extern float fHk2BSScaleSC_CombatBehaviorAcquire;
extern float fBS2HkScaleSC_CombatBehaviorAcquire;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire()
{
    fBS2HkScaleSC_CombatBehaviorAcquire = 1.0f / fHk2BSScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAcquire

// @f4 0x142abc700  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire {
extern float DEG_15_CombatBehaviorAcquire;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorAcquire;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorAcquire = DEG_15_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAcquire

// @f4 0x142abc720  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_CombatBehaviorAcquire;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorAcquire = DEG_15_CombatBehaviorAcquire;
}

// @f4 0x142abc740  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float fSmallAngleS_CombatBehaviorAcquire;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire()
{
    fSmallAngleS_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAcquire

// @f4 0x142abc760  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire {
extern float DEG_1_CombatBehaviorAcquire;
extern float fSmallAngleSpeedS_CombatBehaviorAcquire;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire()
{
    fSmallAngleSpeedS_CombatBehaviorAcquire = DEG_1_CombatBehaviorAcquire;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAcquire

// @f4 0x142abc780  game/ai/combat/CombatBehaviorAcquire.cpp:1221
namespace ns_init_registerCombatAcquireSearchDebugData {
struct GlobalObject;
extern GlobalObject registerCombatAcquireSearchDebugData;
void AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(GlobalObject* object);
void atexit_registerCombatAcquireSearchDebugData();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAcquireSearchDebugData()
{
    AutoRegisterCombatObject_CombatAcquireSearchDebugData_ctor(&registerCombatAcquireSearchDebugData);
    return atexit_atonexit(atexit_registerCombatAcquireSearchDebugData);
}
}   // namespace ns_init_registerCombatAcquireSearchDebugData

// @f4 0x142abc7a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire {
extern float fBS2HkScaleSC_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorAcquire;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorAcquire;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire()
{
	vBS2HkScaleSC_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorAcquire = fBS2HkScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAcquire

// @f4 0x142abc7d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire {
extern float fHk2BSScaleSC_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorAcquire;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorAcquire;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire()
{
	vHk2BSScaleSC_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorAcquire = fHk2BSScaleSC_CombatBehaviorAcquire;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAcquire

// @f4 0x142beb790
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142beb7f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAcquire

// @f4 0x142beb800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAcquire

// @f4 0x142beb810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorAcquire

// @f4 0x142beb820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAcquire

// @f4 0x142beb830
namespace ns_atexit_AcquireObjectTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_AcquireObjectTimerKey() { CombatBlackboardMemberBase_dtor(&AcquireObjectTimerKey); }
}   // namespace ns_atexit_AcquireObjectTimerKey

// @f4 0x142beb840
namespace ns_atexit_AcquireObjectTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_AcquireObjectTree() { CombatBehaviorTree_dtor(&AcquireObjectTree); }
}   // namespace ns_atexit_AcquireObjectTree

// @f4 0x142beb850
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject, 0, BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAcquireObject

// @f4 0x142beb8b0
namespace ns_atexit_registerCombatAcquireSearchDebugData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatAcquireSearchDebugData;

void atexit_registerCombatAcquireSearchDebugData()
{
    registerCombatAcquireSearchDebugData = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatAcquireSearchDebugData

// @f4 0x142beb8c0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_AIProcess {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_AIProcess;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_AIProcess() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_AIProcess); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_AIProcess

// @f4 0x142beb8d0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAcquireObject

// @f4 0x142beb8e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireFurniture); }

// @f4 0x142beb8f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireItem

// @f4 0x142beb900
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindObject

// @f4 0x142beb910
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFollowPath

// @f4 0x142beb920
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUseTurret

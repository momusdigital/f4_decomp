// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "shared/Collector.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/HandleTarget.h"
#include "shared/Form.h"
#include "TESForm.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpSolverInfo.h"
#include "types/RagdollFurnitureModifier.h"
#include "types/HavokFileStreambufReader.h"
#include "enums/BSContainer.h"

// @f4 0x140633160  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* HavokStream_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140633180  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool HavokStream_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::HavokStream_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406331c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* HavokStream_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406331d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HavokStream_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HavokStream_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HavokStream_lambda_3917b636_operator_call

// @f4 0x140633220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HavokStream_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool HavokStream_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_HavokStream_lambda_4b841932_operator_call

// @f4 0x1406333f0  shared/havok/HavokStream.cpp:654
namespace ns_HavokSystem_Kill {
// The global object.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVtbl
{
    void (*m_pfn0)(void* aSelf, int aFlag);  // 0x00
};

// The object.  src: reasoned name
struct Object
{
    ObjectVtbl* m_pVtbl;  // 0x00
};

// Resets the input state.  src: reasoned name
extern "C" void AIProcess_ReleaseDefaultPoseBoundShape();

// Finalises the shutdown.  src: reasoned name
extern "C" void BSHavok_KillSDM();

// Releases the global object and finalises.
// src: reasoned name
void HavokSystem_Kill()
{
    Object* obj = (Object*)BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;
    if (obj != NULL)
    {
        obj->m_pVtbl->m_pfn0(obj, 0);
        BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier = NULL;
    }

    AIProcess_ReleaseDefaultPoseBoundShape();
    BSHavok_KillSDM();
}
}   // namespace ns_HavokSystem_Kill

// @f4 0x140633430  shared/havok/HavokStream.cpp:546
// Does nothing (an empty override or callback).
void HavokSystem_SetupEventSinks()
{
}

// @f4 0x140633440  shared/havok/HavokStream.cpp:591
// Does nothing (an empty override or callback).
void HavokSystem_ApplyINISettings()
{
}

// @f4 0x140633450  shared/havok/HavokStream.cpp:631
namespace ns_HavokSystem_ApplyEditorData {
class BGSCollisionLayer;

struct CollisionLayerArray
{
    BGSCollisionLayer** begin() { return uiSize ? ppData : 0; }
    BGSCollisionLayer** end() { return uiSize ? ppData + uiSize : 0; }

    BGSCollisionLayer** ppData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

class TESDataHandler
{
public:
    uint8_t pad00[0xd28];
    CollisionLayerArray CollisionLayerA;
};

class bhkCollisionFilter
{
public:
    uint8_t pad00[0x3a0];
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

extern float fJumpMoveBase_uValue_str;
extern float fJumpMoveMult_uValue_str;
extern float fJumpFallVelocityMin_uValue_str;
extern float bhkCharacterController_fJumpMoveBase;
extern float bhkCharacterController_fJumpMoveMult;
extern float bhkCharacterController_fJumpFallVelocityMin;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

struct ApplyEditorDataFunctor
{
    uint64_t ullTriggerMask;
    void* pSensorMask;
};

int HavokSystem_ApplyEditorDataFunctor_operator_call(ApplyEditorDataFunctor* apFunctor, BGSCollisionLayer* apLayer);

namespace HavokSystem
{
    // src: PC_PDB_2019 0x140633450
    void ApplyEditorData()
    {
        ApplyEditorDataFunctor func;
        func.ullTriggerMask = 0;
        func.pSensorMask = 0;

        bhkCharacterController_fJumpMoveBase = fJumpMoveBase_uValue_str;
        bhkCharacterController_fJumpMoveMult = fJumpMoveMult_uValue_str;
        bhkCharacterController_fJumpFallVelocityMin = fJumpFallVelocityMin_uValue_str;

        CollisionLayerArray& rLayers = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CollisionLayerA;
        BGSCollisionLayer** pIter = 0;
        if (rLayers.uiSize != 0)
            pIter = rLayers.ppData;
        BGSCollisionLayer** pEnd = (rLayers.uiSize == 0) ? 0 : rLayers.ppData + rLayers.uiSize;
        if (pIter != pEnd)
        {
            do
            {
                if (*pIter && !HavokSystem_ApplyEditorDataFunctor_operator_call(&func, *pIter))
                    break;
                ++pIter;
            } while (pIter != pEnd);
            BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->ullTriggerMask = func.ullTriggerMask;
            BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->pSensorMask = func.pSensorMask;
        }
        else
        {
            BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->ullTriggerMask = 0;
            BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->pSensorMask = 0;
        }
    }
}
}   // namespace ns_HavokSystem_ApplyEditorData

// @f4 0x140633590  shared/havok/HavokStream.cpp:668
uint64_t bhkMultithreadedSystem_QMaxNumHavokJobThreads(uint64_t);
uint64_t BSHavok_SetHavokStackSize(uint64_t, uint32_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;

void HavokSystem_HavokStackFunc(uint64_t apThread, uint32_t auiThreadNum)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
    const uint64_t callResult1 = bhkMultithreadedSystem_QMaxNumHavokJobThreads(value1);
    if (!(auiThreadNum >= static_cast<uint32_t>(callResult1))) {
        BSHavok_SetHavokStackSize(apThread, 0x32000, static_cast<uint32_t>(static_cast<uint64_t>(auiThreadNum) + 0x1));
        return;
    }
    return;
}

// @f4 0x1406335e0  shared/havok/HavokStream.cpp:855
namespace ns_HavokStream_ConvertFileForTargetPlatform {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSStream_vftable;
extern int (*imp_strncpy_s)(char*, size_t, const char*, size_t);

struct NiObject
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    uint32_t m_uiRefCount;
};

struct Stream
{
    void* vptr;
    uint32_t unk08;
    char name[64];
    uint8_t unk4c[0x40];
    char name2[64];
    uint8_t unkcc[0x294];
    NiObject** firstObject;
    uint8_t unk368[0x390];
    uint8_t* table;
    NiObject* root;
    uint8_t unk708[8];
};

void NiStream_ctor(Stream* stream);
bool BSStream_Load_char(Stream* stream, const char* path);
void NiStream_InsertObject(Stream* stream, NiObject* object);
int bhkStream_GetSaveTargetLayout();
void bhkStream_SetSaveTargetLayout(int layout);
bool BSStream_Save_char(Stream* stream, const char* path);
void BSTScatterTableBase_dtor_NiObjectNET(void* table);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);
void NiStream_dtor(Stream* stream);
void BSTArrayHeapAllocator_dtor(void* memory);

static inline void DecRef(NiObject* object)
{
    long remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
        object->Release();
}

bool HavokStream_ConvertFileForTargetPlatform(const char* apInputFilenameAndPath, const char* apOutputFilenameAndPath, int aOutputLayout)
{
    Stream inStream;
    NiStream_ctor(&inStream);
    void* vtable = &BSStream_vftable;
    inStream.table = 0;
    inStream.root = 0;
    bool result = false;
    inStream.vptr = vtable;
    inStream.root = 0;

    if (apOutputFilenameAndPath != 0) {
        if (BSStream_Load_char(&inStream, apInputFilenameAndPath)) {
            NiObject* object = *inStream.firstObject;
            if (object != 0) {
                _InterlockedIncrement(&object->m_uiRefCount);

                Stream outStream;
                NiStream_ctor(&outStream);
                vtable = &BSStream_vftable;
                outStream.root = 0;
                outStream.table = 0;
                outStream.vptr = vtable;
                imp_strncpy_s(outStream.name, 64, inStream.name, 63);
                imp_strncpy_s(outStream.name2, 64, inStream.name2, 63);
                NiStream_InsertObject(&outStream, object);
                int previousLayout = bhkStream_GetSaveTargetLayout();
                bhkStream_SetSaveTargetLayout(aOutputLayout);
                result = BSStream_Save_char(&outStream, apOutputFilenameAndPath);
                bhkStream_SetSaveTargetLayout(previousLayout);

                uint8_t* tableB = outStream.table;
                vtable = &BSStream_vftable;
                outStream.vptr = vtable;
                if (tableB != 0) {
                    BSTScatterTableBase_dtor_NiObjectNET(tableB + 8);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, tableB, 0);
                }
                NiObject* rootB = outStream.root;
                outStream.table = 0;
                if (rootB != 0)
                    DecRef(rootB);
                NiStream_dtor(&outStream);

                DecRef(object);
            }
        }
    }

    uint8_t* tableA = inStream.table;
    NiObject* rootA = inStream.root;
    inStream.vptr = vtable;
    if (tableA != 0) {
        BSTScatterTableBase_dtor_NiObjectNET(tableA + 8);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, tableA, 0);
    }
    rootA = inStream.root;
    inStream.table = 0;
    if (rootA != 0)
        DecRef(rootA);
    NiStream_dtor(&inStream);
    return result;
}
}   // namespace ns_HavokStream_ConvertFileForTargetPlatform

// @f4 0x140633860  shared/havok/HavokStream.cpp:700
namespace ns_HavokFileStreambufReader_dtor {
class BSFile {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char HavokFileStreambufReader_vftable[];
extern unsigned char hkBaseObject_vftable[];

uint64_t HavokFileStreambufReader_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(HavokFileStreambufReader_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    reinterpret_cast<BSFile*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
}
}   // namespace ns_HavokFileStreambufReader_dtor

// @f4 0x1406338b0  shared/havok/HavokStream.cpp:714
namespace ns_HavokFileStreambufReader_read {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufReader_read(HavokFileStreambufReader* self, uint64_t apBuf, uint64_t aiBytes)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pFile);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoRead(apBuf, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBytes))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace ns_HavokFileStreambufReader_read

// @f4 0x1406338e0  shared/havok/HavokStream.cpp:726
namespace ns_HavokFileStreambufReader_seek {
struct BSFile
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    BSFile* object;
};

int* HavokFileStreambufReader_seek(ObjectHolder* holder, int* result, int aiOffset, int aeWhence)
{
    BSFile* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(aiOffset, aeWhence);
        *result = 0;
    }
    return result;
}
}   // namespace ns_HavokFileStreambufReader_seek

// @f4 0x140633920  shared/havok/HavokStream.cpp:744
namespace ns_HavokFileStreambufReader_tell {
struct BSFile {
    char pad00[0x60];
    int iAuxTrueFilePos;
    char pad64[0x11C];
    int filePos;
};

struct HavokFileStreambufReader {
    char pad00[0x10];
    BSFile* stream;
};

int HavokFileStreambufReader_tell(const HavokFileStreambufReader* self) {
    BSFile* stream = self->stream;
    if (stream) {
        int pos = stream->iAuxTrueFilePos;
        return pos == -1 ? stream->filePos : pos;
    }
    return 0;
}
}   // namespace ns_HavokFileStreambufReader_tell

// @f4 0x140633950  shared/havok/HavokStream.cpp:762
namespace ns_HavokFileStreambufReader_isOk {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t state;
};

uint8_t* HavokFileStreambufReader_isOk(const ObjectState* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace ns_HavokFileStreambufReader_isOk

// @f4 0x140633970  shared/havok/HavokStream.cpp:753
namespace ns_HavokFileStreambufReader_sysGetFileSize {
struct BSFile
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void unknown038();
    virtual void GetFileSize();
    virtual void Open();
    virtual void OpenByFilePointer();
    virtual int GetSize();
};

struct HavokFileStreambufReader
{
    uint8_t unknown000[0x10];
    BSFile* pFile;
};

int HavokFileStreambufReader_sysGetFileSize(HavokFileStreambufReader* outer)
{
    BSFile* object = outer->pFile;
    if (object != nullptr)
        return object->GetSize();
    return -1;
}
}   // namespace ns_HavokFileStreambufReader_sysGetFileSize

// @f4 0x140633990  shared/havok/HavokStream.cpp:773
namespace ns_HavokFileStreambufWriter_ctor {
struct HavokFileStreambufWriter;

struct HavokFileStreambufWriter
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	unsigned __int64 pFile;
	unsigned char bOwned;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* HavokFileStreambufWriter_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BSFile_ctor_char(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

HavokFileStreambufWriter* HavokFileStreambufWriter_ctor(HavokFileStreambufWriter* apThis, unsigned __int64 apName)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->bOwned = 1;
	apThis->pVtable = HavokFileStreambufWriter_vftable;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x1b0, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = BSFile_ctor_char(r1, apName, 1, 0x2800, 0);
	apThis->pFile = r2;
	return apThis;
	}
	apThis->pFile = 0;
	return apThis;
}
}   // namespace ns_HavokFileStreambufWriter_ctor

// @f4 0x140633a40  shared/havok/HavokStream.cpp:782
namespace ns_HavokFileStreambufWriter_dtor {
class BSFile {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char HavokFileStreambufWriter_vftable[];
extern unsigned char hkBaseObject_vftable[];

uint64_t HavokFileStreambufWriter_dtor(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(HavokFileStreambufWriter_vftable);
    if (!(value1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            reinterpret_cast<BSFile*>(value3)->Invoke(1);
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
            return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        }
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
        return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    }
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
}
}   // namespace ns_HavokFileStreambufWriter_dtor

// @f4 0x140633aa0  shared/havok/HavokStream.cpp:796
namespace ns_HavokFileStreambufWriter_write {
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, int64_t) = 0;
};

uint64_t HavokFileStreambufWriter_write(uint64_t self, uint64_t apBuf, uint64_t aiBytes)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t callResult1 = reinterpret_cast<NiBinaryStream*>(value1)->DoWrite(apBuf, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aiBytes))));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace ns_HavokFileStreambufWriter_write

// @f4 0x140633ad0  shared/havok/HavokStream.cpp:843
namespace ns_HavokFileStreambufWriter_flush {
// src: RTTI .?AVHavokFileStreambufWriter@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokFileStreambufWriter {
public:
    virtual void flush();  // vtable slot 6
};

// Does nothing in this class.
void HavokFileStreambufWriter::flush()
{
}
}   // namespace ns_HavokFileStreambufWriter_flush

// @f4 0x140633ae0  shared/havok/HavokStream.cpp:808
namespace ns_HavokFileStreambufWriter_seek {
struct BSFile
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void unknown038(int64_t index, int value);
};

struct ObjectHolder
{
    uint8_t unknown000[0x10];
    BSFile* object;
};

int* HavokFileStreambufWriter_seek(ObjectHolder* holder, int* result, int aiOffset, int aeWhence)
{
    BSFile* object = holder->object;
    *result = 1;
    if (object != NULL)
    {
        object->unknown038(aiOffset, aeWhence);
        *result = 0;
    }
    return result;
}
}   // namespace ns_HavokFileStreambufWriter_seek

// @f4 0x140633b20  shared/havok/HavokStream.cpp:826
// The stream state reached through the writer's +0x10 slot.  src: reasoned name
struct Inner
{
    uint8_t pad000[0x60];
    int32_t field60;    // +0x60
    uint8_t pad064[0x11c];
    int32_t field180;   // +0x180
};

// The writer holding the stream state.  src: reasoned name
struct Writer
{
    uint8_t pad000[0x10];
    Inner*  field10;    // +0x10
};

// Returns the stream's current position, or its stored position when unset.
// src: reasoned name
int32_t HavokFileStreambufWriter_tell(Writer* self)
{
    Inner* p = self->field10;
    if (p != NULL)
    {
        int32_t v = p->field60;
        if (v == -1)
            v = p->field180;
        return v;
    }
    return 0;
}

// @f4 0x140633b50  shared/havok/HavokStream.cpp:835
namespace ns_HavokFileStreambufWriter_isOk {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t state;
};

uint8_t* HavokFileStreambufWriter_isOk(const ObjectState* object, uint8_t* output)
{
    if (object->state != 0) {
        *output = (uint8_t)((const uint8_t*)object->state)[0x4c];
    } else {
        *output = 0;
    }
    return output;
}
}   // namespace ns_HavokFileStreambufWriter_isOk

// @f4 0x140633b70  game/ai/AIProcess.h:1380
void* HavokStream_lambda_ddc36cac_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140633b80  game/ai/AIProcess.h:1380
namespace ns_HavokStream_lambda_ddc36cac_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t HavokStream_lambda_ddc36cac_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_HavokStream_lambda_ddc36cac_operator_call

// @f4 0x140633bb0  game/ai/AIProcess.h:1395
namespace ns_HavokStream_lambda_07f928c4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t HavokStream_lambda_07f928c4_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_HavokStream_lambda_07f928c4_operator_call

// @f4 0x140633f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HavokStream_lambda_f5dbc928_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool HavokStream_lambda_f5dbc928_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_HavokStream_lambda_f5dbc928_operator_call

// @f4 0x140633f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HavokStream_lambda_197e5960_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HavokStream_lambda_197e5960_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HavokStream_lambda_197e5960_operator_call

// @f4 0x140634030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HavokStream_lambda_f8f481d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool HavokStream_lambda_f8f481d6_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HavokStream_lambda_f8f481d6_operator_call

// @f4 0x140634050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HavokStream_lambda_f8f481d6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool HavokStream_lambda_f8f481d6_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HavokStream_lambda_f8f481d6_helper_func_cdecl

// @f4 0x1406340a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HavokStream_lambda_39b16c98_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool HavokStream_lambda_39b16c98_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_HavokStream_lambda_39b16c98_operator_call

// @f4 0x1406340f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HavokStream_lambda_39b16c98_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HavokStream_lambda_39b16c98_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HavokStream_lambda_39b16c98_helper_func_cdecl

// @f4 0x1406341b0  game/ai/AIProcess.h:1441
namespace ns_HavokStream_lambda_dff7922e_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_HavokStream_lambda_dff7922e_operator_call

// @f4 0x1406341f0  game/ai/AIProcess.h:1453
namespace ns_HavokStream_lambda_010a5987_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int HavokStream_lambda_010a5987_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_HavokStream_lambda_010a5987_operator_call

// @f4 0x140634230  game/ai/AIProcess.h:1441
namespace ns_HavokStream_lambda_59c4bc86_operator_call {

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

uint32_t HavokStream_lambda_59c4bc86_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_HavokStream_lambda_59c4bc86_operator_call

// @f4 0x140634260  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_HavokSystem_ApplyEditorDataFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int HavokSystem_ApplyEditorDataFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && HavokSystem_ApplyEditorDataFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_HavokSystem_ApplyEditorDataFunctor

// @f4 0x140634340  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_char {
uint64_t hkMemoryRouter_easyFree(uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkDeallocate_char(uint64_t ptr)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    return hkMemoryRouter_easyFree(value3, ptr);
}
}   // namespace ns_hkDeallocate_char

// @f4 0x140634450  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_HavokStream {
uint64_t hkMapBase_reserve_uint64(uint64_t, uint64_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkMap_ctor_HavokStream(uint64_t self, uint64_t nelem)
{
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0xffffffffu;
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    if (static_cast<uint32_t>(nelem) == 0) {
        return self;
    }
    hkMapBase_reserve_uint64(self, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), static_cast<uint32_t>(nelem));
    return self;
}
}   // namespace ns_hkMap_ctor_HavokStream

// @f4 0x140634650  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_dtor {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct hkFileLine {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    hkFileLine* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_dtor();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(hkFileLine)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_dtor

// @f4 0x1406346c0  Havok/common/base/container/pointermap/hkMap.h:232
namespace ns_hkMap_dtor_uint64_hkMapOperations {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkMap_dtor_uint64_hkMapOperations(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkMap_dtor_uint64_hkMapOperations

// @f4 0x1406346f0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkMapBase_clearAndDeallocate_uint64(void* object, const unsigned char* data);
void hkMapBase_dtor_uint64(void* object);

void hkPointerMap_int_int_hkContainerHeapAllocator_dtor(void* object)
{
    hkMapBase_clearAndDeallocate_uint64(object, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(object);
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_dtor

// @f4 0x140634860  Havok/common/base/system/error/hkError.h:20
namespace ns_hkError_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkError_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkError_operator_new

// @f4 0x140634890  Havok/common/base/system/io/filesystem/hkFileSystem.h:29
namespace ns_hkFileSystem_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkFileSystem_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkFileSystem_operator_new

// @f4 0x1406348c0  Havok/common/base/system/io/writer/hkStreamWriter.h:20
namespace ns_hkStreamWriter_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkStreamWriter_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkStreamWriter_operator_new

// @f4 0x1406348f0  shared/havok/RagdollFurnitureListener.h:27
namespace ns_RagdollFurnitureModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t value);
};

struct ThreadContext
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* unknown058;
};

void RagdollFurnitureModifier_operator_delete(void* p)
{
    if (p == NULL)
        return;
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* virtualObject = context->unknown058;
    virtualObject->blockFree(p, 0x10);
}
}   // namespace ns_RagdollFurnitureModifier_operator_delete

// @f4 0x140634930  Havok/common/base/system/error/hkError.h:20
namespace ns_hkError_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct AllocatedBlock
{
    const void* vtable;
    uint16_t allocationFlags;
    uint16_t allocationSize;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    hkMemoryAllocator* slabAllocator;
    hkMemoryAllocator* largeAllocator;
    hkMemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
};

void hkError_operator_delete(AllocatedBlock* p, size_t nbytes)
{
    const uint16_t size = p->allocationSize;
    if (size != 0xffffu)
        nbytes = size;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockFree(p, static_cast<int32_t>(nbytes));
}
}   // namespace ns_hkError_operator_delete

// @f4 0x140634980  Havok/common/base/system/io/filesystem/hkFileSystem.h:29
namespace ns_hkFileSystem_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkFileSystem_operator_delete(uint64_t a2);
};

void Cls::hkFileSystem_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hkFileSystem_operator_delete

// @f4 0x1406349d0  Havok/common/base/system/io/reader/hkStreamReader.h:24
namespace ns_hkStreamReader_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkStreamReader_operator_delete(uint64_t a2);
};

void Cls::hkStreamReader_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hkStreamReader_operator_delete

// @f4 0x140634a20  Havok/common/base/system/io/writer/hkStreamWriter.h:20
namespace ns_hkStreamWriter_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hkStreamWriter_operator_delete(uint64_t a2);
};

void Cls::hkStreamWriter_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hkStreamWriter_operator_delete

// @f4 0x140634a70  Havok/physics/physics/dynamics/modifier/hknpModifier.h:127
namespace ns_hknpModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hknpModifier_operator_delete

// @f4 0x140634ae0  shared/havok/HavokStream.cpp:610
namespace ns_HavokSystem_ApplyEditorDataFunctor_operator_call {
// BSContainer::ForEachResult HavokSystem::`anonymous namespace'::ApplyEditorDataFunctor::operator()(TESForm* apForm)
// src: PC_PDB_2019 0x140634ae0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* pData;
};


class BGSCollisionLayer : public TESForm
{
public:
    unsigned __int64 GenerateBitField() const;
    char pad20[0x18];
    unsigned int uiCollisionIdx;  // +0x38
    unsigned int uiDebugColor;    // +0x3c
    unsigned int bTrigger : 1;    // +0x40 bit 0
    unsigned int bSensor : 1;     // +0x40 bit 1
    unsigned int uiFlagsRest : 30;
    char pad44[0x04];
    BSFixedString kName;          // +0x48
};

class bhkCollisionFilter
{
public:
    char pad000[0x1a0];
    unsigned __int64 pLayerBitfields[64]; // +0x1a0
    char pad3a0[0x10];
    BSFixedString pLayerNames[64];        // +0x3b0
    unsigned int pDebugColors[64];        // +0x5b0
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;      // bhkCollisionFilter::pinstanceS
extern unsigned __int64 bhkCollisionFilter_SetLayerData_ullLayerIndexCheckS;         // ullLayerIndexCheckS

struct LocalApplyEditorDataFunctor
{
    unsigned __int64 ullTriggerLayers; // +0x00
    unsigned __int64 ullSensorLayers;  // +0x08
    BSContainer::ForEachResult HavokSystem_ApplyEditorDataFunctor_operator_call(TESForm* apForm);
};

BSContainer::ForEachResult LocalApplyEditorDataFunctor::HavokSystem_ApplyEditorDataFunctor_operator_call(TESForm* apForm)
{
    BGSCollisionLayer* pLayer = static_cast<BGSCollisionLayer*>(apForm);
    unsigned int uiColor = pLayer->uiDebugColor;
    unsigned int uiIndex = pLayer->uiCollisionIdx;
    bhkCollisionFilter* pFilter = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
    unsigned __int64 ullBits = pLayer->GenerateBitField();
    if (uiIndex < 64)
    {
        if ((bhkCollisionFilter_SetLayerData_ullLayerIndexCheckS & (1ull << uiIndex)) == 0)
        {
            bhkCollisionFilter_SetLayerData_ullLayerIndexCheckS |= 1ull << uiIndex;
            pFilter->pLayerBitfields[uiIndex] = ullBits;
            pFilter->pDebugColors[uiIndex] = uiColor;
            pFilter->pLayerNames[uiIndex] = pLayer->kName;
        }
    }
    if (pLayer->bTrigger)
        ullTriggerLayers |= 1ull << pLayer->uiCollisionIdx;
    if ((unsigned char)pLayer->bSensor & 1)
        ullSensorLayers |= 1ull << pLayer->uiCollisionIdx;
    return BSContainer::kContinue;
}
}   // namespace ns_HavokSystem_ApplyEditorDataFunctor_operator_call

// @f4 0x140634bb0
namespace ns_HavokError_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void HavokError_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* HavokError_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    HavokError_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_HavokError_scalar_deleting_dtor

// @f4 0x140634c10
namespace ns_HavokFileStreambufReader_scalar_deleting_dtor {
// HavokFileStreambufReader_scalar_deleting_dtor: HavokFileStreambufReader, virtual function slot 0 (deleting destructor):
// deletes the owned stream when it owns it, becomes an hkBaseObject, then returns its memory
// to the thread's Havok allocator when bit 0 of a_flags asks for it.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void Unk_00();
    virtual void blockAlloc();
    virtual void BlockFree(void* a_block, unsigned int a_size);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct BSFile
{
    virtual void DeleteThis(unsigned int a_flags);
};


class HavokFileStreambufReader
{
public:
    virtual ~HavokFileStreambufReader() {}

    HavokFileStreambufReader* HavokFileStreambufReader_scalar_deleting_dtor(unsigned int a_flags);

    unsigned char pad08[0x2];
    unsigned short memSize;
    unsigned char pad0c[0x4];
    BSFile* stream;
    bool ownsStream;
};

HavokFileStreambufReader* HavokFileStreambufReader::HavokFileStreambufReader_scalar_deleting_dtor(unsigned int a_flags)
{
    this->HavokFileStreambufReader::~HavokFileStreambufReader();
    if (stream && ownsStream) {
        stream->DeleteThis(1);
    }
    reinterpret_cast<hkBaseObject*>(this)->hkBaseObject::~hkBaseObject();
    if (a_flags & 1) {
        unsigned int size = 0x20;
        if (memSize != 0xffff) {
            size = memSize;
        }
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->allocator->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_HavokFileStreambufReader_scalar_deleting_dtor

// @f4 0x140634ca0
namespace ns_HavokFileStreambufWriter_scalar_deleting_dtor {
struct HavokFileStreambufWriter;
class BSFile;
struct Result1;
class hkMemoryAllocator;

struct HavokFileStreambufWriter
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	BSFile* pFile;
	unsigned char bOwned;
};

class BSFile
{

public:
	virtual void V0(unsigned int);
};

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(HavokFileStreambufWriter*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* HavokFileStreambufWriter_vftable[];
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

HavokFileStreambufWriter* HavokFileStreambufWriter_scalar_deleting_dtor(HavokFileStreambufWriter* apThis, unsigned int auiArg1)
{
	apThis->pVtable = HavokFileStreambufWriter_vftable;
	if (apThis->bOwned)
	{
	BSFile* p102 = apThis->pFile;
	if (p102)
	{
	p102->V0(1);
	}
	}
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v1 = apThis->ua;
	unsigned int v2;
	v2 = 0x20;
	if ((unsigned short)v1 != 0xffff)
	{
	v2 = (unsigned short)v1;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(apThis, v2);
	}
	return apThis;
}
}   // namespace ns_HavokFileStreambufWriter_scalar_deleting_dtor

// @f4 0x140634d30
namespace ns_HavokStreambufFactory_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};


struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a Havok referenced object freed to the thread's heap with its
// recorded size)
hkReferencedObject* hkReferencedObject_ScalarDeletingDestructor(hkReferencedObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int numBytes = object->m_memSizeAndFlags == 0xffff ? sizeof(hkReferencedObject) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, numBytes);
    }
    return object;
}
}   // namespace ns_HavokStreambufFactory_scalar_deleting_dtor

// @f4 0x140634d90
namespace ns_RagdollFurnitureModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    hkMemoryAllocator* slabAllocator;
    hkMemoryAllocator* largeAllocator;
    hkMemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
};

struct RagdollFurnitureModifier
{
    const void* vtable;
    uint32_t referenceState;

    RagdollFurnitureModifier* RagdollFurnitureModifier_scalar_deleting_dtor(uint8_t flags);
};

extern RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;
extern const void* hknpModifier_vftable[];

RagdollFurnitureModifier* RagdollFurnitureModifier::RagdollFurnitureModifier_scalar_deleting_dtor(uint8_t flags)
{
    BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier = 0;
    vtable = hknpModifier_vftable;
    if (flags & 1)
    {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, sizeof(*this));
    }
    return this;
}
}   // namespace ns_RagdollFurnitureModifier_scalar_deleting_dtor

// @f4 0x140634de0
namespace ns_hkError_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkError_scalar_deleting_dtor

// @f4 0x140634e40
namespace ns_hkFileSystem_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkFileSystem_scalar_deleting_dtor

// @f4 0x140634ea0
namespace ns_hkStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStreamReader_scalar_deleting_dtor

// @f4 0x140634f00
namespace ns_hkStreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStreamWriter_scalar_deleting_dtor

// @f4 0x140634f60
namespace ns_hkWin32FileSystem_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkWin32FileSystem_scalar_deleting_dtor

// @f4 0x140634fc0
namespace ns_hknpModifier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

void* hknpModifier_scalar_deleting_dtor(hknpModifier* self, unsigned int flags)
{
    self->hknpModifier::~hknpModifier();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 8);
    }
    return self;
}
}   // namespace ns_hknpModifier_scalar_deleting_dtor

// @f4 0x140635090  shared/havok/HavokError.h:298
namespace ns_HavokError_KillArray {
// src: PC_PDB_2019 0x140635090

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;

    static void easyFree(hkMemoryAllocator& a, void* p);
};


class HavokError {
public:
    struct hkFileLine {
        char* pFile;
        int64_t iLine;
    };

protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray);
};

void HavokError::KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray) {
    for (int32_t i = 0; i < arArray.getSize(); ++i) {
        hkFileLine ap = arArray[i];
        hkMemoryRouter* pRouter = reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter::easyFree(*pRouter->m_heap, ap.pFile);
    }
}
}   // namespace ns_HavokError_KillArray

// @f4 0x140635100  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_RagdollFurnitureModifier {
struct RagdollFurnitureModifier
{
    virtual ~RagdollFurnitureModifier();
};

extern RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier;

void BSTSingletonSDM_KillSDM_RagdollFurnitureModifier()
{
    if (BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier)
    {
        BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier->~RagdollFurnitureModifier();
        BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_RagdollFurnitureModifier

// @f4 0x140635130  bscore/bstsingleton.h:128

extern RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>
struct RagdollFurnitureModifierSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void RagdollFurnitureModifierSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier_global) {
        BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier_global->~RagdollFurnitureModifier();
        BSTSingletonSDMBase_pinstanceS_RagdollFurnitureModifier_global = nullptr;
    }
}

// @f4 0x1406352c0  Havok/common/base/container/array/hkarray.inl:169
struct SixteenByteElementBuffer
{
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct BufferMemoryAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void FreeBlock(void* data, unsigned int bytes);
};

// src: reasoned name; clears a buffer and frees owned storage containing sixteen-byte elements.
void ClearAndFreeSixteenByteElementBuffer(
    SixteenByteElementBuffer* buffer, BufferMemoryAllocator* allocator)
{
    buffer->size = 0;
    if (buffer->capacityAndFlags >= 0) {
        unsigned int capacity = buffer->capacityAndFlags & 0x3fffffff;
        allocator->FreeBlock(buffer->data, capacity * 16);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int>(0x80000000u);
}

// @f4 0x140635380  shared/havok/HavokError.h:186
namespace ns_HavokError_assertMessage {
// Reports a Havok assertion through the engine's assert channel, naming the source file without its directory.

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSCoreMessage {
    // src: PC_PDB_2019 0x141b15de0
    void Assert(const char* file, unsigned int line, const char* format, ...);
}

// src: PC_PDB_2019 (class name)
class HavokError {
public:
    // src: PC_PDB_2019 0x140635380
    virtual void assertMessage(const char* what, int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 0x140635380
void HavokError::assertMessage(const char* apWhat, int aiID, const char* apDescription, const char* apFile, int aiLine)
{
    char pmsg[1024] = "";
    if (apWhat) {
        strcpy_s(pmsg, sizeof(pmsg), apWhat);
    }
    char temp[1024] = "";
    FormatTextBuffer(temp, sizeof(temp), " ID: 0x%X Message: ", aiID);
    strcat_s(pmsg, sizeof(pmsg), temp);
    if (apDescription) {
        strcat_s(pmsg, sizeof(pmsg), apDescription);
    }

    const char* fileName = 0;
    if (apFile) {
        const char* separator = strrchr(apFile, '\\');
        fileName = (separator && separator[1] != '\0') ? separator + 1 : 0;
    }
    BSCoreMessage::Assert(fileName ? fileName : apFile, aiLine, pmsg);
}
}   // namespace ns_HavokError_assertMessage

// @f4 0x140635490  Havok/physics/physics/dynamics/modifier/hknpModifier.h:241
namespace ns_hknpModifier_cacheDeactivatedCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBodyBase;
struct hknpCollisionCache;

class hknpModifier
{
public:
    virtual void cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                          hknpModifierSharedData const& sharedData,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x140635490
void hknpModifier::cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                            hknpModifierSharedData const& sharedData,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpCollisionCache const* cdCache)
{
}
}   // namespace ns_hknpModifier_cacheDeactivatedCallback

// @f4 0x1406354a0  Havok/physics/physics/dynamics/modifier/hknpModifier.h:248
namespace ns_hknpModifier_cacheReactivatedCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBodyBase;
class hknpCollisionCache;

class hknpModifier {
public:
    virtual void cacheReactivatedCallback(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x1406354a0
void hknpModifier::cacheReactivatedCallback(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpCollisionCache const* cdCache)
{
}
}   // namespace ns_hknpModifier_cacheReactivatedCallback

// @f4 0x1406354b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_HavokError_hkFileLine_clear {
// hkArrayBase_HavokError_hkFileLine_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_HavokError_hkFileLine_clear();
};

void Object::hkArrayBase_HavokError_hkFileLine_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_clear

// @f4 0x1406354c0  Havok/common/base/container/pointermap/hkpointermap.h:281
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_clear {
void hkMapBase_clear_uint64();

void hkPointerMap_int_int_hkContainerHeapAllocator_clear(void)
{
    hkMapBase_clear_uint64();
    return;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_clear

// @f4 0x1406354d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_HavokError {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_HavokError(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_HavokError

// @f4 0x140635530  shared/havok/HavokError.h:375
namespace ns_HavokError_disableReport {
extern "C" unsigned __int64 hkString_strDup(const char* apString);

class HavokError : public hkReferencedObject
{
public:
    struct hkFileLine
    {
        unsigned __int64 fileHash;
        int line;
    };

    hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;

    virtual void disableReport(const char* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635530
void HavokError::disableReport(const char* apFile, int aiLine)
{
    char pfile[128];
    char pext[32];
    _splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
    strcat_s(pfile, sizeof(pfile), pext);

    hkFileLine ap;
    ap.fileHash = hkString_strDup(pfile);
    ap.line = aiLine;
    m_disabledReports.pushBack(ap);
}
}   // namespace ns_HavokError_disableReport

// @f4 0x140635610  shared/havok/HavokError.h:98
namespace ns_HavokError_enableAll {
struct HavokError;

struct HavokError
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkMapBase_clear_uint64(void*);

void HavokError_enableAll(HavokError* apArg1)
{
    hkMapBase_clear_uint64(&apArg1->m20);
}
}   // namespace ns_HavokError_enableAll

// @f4 0x140635620  shared/havok/HavokError.h:346
namespace ns_HavokError_enableReport {
class HavokError : public hkError // src: PC_PDB_2019 0x140635620
{
public:
	struct hkFileLine
	{
		const char* m_file;
		int m_line;
	};

	virtual void disableReport(const char* apFile, int aiLine);
	virtual void enableReport(const char* apFile, int aiLine);

	hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;
	hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
};

// src: PC_PDB_2019 0x140635620
void HavokError::enableReport(const char* apFile, int aiLine)
{
	char pfile[128];
	char pext[32];
	_splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
	strcat_s(pfile, sizeof(pfile), pext);

	for (int i = 0; i < m_disabledReports.getSize(); ++i)
	{
		hkFileLine entry = m_disabledReports[i];
		if (hkString::strCasecmp(pfile, entry.m_file) == 0 && aiLine == entry.m_line)
		{
			hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), const_cast<char*>(entry.m_file));
			m_disabledReports.removeAt(i);
			break;
		}
	}
}
}   // namespace ns_HavokError_enableReport

// @f4 0x140635760  shared/havok/HavokError.h:214
namespace ns_HavokError_errorMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::errorMessage()
{
}
}   // namespace ns_HavokError_errorMessage

// @f4 0x140635770  Havok/common/base/system/io/writer/hkStreamWriter.h:33
namespace ns_hkStreamWriter_flush {
// hkStreamWriter is a Havok stream sink; flush forces pending bytes out.
class hkStreamWriter {
public:
    virtual void flush();
};

// src: PC_PDB_2019 0x140635770
void hkStreamWriter::flush() {}
}   // namespace ns_hkStreamWriter_flush

// @f4 0x140635780  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_HavokError_hkFileLine_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_HavokError_hkFileLine_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_getCapacity

// @f4 0x140635790  shared/havok/RagdollFurnitureListener.h:31
namespace ns_RagdollFurnitureModifier_getEnabledFunctions {
// src: RTTI .?AVRagdollFurnitureModifier@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class RagdollFurnitureModifier {
public:
    virtual uint32_t getEnabledFunctions();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t RagdollFurnitureModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_RagdollFurnitureModifier_getEnabledFunctions

// @f4 0x1406357a0  Havok/common/base/system/error/hkError.h:55
namespace ns_hkError_getMinimumMessageLevel {
// src: PC_PDB_2019 0x1406357a0

class hkError {
public:
    enum Message {
        MESSAGE_NONE = 0
    };

    virtual Message getMinimumMessageLevel();
};

hkError::Message hkError::getMinimumMessageLevel()
{
    return MESSAGE_NONE;
}
}   // namespace ns_hkError_getMinimumMessageLevel

// @f4 0x1406357b0  Havok/common/base/container/array/hkarray.inl:41
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int hkArrayBase_HavokError_hkFileLine_getSize(Owner* p) { return p->value; }

// @f4 0x1406357c0  Havok/common/base/container/pointermap/hkpointermap.h:185
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_uint64(unsigned __int64, unsigned __int64, unsigned __int64);

void hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault(unsigned __int64 auiArg0, unsigned int key, unsigned int def)
{
	hkMapBase_getWithDefault_uint64(auiArg0, (int)((unsigned int)key), (int)((unsigned int)def));
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x1406357d0  shared/havok/HavokError.h:258
uint64_t hkString_strRchr(uint64_t, int32_t);

extern unsigned char str_empty_28[];

void HavokError_hkGetFileBaseName(uint64_t self, uint64_t apPath)
{
    uint64_t loopValue1 = apPath;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const int8_t value321 = *reinterpret_cast<const int8_t*>(loopValue2 + reinterpret_cast<uintptr_t>(str_empty_28));
        const uint64_t callResult391 = hkString_strRchr(loopValue1, static_cast<int32_t>(value321));
        loopValue1 = callResult391;
        if (!(loopValue1 == 0)) {
            loopValue1 = (loopValue1 + 1);
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(2))) {
            break;
        }
    }
}

// @f4 0x140635860  shared/havok/HavokError.h:93
namespace ns_HavokError_isEnabled {
uint64_t hkMapBase_getWithDefault_uint64(uint64_t, int64_t, uint32_t);

uint64_t HavokError_isEnabled(uint64_t arg1, uint64_t arg2, uint64_t id)
{
    const uint64_t callResult1 = hkMapBase_getWithDefault_uint64((arg1 + 0x20), static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(id))), 0);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0);
    return arg2;
}
}   // namespace ns_HavokError_isEnabled

// @f4 0x140635890  shared/havok/HavokError.h:315
struct FileEntry
{
    const char* name;
    uint64_t id;
};

struct FileFilter
{
    char filterState[0x10];
    FileEntry* entries;
    int32_t count;

    bool HavokError_isReportEnabled(const char* path, uint32_t id) const;
};

int hkString_strCasecmp(const char* left, const char* right);

bool FileFilter::HavokError_isReportEnabled(const char* path, uint32_t id) const
{
    if (count)
    {
        char extension[32];
        char fileName[128];
        _splitpath_s(path, 0, 0, 0, 0, fileName, sizeof(fileName), extension, sizeof(extension));
        strcat_s(fileName, sizeof(fileName), extension);

        for (int32_t index = 0; index < count; ++index)
        {
            FileEntry entry = entries[index];
            if (hkString_strCasecmp(fileName, entry.name) == 0 && id == static_cast<uint32_t>(entry.id))
                return false;
        }
    }
    return true;
}

// @f4 0x140635970  Havok/common/base/system/io/reader/hkStreamReader.h:45
// src: PC_PDB_2019 0x140635970
extern "C" int hkStreamReader_isSeekTellSupported()
{
    return 0;
}

// @f4 0x140635980  Havok/physics/physics/dynamics/modifier/hknpModifier.h:153
namespace ns_hknpModifier_manifoldCreatedCallback {

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput;
    virtual void manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         ManifoldCreatedCallbackInput* __restrict input);
};

// src: PC_PDB_2019 0x140635980
void hknpModifier::manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           ManifoldCreatedCallbackInput* __restrict input)
{
}
}   // namespace ns_hknpModifier_manifoldCreatedCallback

// @f4 0x140635990  Havok/physics/physics/dynamics/modifier/hknpModifier.h:171
namespace ns_hknpModifier_manifoldDestroyedCallback {
// Minimal declarations of the types named in the callback signature.

class hknpModifier
{
public:
    // src: PC_PDB_2019 0x140635990
    virtual void manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// Virtual function slot 4; the default implementation has no work to do.
void hknpModifier::manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict cache)
{
}
}   // namespace ns_hknpModifier_manifoldDestroyedCallback

// @f4 0x1406359a0  Havok/physics/physics/dynamics/modifier/hknpModifier.h:163
namespace ns_hknpModifier_manifoldProcessCallback {

class hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x1406359a0
void hknpModifier::manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace ns_hknpModifier_manifoldProcessCallback

// @f4 0x1406359b0  shared/havok/HavokError.h:120
namespace ns_HavokError_message {
// src: PC_PDB_2019 0x1437182c0
extern SettingT<INISettingCollection> bDisableHavokAsserts;

// src: PC_PDB_2019 0x1406359b0
class HavokError : public hkError
{
public:
    virtual int message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine);

    // src: PC_PDB_2019
    virtual void disableReport(const char* file, int line);
    virtual void enableReport(const char* file, int line);
    virtual void assertMessage(const char* label, int id, const char* description,
                               const char* file, int line);
    // src: reasoned name from the severity of the message it receives
    virtual void errorMessage(const char* label, int id, const char* description,
                              const char* file, int line);
    // src: PC_PDB_2019
    virtual void warningMessage(const char* label, int id, const char* description,
                                const char* file, int line);
    virtual void programFlowMessage(const char* label, int id, const char* description,
                                    const char* file, int line);

protected:
    // src: PC_PDB_2019 0x140635890
    bool isReportEnabled(const char* file, int line);
};

// src: PC_PDB_2019 0x1406359b0
int HavokError::message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine)
{
    int ret = 1;
    if (aiId == -1) {
        if (!isReportEnabled(apFile, aiLine))
            ret = 0;
    } else {
        if (!isEnabled(aiId))
            ret = 0;
        else if (aMessage == MESSAGE_ASSERT && bDisableHavokAsserts.uValue.b)
            ret = 0;
    }

    if (ret) {
        switch (aMessage) {
        case MESSAGE_REPORT:
            programFlowMessage("Report", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_WARNING:
            warningMessage("Warning", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_ASSERT:
        case MESSAGE_ERROR:
            assertMessage("Assert", aiId, apDescription, apFile, aiLine);
            break;
        default:
            errorMessage("Error", aiId, apDescription, apFile, aiLine);
            break;
        }
    }

    return ret;
}
}   // namespace ns_HavokError_message

// @f4 0x140635aa0  Havok/common/base/system/io/filesystem/hkFileSystem.h:145
namespace ns_hkFileSystem_mkdir {
enum hkFileSystemResult {
    HKFS_OK = 0,
    HKFS_FAIL = 1,
    HKFS_UNSUPPORTED = 2
};

class hkFileSystem {
public:
    virtual ~hkFileSystem();
    virtual hkFileSystemResult mkdir(char const* path);
};

// src: PC_PDB_2019 0x140635aa0
hkFileSystemResult hkFileSystem::mkdir(char const* path) {
    return HKFS_UNSUPPORTED;
}
}   // namespace ns_hkFileSystem_mkdir

// @f4 0x140635ab0  Havok/physics/physics/dynamics/modifier/hknpModifier.h:234
namespace ns_hknpModifier_modifyMotionGravity {

class hknpModifier
{
public:
    virtual void modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                     hknpMotionId motionId,
                                     hkVector4f& gravity);
};

// src: PC_PDB_2019 0x140635ab0
void hknpModifier::modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                       hknpMotionId motionId,
                                       hkVector4f& gravity)
{
}
}   // namespace ns_hknpModifier_modifyMotionGravity

// @f4 0x140635ac0  shared/havok/HavokStreambufFactory.h:57
namespace ns_HavokStreambufFactory_openWriter {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t blockAlloc(uint32_t) = 0;
};
uint64_t HavokFileStreambufWriter_ctor(uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t HavokStreambufFactory_openWriter(uint64_t self, uint64_t apName)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<hkMemoryAllocator*>(value3)->blockAlloc(0x20);
    if (!(callResult2 == 0)) {
        return HavokFileStreambufWriter_ctor(callResult2, apName);
    }
    return callResult2;
}
}   // namespace ns_HavokStreambufFactory_openWriter

// @f4 0x140635b00  Havok/physics/physics/dynamics/modifier/hknpModifier.h:226
namespace ns_hknpModifier_postCompositeQueryAabb {
// src: PC_PDB_2019 0x140635b00

struct hknpAabbQuery;

class hknpModifier
{
public:
    virtual int postCompositeQueryAabb(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpAabbQuery const& aabbQuery,
        hknpShapeQueryInfo const& queryShapeInfo,
        hknpShapeQueryInfo const& targetShapeInfo,
        unsigned int* keys,
        int numKeys,
        int maxNumKeys);
};

int hknpModifier::postCompositeQueryAabb(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpAabbQuery const& aabbQuery,
    hknpShapeQueryInfo const& queryShapeInfo,
    hknpShapeQueryInfo const& targetShapeInfo,
    unsigned int* keys,
    int numKeys,
    int maxNumKeys)
{
    return numKeys;
}
}   // namespace ns_hknpModifier_postCompositeQueryAabb

// @f4 0x140635b10  Havok/physics/physics/dynamics/modifier/hknpModifier.h:217
namespace ns_hknpModifier_postConstraintExport {
struct hknpStreamContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                           hknpSolverInfo const& solverInfo,
                                           hknpCdBodyBase const& cdBodyA,
                                           hknpCdBodyBase const& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x140635b10
void hknpModifier::postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                             hknpSolverInfo const& input,
                                             hknpCdBodyBase const& solverResults,
                                             hknpCdBodyBase const& cdBodyB,
                                             hknpManifoldCollisionCache* cache,
                                             hknpStreamContactJacobian* jac)
{
}
}   // namespace ns_hknpModifier_postConstraintExport

// @f4 0x140635b20  Havok/physics/physics/dynamics/modifier/hknpModifier.h:210
namespace ns_hknpModifier_postContactImpulseClipped {

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                           ContactSolverCallbackInput const& input,
                                           float const& sumContactImpulseUnclipped,
                                           float const& sumContactImpulseClipped);
};

// src: PC_PDB_2019 0x140635b20
void hknpModifier::postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                             ContactSolverCallbackInput const& input,
                                             float const& sumContactImpulseUnclipped,
                                             float const& sumContactImpulseClipped)
{
}
}   // namespace ns_hknpModifier_postContactImpulseClipped

// @f4 0x140635b30  Havok/physics/physics/dynamics/modifier/hknpModifier.h:191
namespace ns_hknpModifier_postContactJacobianReused {

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactSolve(hknpSimulationThreadContext const& tl,
                                  ContactSolverCallbackInput const& input,
                                  hkVector4f const& contactImpulses,
                                  float frictionFactor);
};

// src: PC_PDB_2019 0x140635b30
void hknpModifier::postContactSolve(hknpSimulationThreadContext const& tl,
                                    ContactSolverCallbackInput const& solverInfo,
                                    hkVector4f const& cdBodyA,
                                    float cdBodyB)
{
}
}   // namespace ns_hknpModifier_postContactJacobianReused

// @f4 0x140635b40  Havok/physics/physics/dynamics/modifier/hknpModifier.h:181
namespace ns_hknpModifier_postContactJacobianSetup {
struct hknpContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                          hknpSolverInfo const& solverInfo,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpManifoldCollisionCache const* cache,
                                          hknpManifold const* manifold,
                                          hknpContactJacobian* jacobian,
                                          int mxJacIdx);
};

// src: PC_PDB_2019 0x140635b40
void hknpModifier::postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                            hknpSolverInfo const& solverInfo,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpManifoldCollisionCache const* cache,
                                            hknpManifold const* manifold,
                                            hknpContactJacobian* jacobian,
                                            int mxJacIdx)
{
}
}   // namespace ns_hknpModifier_postContactJacobianSetup

// @f4 0x140635b50  Havok/physics/physics/dynamics/modifier/hknpModifier.h:202
namespace ns_hknpModifier_postContactSolve {
class HavokError {
public:
    virtual void programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635b50
void HavokError::programFlowMessage(char const* tl, int, char const* contactImpulses, char const* frictionFactor, int aiLine) {}
}   // namespace ns_hknpModifier_postContactSolve

// @f4 0x140635b60  shared/havok/HavokError.h:234
namespace ns_HavokError_programFlowMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::programFlowMessage()
{
}
}   // namespace ns_HavokError_programFlowMessage

// @f4 0x140635b70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack {
struct hkFileLine
{
    uint8_t data[0x10];
};

struct Array
{
    hkFileLine* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

void hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack(Array* array, const hkFileLine* e)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(hkFileLine));
    hkFileLine* entry = array->entries + array->count;
    if (entry)
        *entry = *e;
    ++array->count;
}
}   // namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack

// @f4 0x140635bd0  Havok/common/base/container/pointermap/hkpointermap.h:209
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_remove {
void hkMapBase_remove_uint64_hkMapOperations(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkPointerMap_int_int_hkContainerHeapAllocator_remove(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int key)
{
	hkMapBase_remove_uint64_hkMapOperations(auiArg0, auiArg1, (int)((unsigned int)key));
	return auiArg1;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_remove

// @f4 0x140635bf0  Havok/common/base/system/io/filesystem/hkFileSystem.h:142
struct Obj
{
    int hkFileSystem_remove();
};

int Obj::hkFileSystem_remove()
{
    return 2;
}

// @f4 0x140635c50  Havok/common/base/object/hkSingleton.h:34
namespace ns_hkSingleton_hkError_replaceInstance {


// hkSingleton<hkError>::s_instance
extern hkError* hkSingleton_hkError_s_instance;

template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* p);
};

// src: PC_PDB_2019 0x140635c50
template <>
void hkSingleton<hkError>::replaceInstance(hkError* t)
{
    if (hkSingleton_hkError_s_instance) {
        hkSingleton_hkError_s_instance->removeReference();
    }
    hkSingleton_hkError_s_instance = t;
}
}   // namespace ns_hkSingleton_hkError_replaceInstance

// @f4 0x140635cb0  Havok/common/base/object/hkSingleton.h:34
namespace ns_hkSingleton_hkFileSystem_replaceInstance {


class hkFileSystem : public hkReferencedObject {};
extern hkFileSystem* hkSingleton_hkFileSystem_s_instance;   // hkSingleton<hkFileSystem>::s_instance
template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 0x140635cb0
template <>
void hkSingleton<hkFileSystem>::replaceInstance(hkFileSystem* t) {
    if (hkSingleton_hkFileSystem_s_instance)
        hkSingleton_hkFileSystem_s_instance->removeReference();
    hkSingleton_hkFileSystem_s_instance = t;
}
}   // namespace ns_hkSingleton_hkFileSystem_replaceInstance

// @f4 0x140635d20  Havok/common/base/system/error/hkError.h:61
namespace ns_hkError_sectionBegin {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d20
void hkError::sectionEnd()
{
}
}   // namespace ns_hkError_sectionBegin

// @f4 0x140635d30  Havok/common/base/system/error/hkError.h:64
namespace ns_hkError_sectionEnd {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d30
void hkError::sectionEnd()
{
}
}   // namespace ns_hkError_sectionEnd

// @f4 0x140635d40  shared/havok/HavokError.h:81
namespace ns_HavokError_setEnabled {
struct HavokError;
struct Local20;

struct HavokError
{
	char pad00[0x20];
	Member20_Object k20;
};

struct Local20
{
	char pad00[0x8];
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_remove_uint64_hkMapOperations(void*, void*, unsigned __int64);
void hkMapBase_insert_uint64(void*, void*, unsigned __int64, unsigned int);

void HavokError_setEnabled(HavokError* apThis, int id, unsigned char enabled)
{
	Local20 kLocal20;
	if ((unsigned char)enabled)
	{
	hkMapBase_remove_uint64_hkMapOperations(&apThis->k20, &kLocal20, (int)((unsigned int)id));
	return;
	}
	hkMapBase_insert_uint64(&apThis->k20, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)id), 1);
}
}   // namespace ns_HavokError_setEnabled

// @f4 0x140635d80  Havok/common/base/system/error/hkError.h:52
namespace ns_hkError_setMinimumMessageLevel {
// src: PC_PDB_2019 (HavokError), 48 bytes
class HavokError {
public:
    virtual void warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine);
};

// Nothing to report through the error handler.
// src: PC_PDB_2019 0x140635d80
void HavokError::warningMessage(const char* msg, int, const char* apDescription,
                                const char* apFile, int aiLine)
{
}
}   // namespace ns_hkError_setMinimumMessageLevel

// @f4 0x140635d90  shared/havok/HavokError.h:249
namespace ns_HavokError_showString {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::showString()
{
}
}   // namespace ns_HavokError_showString

// @f4 0x140635da0  shared/havok/HavokError.h:224
namespace ns_HavokError_warningMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::warningMessage()
{
}
}   // namespace ns_HavokError_warningMessage

// @f4 0x1429d93f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream {

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream();
int atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        entry->target = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HavokStream

// @f4 0x1429d9420  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HavokStream(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d9430  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream

// @f4 0x1429d9440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream

// @f4 0x1429d9450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream

// @f4 0x1429d9460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream

// @f4 0x1429d9470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream

// @f4 0x1429d9480  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream);
}

// @f4 0x1429d9490  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HavokStream {
extern float DEG_1_HavokStream;
extern float real_41700000;
extern float DEG_15_HavokStream;

void init_DEG_15_HavokStream()
{
	DEG_15_HavokStream = real_41700000 * DEG_1_HavokStream;
}
}   // namespace ns_init_DEG_15_HavokStream

// @f4 0x1429d94b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HavokStream {
extern float DEG_TO_RAD_HavokStream;
extern float DEG_1_HavokStream;

void init_DEG_1_HavokStream()
{
    DEG_1_HavokStream = DEG_TO_RAD_HavokStream;
}
}   // namespace ns_init_DEG_1_HavokStream

// @f4 0x1429d94d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HavokStream[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HavokStream()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HavokStream, 0);
}

// @f4 0x1429d9540  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HavokStream {
extern float fHk2BSScaleSC_HavokStream;
extern float fBS2HkScaleSC_HavokStream;

float init_bhkConvert_fBS2HkScaleSC_HavokStream()
{
    fBS2HkScaleSC_HavokStream = 1.0f / fHk2BSScaleSC_HavokStream;
    return 1.0f / fHk2BSScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HavokStream

// @f4 0x1429d9560  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream {
extern float DEG_15_HavokStream;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream = DEG_15_HavokStream;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HavokStream

// @f4 0x1429d9580  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HavokStream {
extern float fBS2HkScaleSC_HavokStream;
extern float vBS2HkScaleSC_HavokStream;
extern float vBS2HkScaleSC_m128_f32_1_HavokStream;
extern float vBS2HkScaleSC_m128_f32_2_HavokStream;

void init_bhkConvert_vBS2HkScaleSC_HavokStream()
{
	vBS2HkScaleSC_HavokStream = fBS2HkScaleSC_HavokStream;
	vBS2HkScaleSC_m128_f32_1_HavokStream = fBS2HkScaleSC_HavokStream;
	vBS2HkScaleSC_m128_f32_2_HavokStream = fBS2HkScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HavokStream

// @f4 0x1429d95b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HavokStream {
extern float fHk2BSScaleSC_HavokStream;
extern float vHk2BSScaleSC_HavokStream;
extern float vHk2BSScaleSC_m128_f32_1_HavokStream;
extern float vHk2BSScaleSC_m128_f32_2_HavokStream;

void init_bhkConvert_vHk2BSScaleSC_HavokStream()
{
	vHk2BSScaleSC_HavokStream = fHk2BSScaleSC_HavokStream;
	vHk2BSScaleSC_m128_f32_1_HavokStream = fHk2BSScaleSC_HavokStream;
	vHk2BSScaleSC_m128_f32_2_HavokStream = fHk2BSScaleSC_HavokStream;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HavokStream

// @f4 0x142b70250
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

// @f4 0x142b702b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HavokStream

// @f4 0x142b702c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HavokStream

// @f4 0x142b702d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HavokStream

// @f4 0x142b702e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HavokStream

// @f4 0x142b702f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HavokStream

// @f4 0x142b70300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HavokStream

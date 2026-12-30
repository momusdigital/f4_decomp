// Functions of gamebryo/corelibs/nianimation/NiPathController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <stddef.h>
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "types/NiFloatData.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiStream.h"
#include "types/NiPosData.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiUpdateData.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCullingProcess.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCamera.h"
#include "types/NiCollisionObject.h"
#include "types/NiTimeController.h"

// @f4 0x141c402a0  gamebryo/corelibs/nianimation/NiPathController.cpp:580
namespace ns_NiPathController_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiTimeController : public NiObject
{
public:
    NiTimeController();

private:
    unsigned char m_controllerState[56];
};

static_assert(sizeof(NiTimeController) == 72, "layout");




struct NiTFlags
{
    unsigned short m_uiFlags;

    void ClearBits(unsigned short mask) { m_uiFlags &= mask; }
    void SetBits(unsigned short mask) { m_uiFlags |= mask; }
};

class NiPathController;
extern "C" void NiPathController_CopyMembers(NiPathController* source, NiPathController* clone,
    NiCloningProcess& kCloning);

class NiPathController : public NiTimeController
{
public:
    enum BankDir
    {
        BD_XAXIS,
        BD_YAXIS,
        BD_ZAXIS
    };

    __forceinline __declspec(nothrow) NiPathController() : NiTimeController()
    {
        unsigned short* pFlags = &m_uFlags.m_uiFlags;
        m_spPathData = nullptr;
        m_spPctData = nullptr;
        *pFlags = 0;
        m_uiLastPathIdx = 0;
        m_uiLastPctIdx = 0;
        *pFlags &= 0xffcb;
        m_fMaxBankAngle = 0.0f;
        m_fSmoothing = 0.0f;
        m_eBankDir = static_cast<BankDir>(1);
        m_sFollowAxis = 0;
        *pFlags &= 0xffbf;
        *pFlags |= 2;
        m_fMaxCurvature = 0.0f;
        m_pfPartialLength = nullptr;
        m_fTotalLength = -1.0f;
        *pFlags |= 1;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiTFlags m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPosData* m_spPathData;
    NiFloatData* m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

static_assert(sizeof(NiPathController) == 136, "layout");

// src: PC_PDB_2019 0x141c402a0
NiObject* NiPathController::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiPathController* clone = new NiPathController;
    NiPathController_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace ns_NiPathController_CreateClone

// @f4 0x141c403c0  gamebryo/corelibs/nianimation/NiPathController.cpp:584
namespace ns_NiPathController_CopyMembers {
// src: PC_PDB_2019 0x141c403c0






class NiPosData : public NiObject
{
public:
    unsigned int keyCount;
};

class NiTimeController : public NiObject
{
public:
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
private:
    unsigned char controllerState[56];
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

void* NiMalloc(size_t size);

class NiPathController : public NiTimeController
{
public:
    void CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning);
    float GetTotalPathLength() const;

private:
    void SetConstVelocity(bool value)
    {
        m_uFlags.Set(4, value);
        if (value && m_uFlags.Get(0))
        {
            m_fTotalLength = GetTotalPathLength();
            m_uFlags.Set(0, false);
        }
    }

    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

void NiPathController::CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spPathData)
        pkDest->m_spPathData = static_cast<NiPosData*>(m_spPathData->CreateClone(kCloning));
    if (m_spPctData)
        pkDest->m_spPctData = static_cast<NiFloatData*>(m_spPctData->CreateClone(kCloning));

    pkDest->m_uFlags.Set(2, m_uFlags.Get(2));
    pkDest->m_uFlags.Set(3, m_uFlags.Get(3));
    pkDest->m_eBankDir = m_eBankDir;
    pkDest->SetConstVelocity(m_uFlags.Get(4));
    pkDest->m_uFlags.Set(5, m_uFlags.Get(5));
    pkDest->m_fMaxBankAngle = m_fMaxBankAngle;
    pkDest->m_fSmoothing = m_fSmoothing;
    pkDest->m_sFollowAxis = m_sFollowAxis;
    pkDest->m_uFlags.Set(6, m_uFlags.Get(6));
    pkDest->m_uFlags.Set(1, m_uFlags.Get(1));

    if (m_pfPartialLength)
    {
        unsigned int count = m_spPathData ? m_spPathData->keyCount : 0;
        size_t bytes = sizeof(float) * count;
        pkDest->m_pfPartialLength = static_cast<float*>(NiMalloc(bytes));
        memcpy_s(pkDest->m_pfPartialLength, count * static_cast<unsigned int>(sizeof(float)), m_pfPartialLength, bytes);
    }
    pkDest->m_fTotalLength = m_fTotalLength;
}
}   // namespace ns_NiPathController_CopyMembers

// @f4 0x141c405a0  gamebryo/corelibs/nianimation/NiPathController.cpp:656
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunk fields are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiOffset; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[0x398];
    ChunkWriter* m_pWriter;  // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x84];
    char m_data[0x08];
};

extern "C" void NiTimeController_LoadBinary(void* aChunk);
extern "C" void NiStream_ReadLinkID(ChunkRecord* aRecord);

// Writes one field of the chunk through the record's writer.
// src: reasoned name
static __forceinline void WriteField(ChunkRecord* aRecord, Chunk* aChunk, unsigned int aOffset, unsigned int aSize)
{
    ChunkWriter* writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + aOffset, aSize);
}

// Writes the chunk's five fields and flushes the record twice.
// src: reasoned name
void NiPathController_LoadBinary(Chunk* aChunk, ChunkRecord* aRecord)
{
    NiTimeController_LoadBinary(aChunk);
    WriteField(aRecord, aChunk, 0x48, 2);
    WriteField(aRecord, aChunk, 0x84, 4);
    WriteField(aRecord, aChunk, 0x74, 4);
    WriteField(aRecord, aChunk, 0x78, 4);
    WriteField(aRecord, aChunk, 0x7C, 2);
    NiStream_ReadLinkID(aRecord);
    NiStream_ReadLinkID(aRecord);
}

// @f4 0x141c40680  gamebryo/corelibs/nianimation/NiPathController.cpp:671
namespace ns_NiPathController_LinkObject {
struct NiRefObject
{
    virtual void vf0();
    virtual void release();
    long m_uiRefCount;
};

struct NiPosData_141c40680
{
    uint8_t pad0[0x10];
    uint32_t count;
    uint8_t pad14[0x4];
    void* context;
    int32_t index;
};

struct NiStream_141c40680;

struct NiPathController
{
    uint8_t pad0[0x48];
    uint16_t m_uFlags;
    uint8_t pad4a[0xe];
    NiRefObject* m_spPathData;
    NiRefObject* m_spPctData;
    uint8_t pad68[0x8];
    float m_fTotalLength;
    uint8_t pad74[0xc];
    float m_fMaxCurvature;
};

typedef float (*GetterFunc_141c40680)(void*, uint32_t);

extern GetterFunc_141c40680 NiAnimationKey_ms_curves_6[];

void NiTimeController_LinkObject(void*);
NiRefObject* NiStream_GetObjectFromLinkID(void*);
float NiPathController_GetTotalPathLength(const NiPathController*);

void NiPathController_LinkObject(NiPathController* object, NiStream_141c40680* kStream)
{
    NiTimeController_LinkObject(object);

    NiRefObject* pathData = NiStream_GetObjectFromLinkID(kStream);
    NiRefObject* oldPathData = object->m_spPathData;
    if (oldPathData != pathData)
    {
        if (pathData)
            _InterlockedIncrement(&pathData->m_uiRefCount);
        object->m_spPathData = pathData;
        if (oldPathData)
        {
            long count0 = _InterlockedDecrement(&oldPathData->m_uiRefCount);
            if (count0 == 0)
            {
                oldPathData->release();
            }
        }
    }

    NiRefObject* pctData = NiStream_GetObjectFromLinkID(kStream);
    NiRefObject* oldPctData = object->m_spPctData;
    if (oldPctData != pctData)
    {
        if (pctData)
            _InterlockedIncrement(&pctData->m_uiRefCount);
        object->m_spPctData = pctData;
        if (oldPctData)
        {
            long count1 = _InterlockedDecrement(&oldPctData->m_uiRefCount);
            if (count1 == 0)
            {
                oldPctData->release();
            }
        }
    }

    object->m_uFlags |= 1;
    if (((((uint8_t)(object->m_uFlags >> 4)) & 1) != 0) && ((((uint8_t)object->m_uFlags) & 1) != 0))
    {
        object->m_fTotalLength = NiPathController_GetTotalPathLength(object);
        (&object->m_uFlags)[0] &= 0xfffe;
    }

    NiRefObject* data = object->m_spPathData;
    if (data)
    {
        NiPosData_141c40680* posData = (NiPosData_141c40680*)data;
        uint32_t count = posData->count;
        void* context = posData->context;
        if (count)
        {
            int32_t index = posData->index;
            GetterFunc_141c40680 getter = NiAnimationKey_ms_curves_6[index];
            object->m_fMaxCurvature = getter(context, count);
        }
    }
}
}   // namespace ns_NiPathController_LinkObject

// @f4 0x141c40770  gamebryo/corelibs/nianimation/NiPathController.cpp:698
namespace ns_NiPathController_RegisterStreamables {
// Registers the path controller with the stream: its base class's objects, then its position data and its float
// data when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool NiTimeController_RegisterStreamables(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};



// src: RTTI (NiPathController); its two data fields named by their RTTI types.
class NiPathController : public NiTimeController
{
public:
    bool NiPathController_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x48];
    NiPosData* posData;
    NiFloatData* floatData;
};

bool NiPathController::NiPathController_RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::NiTimeController_RegisterStreamables(kStream))
        return false;
    if (posData)
        posData->RegisterStreamables(kStream);
    if (floatData)
        floatData->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiPathController_RegisterStreamables

// @f4 0x141c407e0  gamebryo/corelibs/nianimation/NiPathController.cpp:711
uint64_t NiTimeController_SaveBinary();
class DispatchInterface141c407e0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_70 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_8e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_ac {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_bd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c407e0_d9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiPathController_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiTimeController_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c407e0_31*>(value2)->Invoke(self + 0x48, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c407e0_52*>(value6)->Invoke(self + 0x84, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c407e0_70*>(value10)->Invoke(self + 0x74, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c407e0_8e*>(value14)->Invoke(self + 0x78, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c407e0_ac*>(value18)->Invoke(self + 0x7c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    reinterpret_cast<DispatchInterface141c407e0_bd*>(kStream)->Invoke(value23);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    return reinterpret_cast<DispatchInterface141c407e0_d9*>(kStream)->Invoke(value26);
}

// @f4 0x141c40b60  gamebryo/corelibs/nianimation/NiPathController.cpp:49
namespace ns_NiPathController_dtor {
struct NiPathController;
struct NiPosData;
struct NiFloatData;

struct NiPathController
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    NiPosData* m_spPathData; // +0x58
    NiFloatData* m_spPctData; // +0x60
    void* m_pfPartialLength; // +0x68
};

struct NiPosData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiFloatData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char NiPathController_vftable[];
void NiFree_NiMemoryDefines(void*);
void NiTimeController_dtor(void*);

void NiPathController_dtor(NiPathController* apArg1)
{
    apArg1->m0 = NiPathController_vftable;
    if (apArg1->m_spPathData != 0)
    {
        NiPosData* value = apArg1->m_spPathData;
        apArg1->m_spPathData = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->m_spPctData != 0)
    {
        NiFloatData* value3 = apArg1->m_spPctData;
        apArg1->m_spPctData = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    NiFree_NiMemoryDefines(apArg1->m_pfPartialLength);
    if (apArg1->m_spPctData != 0)
    {
        NiFloatData* value6 = apArg1->m_spPctData;
        if (_InterlockedDecrement((long*)&apArg1->m_spPctData->m_uiRefCount) == 0)
        {
            value6->DeleteThis();
        }
    }
    if (apArg1->m_spPathData != 0)
    {
        NiPosData* value8 = apArg1->m_spPathData;
        if (_InterlockedDecrement((long*)&apArg1->m_spPathData->m_uiRefCount) == 0)
        {
            value8->DeleteThis();
        }
    }
    NiTimeController_dtor(apArg1);
}
}   // namespace ns_NiPathController_dtor

// @f4 0x141c40c00  gamebryo/corelibs/nianimation/NiPathController.cpp:139
namespace ns_NiPathController_Update {
// src: PC_PDB_2019 0x141c40c00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, virtual
// slots and template arguments of the stand-in types; template parameter names are ours)
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiTimeController;
class PerformOpFunc;
class NiFloatKey;
class NiPosKey;





// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned short, NiTimeController> (the
// parameter names are ours); the size, 0x2)
template <class T0, class T1>
class NiTFlags
{
public:
    bool GetBit(unsigned short uBit) const { return (Flags >> uBit) & 1; }

    T0 Flags;
};

// src: PDB 1.10.155 (class enum NiAnimationKey::KeyType, member m_fTime, GetKeyAt and its parameters, the size, 0x4)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

// The POSKEY entries of NiAnimationKey::ms_interps (src: PDB 1.10.155, the static table); the shared map does
// not name the table, so it is read through its placeholder at the POSKEY entries.
extern void (*NiAnimationKey_ms_interps_6[])(float, const NiAnimationKey*, const NiAnimationKey*, void*);   // NiAnimationKey_ms_interps_6

// src: PDB 1.10.155 (base, member m_Pos, static members, GetInterpFunction and its parameter, the size, 0x10)
class NiPosKey : public NiAnimationKey
{
public:
    static void (*GetInterpFunction(NiAnimationKey::KeyType eType))(float, const NiAnimationKey*, const NiAnimationKey*, void*)
    {
        return NiAnimationKey_ms_interps_6[eType];
    }

    static int ms_iSampleSize;
    static float ms_fSampleDelta;
    static NiPoint3 ms_kDefault;

    NiPoint3 m_Pos;
};

// src: PDB 1.10.155 (base, member m_fValue, static member, GenInterp and its parameters, the size, 0x8)
class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);

    static float ms_fDefault;

    float m_fValue;
};

// src: PDB 1.10.155 (base over NiObject, the destructor, members at their offsets, static member, slots 27 to 31
// overrides, the size, 0x28)
class NiFloatData : public NiObject
{
public:
    virtual ~NiFloatData();
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);

    static const NiRTTI ms_RTTI;

    unsigned int m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    unsigned char unknown025[0x3];
};

// src: PDB 1.10.155 (base over NiObject, the destructor, members at their offsets, static member, slots 27 to 31
// overrides, the size, 0x28)
class NiPosData : public NiObject
{
public:
    virtual ~NiPosData();
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);

    static const NiRTTI ms_RTTI;

    unsigned int m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    unsigned char unknown025[0x3];
};


// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57, members at their offsets, SetRotate and
// SetTranslate and their parameters, static members, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }
    void SetTranslate(const NiPoint3& kTrn)
    {
        m_kLocal.m_Translate.x = kTrn.x;
        m_kLocal.m_Translate.y = kTrn.y;
        m_kLocal.m_Translate.z = kTrn.z;
    }

    static const NiRTTI ms_RTTI;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 49, members at their offsets, DontDoUpdate and its
// parameter, static member, the size, 0x48)
class NiTimeController : public NiObject
{
public:
    virtual ~NiTimeController();
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData&) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual bool TargetIsRequiredType() const = 0;

    bool DontDoUpdate(float fTime);

    static const NiRTTI ms_RTTI;

    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    unsigned char unknown034[0x4];
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 0x141c40c00 (the Update override)
// src: PDB 1.10.155 (base, enum BankDir with its values, members at their offsets, GetFollow,
// GetLoc and CalcRefFrame and their parameters, GenPathInterp and its parameters, static
// member, the size, 0x88)
class NiPathController : public NiTimeController
{
public:
    enum BankDir
    {
        NEGATIVE = -1,
        POSITIVE = 1
    };

    virtual ~NiPathController();
    virtual void Update(NiUpdateData& UpdateData);
    virtual bool TargetIsRequiredType() const;

    bool GetFollow() const { return m_uFlags.GetBit(5); }

protected:
    void GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);
    void CalcRefFrame(unsigned int uiIndex1, unsigned int uiIndex2, float fNormTime, NiMatrix3& kRefFrame);
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);

public:

    static const NiRTTI ms_RTTI;

    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

// src: PC_PDB_2019 0x141c40c00
void NiPathController::Update(NiUpdateData& UpdateData)
{
    if (!m_spPctData)
        return;
    unsigned int uiNumKeys = m_spPctData->m_uiNumKeys;
    NiAnimationKey::KeyType eType = m_spPctData->m_eType;
    NiFloatKey* pkKeys = m_spPctData->m_pkKeys;
    if (!pkKeys)
        return;
    if (!m_spPathData)
        return;
    unsigned char ucKeySize = m_spPathData->m_ucKeySize;
    if (!m_spPathData->m_pkKeys)
        return;
    if (DontDoUpdate(UpdateData.fTime))
        return;

    unsigned int ui1;
    unsigned int ui2;
    float fNormTime;
    GetLoc(NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastPctIdx, ucKeySize), ui1, ui2, fNormTime);
    if (GetFollow())
    {
        NiMatrix3 kRefFrame;
        CalcRefFrame(ui1, ui2, fNormTime, kRefFrame);
        NiAVObject* __restrict pT = static_cast<NiAVObject*>(m_pkTarget);
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[0] = kRefFrame.m_pEntry[0].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[1] = kRefFrame.m_pEntry[0].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[2] = kRefFrame.m_pEntry[0].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[3] = kRefFrame.m_pEntry[0].m_pt[3];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[0] = kRefFrame.m_pEntry[1].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[1] = kRefFrame.m_pEntry[1].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[2] = kRefFrame.m_pEntry[1].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[3] = kRefFrame.m_pEntry[1].m_pt[3];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[0] = kRefFrame.m_pEntry[2].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[1] = kRefFrame.m_pEntry[2].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[2] = kRefFrame.m_pEntry[2].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[3] = kRefFrame.m_pEntry[2].m_pt[3];
    }
    NiPoint3 kPos = GenPathInterp(ui1, ui2, fNormTime);
    static_cast<NiAVObject*>(m_pkTarget)->SetTranslate(kPos);
}

// src: PDB 1.10.155 (GenPathInterp and its parameters, from its copy in the same unit)
NiPoint3 NiPathController::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    NiPoint3 kPos;
    NiAnimationKey::KeyType eType;
    unsigned char ucKeySize;
    NiPosKey* pkKeys;
    if (m_spPathData)
    {
        eType = m_spPathData->m_eType;
        ucKeySize = m_spPathData->m_ucKeySize;
        pkKeys = m_spPathData->m_pkKeys;
    }
    else
    {
        eType = NiAnimationKey::NOINTERP;
        ucKeySize = 0;
        pkKeys = 0;
    }
    (*NiPosKey::GetInterpFunction(eType))(fNormTime, pkKeys->GetKeyAt(iI1, ucKeySize), pkKeys->GetKeyAt(iI2, ucKeySize), &kPos);
    return kPos;
}

// Stand-in for GetLoc (matched in the tree): a same-unit, non-inlined body lets VC2012 see that GetLoc does not
// keep the addresses of ui1, ui2 and fNormTime, as in NiPathController.cpp.
// @f4-second-body 0x141c420e0
void NiPathController::GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime)
{
    unsigned int uiNumKeys = m_spPathData->m_uiNumKeys;
    if (fTime == 0.0f)
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    if (fTime == 1.0f)
    {
        uiI1 = uiNumKeys - 2;
        uiI2 = uiNumKeys - 1;
        fNormTime = 1.0f;
        return;
    }
    if (!m_pfPartialLength)
    {
        float fTotal = 0.0f;
        for (unsigned int i = 1; i < uiNumKeys; i++)
        {
            NiPosKey* p1 = (NiPosKey*)m_spPathData->m_pkKeys->GetKeyAt(i - 1, m_spPathData->m_ucKeySize);
            NiPosKey* p2 = (NiPosKey*)m_spPathData->m_pkKeys->GetKeyAt(i, m_spPathData->m_ucKeySize);
            float dx = p2->m_Pos.x - p1->m_Pos.x, dy = p2->m_Pos.y - p1->m_Pos.y, dz = p2->m_Pos.z - p1->m_Pos.z;
            fTotal += dx * dx + dy * dy + dz * dz;
            for (unsigned int j = 0; j < i; j++)
                fTotal += fTotal * m_fSmoothing * (float)j;
        }
        m_fTotalLength = fTotal;
        for (unsigned int k = 0; k < uiNumKeys; k++)
            m_fMaxCurvature += m_fMaxBankAngle * (float)k * fTotal;
    }
    float fDist = fTime * m_fTotalLength;
    unsigned int uiLo = 0;
    unsigned int uiHi = uiNumKeys - 1;
    while (uiHi - uiLo > 1)
    {
        unsigned int uiMid = (uiLo + uiHi) >> 1;
        if (m_pfPartialLength[uiMid] <= fDist)
            uiLo = uiMid;
        else
            uiHi = uiMid;
    }
    uiI1 = uiLo;
    uiI2 = uiLo + 1;
    float fLen = m_pfPartialLength[uiI2] - m_pfPartialLength[uiLo];
    if (fLen > 0.0f)
        fNormTime = (fDist - m_pfPartialLength[uiLo]) / fLen;
    else
        fNormTime = 0.0f;
    m_uiLastPathIdx = uiLo;
}
}   // namespace ns_NiPathController_Update

// @f4 0x141c40fd0  gamebryo/corelibs/nianimation/NiPathController.cpp:84
namespace ns_NiPathController_ReplacePctData {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char NiFloatData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer_global[];
extern unsigned char MemoryManager_Instance_uiinitFence_global[];
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void NiObject_ctor(__int64);
void NiFloatData_ReplaceAnim(__int64, __int64, int, int);

void NiPathController_ReplacePctData(__int64 self, __int64 pkKeys, unsigned int uiNumKeys, int eType)
{
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1027;
    __int64 v1028;
    unsigned int v1029;
    unsigned int v1030;
    __int64 allocate;
    __int64 v1044;
    __int64 v1045;
    __int64 v1059;
    __int64 v1060;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    __int64 v1079;
    __int64 v1093;
    unsigned char v1097;
    __int64 v1098;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    unsigned int v1103;
    __int64 t13;
    __int64 t17;
    int t19;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (unsigned int)((unsigned int)(eType));
    v1009 = (unsigned int)((unsigned int)(uiNumKeys));
    v1010 = (__int64)((__int64)(self));
    v1011 = (__int64)((__int64)(pkKeys));
    if ((__int64)*(__int64*)((char*)((__int64)(self)) + 96) == v1007) {
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence_global) != (int)2) {
            v1012 = (__int64)((__int64)MemoryManager_Instance_uiinitFence_global);
            v1013 = (__int64)((__int64)MemoryManager_Instance_cbuffer_global);
            MemoryManager_UpdateInitState((__int64)(v1013), (__int64)(v1012));
        }
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (__int64)((__int64)MemoryManager_Instance_cbuffer_global);
        v1029 = (unsigned int)((unsigned int)0);
        v1030 = (unsigned int)(v1027 + (unsigned int)40);
        allocate = (__int64)MemoryManager_Allocate((__int64)(v1028), (int)((int)(v1030)), (int)((int)(v1029)), (int)((int)(v1027)));
        v1044 = (__int64)(allocate);
        if (allocate != (__int64)0) {
            v1045 = (__int64)(allocate);
            NiObject_ctor((__int64)(v1045));
            v1059 = (__int64)((__int64)NiFloatData_vftable);
            *(int*)((char*)(v1044) + 16) = (int)((unsigned int)(v1007));
            *(__int64*)((char*)(v1044)) = (__int64)(v1059);
            *(__int64*)((char*)(v1044) + 24) = (__int64)(v1007);
            *(int*)((char*)(v1044) + 32) = (int)((unsigned int)(v1007));
            *(unsigned char*)((char*)(v1044) + 36) = (unsigned char)((unsigned char)(v1007));
        } else {
            v1044 = (__int64)(v1007);
        }
        v1060 = (__int64)(*(__int64*)((char*)(v1010) + 96));
        if (v1060 != v1044) {
            if (v1044 != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(v1044) + 8));
                _InterlockedIncrement((long*)(t13));
            }
            *(__int64*)((char*)(v1010) + 96) = (__int64)(v1044);
            if (v1060 != (__int64)0) {
                t17 = (__int64)((__int64)&*(int*)((char*)(v1060) + 8));
                t19 = (int)_InterlockedDecrement((long*)(t17));
                if (t19 == (int)0) {
                    (*(__int64*)((char*)(v1060)));
                    ((NiRefObject*)(v1060))->s1();
                }
            }
        }
    }
    v1076 = (__int64)(*(__int64*)((char*)(v1010) + 96));
    v1077 = (unsigned int)(v1008);
    v1078 = (unsigned int)(v1009);
    v1079 = (__int64)(v1011);
    NiFloatData_ReplaceAnim((__int64)(v1076), (__int64)(v1079), (int)((int)(v1078)), (int)((int)(v1077)));
    v1093 = (__int64)(*(__int64*)((char*)(v1010) + 96));
    *(int*)((char*)(v1010) + 80) = (int)((unsigned int)(v1007));
    if (v1093 != (__int64)0) {
        v1007 = (unsigned int)(*(int*)((char*)(v1093) + 16));
        v1097 = (unsigned int)(*(unsigned char*)((char*)(v1093) + 36));
        v1098 = (__int64)(*(__int64*)((char*)(v1093) + 24));
    } else {
        v1098 = (__int64)(v1007);
        v1097 = (unsigned char)((unsigned char)0);
    }
    v1099 = (unsigned int)(*(int*)((char*)(v1098)));
    v1100 = (unsigned int)((unsigned int)(v1007) + (unsigned int)(-1));
    *(int*)((char*)(v1010) + 28) = (int)(v1099);
    v1101 = (unsigned int)((unsigned char)(v1097));
    v1102 = (unsigned int)(v1100 * v1101);
    v1103 = (unsigned int)(*(int*)((char*)(v1102) + v1098));
    *(int*)((char*)(v1010) + 32) = (int)(v1103);
    return;
}
}   // namespace ns_NiPathController_ReplacePctData

// @f4 0x141c41100  gamebryo/corelibs/nianimation/NiPathController.cpp:99
namespace ns_NiPathController_GetTotalPathLength {

struct NiPathController
{
    uint8_t pad0[0x58];
    NiPosData* m_spPathData;
    uint8_t pad60[0x8];
    float* m_pfPartialLength;
    float m_fTotalLength;

    float NiPathController_GetTotalPathLength() const;
};

void* NiMalloc_uint64(unsigned __int64);
void NiFree_NiMemoryDefines(void*);
float NiPathController_PathLength(const void*, int, int, float);

float NiPathController::NiPathController_GetTotalPathLength() const
{
    if (0.0f > m_fTotalLength)
    {
        unsigned int uiNumKeys = m_spPathData ? m_spPathData->m_uiNumKeys : 0;
        NiFree_NiMemoryDefines(m_pfPartialLength);
        const_cast<NiPathController*>(this)->m_pfPartialLength = (float*)NiMalloc_uint64((unsigned __int64)uiNumKeys * sizeof(float));
        m_pfPartialLength[0] = 0.0f;

        unsigned int uiNumKeysMinus1 = uiNumKeys - 1;
        for (unsigned int ui = 0, uiNext = 1; ui < uiNumKeysMinus1; ui++, uiNext++)
        {
            float fLen = NiPathController_PathLength(this, ui, uiNext, 1.0f);
            m_pfPartialLength[uiNext] = fLen + m_pfPartialLength[ui];
        }

        const_cast<NiPathController*>(this)->m_fTotalLength = m_pfPartialLength[uiNumKeysMinus1];
    }
    return m_fTotalLength;
}
}   // namespace ns_NiPathController_GetTotalPathLength

// @f4 0x141c41200  gamebryo/corelibs/nianimation/NiPathController.cpp:635
namespace ns_NiPathController_ProcessClone {
// Finishes cloning a path controller: its base class's part, then its position data and float data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_ProcessClone(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};



// src: RTTI (NiPathController); its two data fields named by their RTTI types.
class NiPathController : public NiTimeController
{
public:
    void NiPathController_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x48];
    NiPosData* posData;
    NiFloatData* floatData;
};

void NiPathController::NiPathController_ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::NiTimeController_ProcessClone(kCloning);
    if (posData)
        posData->ProcessClone(kCloning);
    if (floatData)
        floatData->ProcessClone(kCloning);
}
}   // namespace ns_NiPathController_ProcessClone

// @f4 0x141c41250  gamebryo/corelibs/nianimation/NiPathController.cpp:26
namespace ns_NiPathController_ctor {
class NiTimeController_ctor_
{
public:
    NiTimeController_ctor_() throw();
    virtual ~NiTimeController_ctor_() throw();
    char data08[0x48 - 0x8];
};
struct NiTFlags_u16
{
    NiTFlags_u16() throw() : m_uiFlags(0) {}
    unsigned short m_uiFlags;
};

// src: RTTI
class NiPathController : public NiTimeController_ctor_
{
public:
    enum BankDir { BANK_NEGATIVE = -1, BANK_POSITIVE = 1 };
    virtual ~NiPathController() throw();
protected:
    NiPathController(NiPosData* pkPathData, NiFloatData* pkPctData) throw();
public:
    NiTFlags_u16 m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

// src: PC_PDB_2019 0x141c41250
NiPathController::NiPathController(NiPosData* pkPathData, NiFloatData* pkPctData) throw()
    : m_spPathData(pkPathData), m_spPctData(pkPctData)
{
    unsigned short* pf = &m_uFlags.m_uiFlags;
    *pf = 0;
    m_uiLastPathIdx = 0;
    m_uiLastPctIdx = 0;
    *pf &= 0xffcb;
    m_fMaxBankAngle = 0.0f;
    m_fSmoothing = 0.0f;
    m_eBankDir = BANK_POSITIVE;
    m_sFollowAxis = 0;
    *pf &= 0xffbf;
    *pf |= 2;
    m_fMaxCurvature = 0.0f;
    m_pfPartialLength = 0;
    m_fTotalLength = -1.0f;
    *pf |= 1;
}
}   // namespace ns_NiPathController_ctor

// @f4 0x141c41300  gamebryo/corelibs/nianimation/NiPathController.cpp:336
namespace ns_NiPathController_GenPathInterp {
class NiPosKey
{
public:
    float time;

    const NiPosKey& At(unsigned int index, unsigned char stride) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(this);
        return *reinterpret_cast<const NiPosKey*>(data + index * stride);
    }
};

typedef void (*PositionInterp)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionInterp NiAnimationKey_ms_interps_6[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int keyCount;
    NiPosKey* keys;
    int interpolationType;
    unsigned char keySize;
};

template<class T> class NiPointer
{
public:
    T* ptr;
};


class NiPathController : public NiTimeController
{
protected:
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);
private:
    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx, m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength, m_fMaxBankAngle, m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

NiPoint3 NiPathController::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->interpolationType;
        stride = m_spPathData.ptr->keySize;
        keys = m_spPathData.ptr->keys;
    }
    else
    {
        type = 0;
        stride = 0;
        keys = 0;
    }
    NiPoint3 result;
    NiAnimationKey_ms_interps_6[type](fNormTime, &keys->At(iI1, stride), &keys->At(iI2, stride), &result);
    return result;
}
}   // namespace ns_NiPathController_GenPathInterp

// @f4 0x141c42250  gamebryo/corelibs/nianimation/NiPathController.cpp:129
namespace ns_NiPathController_SetConstantVelocityData {
// Computes the object's current value.  src: reasoned name
extern "C" float NiPathController_GetTotalPathLength(void* aSelf);

// The object.  src: reasoned name
struct NiPathController
{
    char pad000[0x48];
    unsigned short m_uFlags;  // 0x48
    char pad04A[0x26];
    float m_fTotalLength;                // 0x70
    void SetConstantVelocityData();
};

// Refreshes the value when the object is dirty.
// src: reasoned name
void NiPathController::SetConstantVelocityData()
{
    if (m_uFlags & 1)
    {
        float* pValue = &m_fTotalLength;
        *pValue = NiPathController_GetTotalPathLength(this);
        m_uFlags &= 0xFFFE;
    }
}
}   // namespace ns_NiPathController_SetConstantVelocityData

// @f4 0x141c42410  gamebryo/corelibs/nianimation/NiPathController.cpp:653
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPathController_CreateObject();

void CreateNS_NiPathController_Create(void)
{
    NiPathController_CreateObject();
    return;
}

// @f4 0x141c42420  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathController {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathController(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiPathController

// @f4 0x141c42440  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiPathController_BankDir {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiPathController_BankDir(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPathController_BankDir

// @f4 0x141c42460  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiPathController {

// src: RTTI (class key)
class NiPathController;


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiPathController>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiPathController>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiPathController>);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiPathController

// @f4 0x141c42480  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141c424a0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathController {
struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(uint64_t value, uint64_t count);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream
{
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

void NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathController(NiStream* kStream, uint64_t value)
{
    NiBinaryStream* subObject = kStream->m_pkIstr;
    uint64_t result = subObject->DoRead(value, 2);
    subObject->m_uiAbsoluteCurrentPos += result;
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiPathController

// @f4 0x141c424d0  gamebryo/corelibs/nimain/NiStream.inl:42
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiPathController_BankDir(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c42500  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathController {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathController(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiPathController

// @f4 0x141c42530  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_NiPathController_BankDir {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveEnum_NiPathController_BankDir(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPathController_BankDir

// @f4 0x141c42580
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPathController_dtor(void*, int);

void* NiPathController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPathController_dtor(apArg1, apArg2);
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

// @f4 0x141c42670  gamebryo/corelibs/nianimation/NiPathController.h:39
namespace ns_NiPathController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPathController_ms_RTTI;

class NiPathController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPathController::GetRTTI() const
{
    return &NiPathController_ms_RTTI;
}
}   // namespace ns_NiPathController_GetRTTI

// @f4 0x141c42680  gamebryo/corelibs/nianimation/NiPathController.inl:188
class NiPathController;

bool NiPathController_IsTransformController(const NiPathController*)
{
    return true;
}

// @f4 0x141c42690  gamebryo/corelibs/nianimation/NiPathController.inl:71
namespace ns_NiPathController_SetAllowFlip {
// NiPathController_SetAllowFlip: sets or clears flag 0x4 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct NiPathController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint16_t m_uFlags;  // 48

    void NiPathController_SetAllowFlip(bool a_set);
};

void NiPathController::NiPathController_SetAllowFlip(bool bAllowFlip)
{
    if (bAllowFlip) {
        m_uFlags |= 0x4;
    } else {
        m_uFlags &= ~0x4;
    }
}
}   // namespace ns_NiPathController_SetAllowFlip

// @f4 0x141c426b0  gamebryo/corelibs/nianimation/NiPathController.inl:81
namespace ns_NiPathController_SetBank {
// NiPathController_SetBank: sets or clears flag 0x8 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct NiPathController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint16_t m_uFlags;  // 48

    void NiPathController_SetBank(bool a_set);
};

void NiPathController::NiPathController_SetBank(bool bBank)
{
    if (bBank) {
        m_uFlags |= 0x8;
    } else {
        m_uFlags &= ~0x8;
    }
}
}   // namespace ns_NiPathController_SetBank

// @f4 0x141c426d0  gamebryo/corelibs/nianimation/NiPathController.inl:91
namespace ns_NiPathController_SetBankDir {
struct NiPathController {
    char m_pad[0x84];
    int m_eBankDir;
    void SetBankDir(int v);
};

void NiPathController::SetBankDir(int eDir) { m_eBankDir = eDir; }
}   // namespace ns_NiPathController_SetBankDir

// @f4 0x141c426e0  gamebryo/corelibs/nimain/niflags.h:43
// Sets or clears the given bits of a 16-bit flag word.
void NiTFlags_unsigned_short_NiPathController_SetBit(uint16_t* flags, bool set, uint16_t mask)
{
    if (set)
        *flags |= mask;
    else
        *flags &= ~mask;
}

// @f4 0x141c42700  gamebryo/corelibs/nianimation/NiPathController.h:43
namespace ns_NiPathController_SetBit {
struct NiPathController {
    char pad[0x48]; unsigned short flags;
    void NiPathController_SetBit(bool set, unsigned short mask);
};
void NiPathController::NiPathController_SetBit(bool bVal, unsigned short uMask) {
    if (bVal) flags |= uMask;
    else flags &= ~uMask;
}
}   // namespace ns_NiPathController_SetBit

// @f4 0x141c42720  gamebryo/corelibs/nianimation/NiPathController.inl:173
namespace ns_NiPathController_SetCVDataNeedsUpdate {
// NiPathController_SetCVDataNeedsUpdate: sets or clears flag 0x1 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct NiPathController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint16_t m_uFlags;  // 48

    void NiPathController_SetCVDataNeedsUpdate(bool a_set);
};

void NiPathController::NiPathController_SetCVDataNeedsUpdate(bool bUpdate)
{
    if (bUpdate) {
        m_uFlags |= 0x1;
    } else {
        m_uFlags &= ~0x1;
    }
}
}   // namespace ns_NiPathController_SetCVDataNeedsUpdate

// @f4 0x141c42740  gamebryo/corelibs/nianimation/NiPathController.inl:101
namespace ns_NiPathController_SetConstVelocity {
// Minimal stand-in for the path-controller object; only the fields used here are modelled.
struct NiPathController {
    uint8_t  pad0[0x48];
    uint16_t m_uFlags;            // 0x48
    uint8_t  pad4A[0x70 - 0x4A];
    float    m_fTotalLength;  // 0x70
    void SetConstVelocity(bool enable);
};

// 0x141c41100: returns the controller's total path length.
float NiPathController_GetTotalPathLength(const NiPathController* controller);

void NiPathController::SetConstVelocity(bool bConstVelocity) {
    if (bConstVelocity) {
        m_uFlags |= 0x10;
        if (m_uFlags & 1) {
            float* length = &m_fTotalLength;
            uint16_t* flags = &m_uFlags;
            *length = NiPathController_GetTotalPathLength(this);
            *flags &= 0xfffe;
        }
    } else {
        m_uFlags &= 0xffef;
    }
}
}   // namespace ns_NiPathController_SetConstVelocity

// @f4 0x141c42870  gamebryo/corelibs/nianimation/NiPathController.inl:183
namespace ns_NiPathController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct NiPathController
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiPathController_TargetIsRequiredType(const NiPathController* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiPathController_TargetIsRequiredType

// @f4 0x142af1ad0  gamebryo/corelibs/nianimation/NiPathController.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPathController_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPathController type by name.  src: STRING "NiPathController"
void init_NiPathController_ms_RTTI()
{
    NiRTTI_ctor(&NiPathController_ms_RTTI, "NiPathController", &NiTimeController_ms_RTTI);
}

// src/f4staging/f4blk_1406f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406f8ad0
namespace f4m_1406f8ad0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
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

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    // src: reasoned name (slot 5, the type name saved before the state)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (SandBoxTarget)
struct SandBoxTarget
{
    void SaveGame(BGSSaveFormBuffer* buffer) const;

    uint8_t pad00[0x14];
};

// src: PC_PDB_2019 (SandboxFurnitureInfo)
struct SandboxFurnitureInfo
{
    uint32_t uiFurniture;
    uint8_t pad04[0x50 - 0x04];
};

// src: symbol map (BSTArray<SandBoxTarget, BSTArrayHeapAllocator>)
class SandBoxTargetArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandBoxTarget& operator[](uint32_t index) const { return static_cast<SandBoxTarget*>(data)[index]; }
};

// src: symbol map (BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>)
class SandboxFurnitureInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandboxFurnitureInfo& operator[](uint32_t index) const { return static_cast<SandboxFurnitureInfo*>(data)[index]; }
};

class PackageTarget;
class BSActorPathingMessageQueue;

namespace BGSSandbox
{
    enum STATE { };
    enum PROCEDURE { };
    enum ACTIVITY { };
}

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureSandboxExecState)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    BGSSandbox::STATE eState;                                       // 08
    SandBoxTargetArray PotentialTargets;                            // 10
    SandboxFurnitureInfoArray PotentialFurnitures;                  // 28
    const IAIWorldLocation* pLocation;                              // 40
    const PackageTarget* pAllowedTargets;                           // 48
    BSTSmartPointer<BSPathingRequest> spPathRequest;                // 50
    BSActorPathingMessageQueue* spPathToFurnitureQueue;             // 58
    int32_t iNumPendingPathRequests;                                // 60
    uint32_t uiBitFlag;                                             // 64
    BGSSandbox::PROCEDURE eProcedure;                               // 68
    IProcedureTreeExecState* pProcedureExecState;                   // 70
    BGSPackageDataRef TargetWrapper;                                // 78
    float fProcedureDuration;                                       // 98
    float fLastTimeChanged;                                         // 9c
    AITimeStamp NextTimeToChangeLocations;                          // a0
    AITimeStamp NextTimeToScanWorld;                                // a4
    AITimeStamp AtLocationLongEnough;                               // a8
    int32_t iIdleMarkers;                                           // ac
    float HeightUp;                                                 // b0
    float HeightDown;                                               // b4
    ObjectRefHandle hCurrentTargetObject;                           // b8
    uint8_t cCurrentTargetMarker;                                   // bc
    ObjectRefHandle hPrevTargetObject;                              // c0
    uint32_t iActivityStartDay;                                     // c4
    float fActivityStartHour;                                       // c8
    float fActivityDuration;                                        // cc
    float fEnergy;                                                  // d0
    float fMinWanderDist;                                           // d4
    BGSSandbox::ACTIVITY eActivity;                                 // d8
    uint8_t ucProcedureWeight[7];                                   // dc
    bool bStarted;                                                  // e3
    bool bShouldPickNewProcedure;                                   // e4
    bool bChair;                                                    // e5
    bool bBed;                                                      // e6
    bool bWanderPreferred;                                          // e7
    bool bMightHaveNextLocation;                                    // e8
    bool bReservationWasStolen;                                     // e9
    bool bUseOwnedOnly;                                             // ea
    bool bSceneFiller;                                              // eb
};

// src: PC_PDB_2019 0x1406f8ad0
void BGSProcedureSandboxExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eProcedure, sizeof(eProcedure), sizeof(eProcedure), 0);
    apSaveGameBuffer->Write(fProcedureDuration);
    apSaveGameBuffer->Write(fLastTimeChanged);
    apSaveGameBuffer->Write(bStarted);
    NextTimeToChangeLocations.SaveGame(apSaveGameBuffer);
    NextTimeToScanWorld.SaveGame(apSaveGameBuffer);
    AtLocationLongEnough.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bShouldPickNewProcedure);
    apSaveGameBuffer->Write(bChair);
    apSaveGameBuffer->Write(bBed);
    apSaveGameBuffer->Write(bWanderPreferred);
    apSaveGameBuffer->Write(iIdleMarkers);
    apSaveGameBuffer->Write(cCurrentTargetMarker);
    apSaveGameBuffer->Write(iActivityStartDay);
    apSaveGameBuffer->Write(fActivityStartHour);
    apSaveGameBuffer->Write(fActivityDuration);
    apSaveGameBuffer->Write(fEnergy);
    apSaveGameBuffer->SaveDataEndian(&eActivity, sizeof(eActivity), sizeof(eActivity), 0);
    apSaveGameBuffer->SaveDataEndian(ucProcedureWeight, sizeof(ucProcedureWeight), sizeof(ucProcedureWeight[0]), 0);
    SaveRef(apSaveGameBuffer, hCurrentTargetObject);
    SaveRef(apSaveGameBuffer, hPrevTargetObject);
    const SandBoxTargetArray* targets = &PotentialTargets;
    const uint32_t targetCount = targets ? PotentialTargets.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(targetCount);
    for (uint32_t i = 0; i < targetCount; ++i)
        (*targets)[i].SaveGame(apSaveGameBuffer);
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    if (pProcedureExecState) {
        apSaveGameBuffer->SaveString(pProcedureExecState->GetSaveTypeName().QString(), 0);
        pProcedureExecState->SaveGame(apSaveGameBuffer, apCustomData);
    } else {
        apSaveGameBuffer->SaveString("", 0);
    }
    apSaveGameBuffer->Write(uiBitFlag);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(fMinWanderDist);
    apSaveGameBuffer->Write(bReservationWasStolen);
    apSaveGameBuffer->Write(bSceneFiller);
    apSaveGameBuffer->Write(bUseOwnedOnly);
    apSaveGameBuffer->Write(HeightUp);
    apSaveGameBuffer->Write(HeightDown);
    const SandboxFurnitureInfoArray* furnitures = &PotentialFurnitures;
    const uint32_t furnitureCount = furnitures ? PotentialFurnitures.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(furnitureCount);
    for (uint32_t i = 0; i < furnitureCount; ++i)
        apSaveGameBuffer->Write((*furnitures)[i].uiFurniture);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_1406f8ad0

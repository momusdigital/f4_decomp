// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/BSTDerivedCreator.h"
#include "shared/Collector.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/Resource.h"
#include "shared/ResourceSlot.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/BGSPackageDataList.h"
#include "TESForm.h"
#include "shared/BSPathingRequest.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "AITimeStamp.h"
#include "shared/Form.h"
#include "shared/BGSProcedureParamInfo.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/CustomActorPackageData.h"
#include "enums/BSContainer.h"

// @f4 0x1400275f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureStayAway_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureStayAway_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureStayAway_lambda_3917b636_operator_call

// @f4 0x140027640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureStayAway_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureStayAway_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureStayAway_lambda_4b841932_operator_call

// @f4 0x140027690  shared/ai/BGSProcedureStayAway.cpp:93
namespace ns_BGSProcedureStayAway_GetNumParamsExpected {
class BGSProcedureStayAway;

unsigned int BGSProcedureStayAway_GetNumParamsExpected(const BGSProcedureStayAway*)
{
    return 0x6u;
}
}   // namespace ns_BGSProcedureStayAway_GetNumParamsExpected

// @f4 0x1400276a0  shared/ai/BGSProcedureStayAway.cpp:100
// Always false (a trivial override).
bool BGSProcedureStayAway_GetCanSucceed()
{
    return false;
}

// @f4 0x1400276b0  shared/ai/BGSProcedureStayAway.cpp:107
// Always true (a trivial override).
bool BGSProcedureStayAway_GetMentalOnly()
{
    return true;
}

// @f4 0x1400276c0  shared/ai/BGSProcedureStayAway.cpp:128
namespace ns_BGSProcedureStayAway_Process {
class BGSProcedureStayAway;
extern "C" int Actor_GetProcessLevel(void*);
extern "C" void BGSProcedureStayAway_UpdateExecState(void*, void*);
extern "C" void BGSProcedureStayAwayExecState_ProcessHigh(void*, void*);
struct Actor { char pad[0x300]; void* p300; };
struct BGSProcessParams { Actor* p0; };
struct BGSProcessContext { BGSProcessParams* p0; void* p8; };
void BGSProcedureStayAway_Process(void* self, BGSProcessContext* arContext)
{
    Actor* p = arContext->p0->p0;
    if (!p->p300) return;
    if (Actor_GetProcessLevel(p)) return;
    if (!arContext->p0->p0->p300) return;
    void* p8 = arContext->p8;
    BGSProcedureStayAway_UpdateExecState(self, arContext);
    BGSProcedureStayAwayExecState_ProcessHigh(p8, arContext);
}
}   // namespace ns_BGSProcedureStayAway_Process

// @f4 0x140027730  shared/ai/BGSProcedureStayAway.cpp:114
namespace ns_BGSProcedureStayAway_InitSDM {
class BGSProcedureStayAway; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureStayAway, IProcedure>     ProcedureStayAwayCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
extern "C" uint64_t      autoRegBGSProcedureStayAway;
extern "C" uint32_t      S17_BGSProcedureStayAway;
extern "C" void          atexit_BGSProcedureStayAway_InitSDM_autoRegBGSProcedureStayAway();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureStayAwayFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes.Assign( "StayAway" );

    if ( ( S17_BGSProcedureStayAway & 1 ) == 0 )
    {
        S17_BGSProcedureStayAway |= 1;
        void* self = new ( &autoRegBGSProcedureStayAway )
            AutoRegisterFactory<ProcedureStayAwayCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureStayAway ) AutoRegisterCreator<BGSProcedureStayAway, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureStayAway_InitSDM_autoRegBGSProcedureStayAway );
    }
}
}   // namespace ns_BGSProcedureStayAway_InitSDM

// @f4 0x140027860  shared/ai/BGSProcedureStayAway.cpp:150
namespace ns_BGSProcedureStayAway_UpdateExecState {
class TESPackage;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectHandle;

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList() throw();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin() throw();
  BSTArrayConstIterator<ObjectListItem> End() const throw();
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class FloatData : public IPackageData {
public:
  float value;
};
class IntData : public IPackageData {
public:
  int value;
};

class BGSProcedureStayAwayExecState {
public:
  void *vtable;
  char pad8[8];
  int iData10;
  float fData14;
  int iData18;
  char pad1c[0x14];
  unsigned uiAvoidedCount;
  char pad34[4];
  bool bData38;
  bool bData39;

protected:
  void AddAvoidedRef(ObjectHandle ahRef) throw();
  friend class BGSProcedureStayAway;
};

struct BGSProcessParams {
  Actor *rProcessingActor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *package;
  BGSProcedureStayAwayExecState *state;
  BGSPackageDataList &Data() const { return *package->PackageData; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

extern float fAIDistanceRadiusMinLocation_uValue_str;

class BGSProcedureStayAway : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const
      throw() {
    return Parameters.GetParam(index, context.Data());
  }

  bool GetBool(const BGSProcessContext &context, unsigned index) const throw() {
    IPackageData *pParam = Param(context, index);
    return pParam ? pParam->Boolean() : false;
  }

protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x140027860
void BGSProcedureStayAway::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureStayAwayExecState *pState = arContext.state;
  Actor &rProcessingActor = *arContext.package->rProcessingActor;
  BGSPackageDataList &data = *arContext.package->PackageData;
  if (pState->uiAvoidedCount == 0) {
    TargetData *pTarget =
        static_cast<TargetData *>(Parameters.GetParam(0, data));
    if (pTarget) {
      TargetContext targContext(rProcessingActor, arContext.package->package);
      ObjectListIterInterface *pList = pTarget->GetObjectList();
      if (pList) {
        BSTArrayIterator<ObjectListItem> iter = pList->Begin();
        BSTArrayConstIterator<ObjectListItem> end = pList->End();
        for (; iter.current != end.current; ++iter.current)
          pState->AddAvoidedRef(iter.current->GetTarget(targContext));
      } else {
        pState->AddAvoidedRef(pTarget->GetTarget(targContext));
      }
    }
  }
  FloatData *pDistance =
      static_cast<FloatData *>(Parameters.GetParam(2, data));
  IntData *pData3 = static_cast<IntData *>(Parameters.GetParam(3, data));
  IntData *pData1 = static_cast<IntData *>(Parameters.GetParam(1, data));
  pState->fData14 =
      pDistance->value > fAIDistanceRadiusMinLocation_uValue_str ? pDistance->value : fAIDistanceRadiusMinLocation_uValue_str;
  pState->iData18 = pData3->value;
  pState->iData10 = pData1->value;
  pState->bData38 = GetBool(arContext, 4);
  pState->bData39 = GetBool(arContext, 5);
}
}   // namespace ns_BGSProcedureStayAway_UpdateExecState

// @f4 0x140027a30  shared/ai/BGSProcedureStayAway.cpp:198
namespace ns_BGSProcedureStayAway_ProcessHigh {
class BGSProcedureStayAway;
extern "C" void BGSProcedureStayAway_UpdateExecState(void*, void*);
extern "C" void BGSProcedureStayAwayExecState_ProcessHigh(void*, void*);
struct Actor { char pad[0x300]; void* p300; };
struct BGSProcessParams { Actor* p0; };
struct BGSProcessContext { BGSProcessParams* p0; void* p8; };
void BGSProcedureStayAway_ProcessHigh(void* self, BGSProcessContext* arContext)
{
    if (!arContext->p0->p0->p300) return;
    void* p8 = arContext->p8;
    BGSProcedureStayAway_UpdateExecState(self, arContext);
    BGSProcedureStayAwayExecState_ProcessHigh(p8, arContext);
}
}   // namespace ns_BGSProcedureStayAway_ProcessHigh

// @f4 0x140027cc0  shared/ai/BGSProcedureStayAway.cpp:414
void FUN_0(BSTArrayHeapAllocator* allocators)
{
    BSTArrayHeapAllocator* allocator = allocators + 2;
    if (allocator->data) {
        allocator->Deallocate();
        reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
    }
}

// @f4 0x140027cf0  shared/ai/BGSProcedureStayAway.cpp:389
extern "C" void* AIProcess_GetPackageThatIsRunning_2(void*);
extern "C" void Actor_EndInterruptPackage(void*, int);
struct S { char pad[0x300]; void* p300; };
void BGSProcedureStayAwayExecState_CleanUp(void* self, S** pp)
{
    S* s = *pp;
    void* p = s->p300;
    if (!p) return;
    void* r = AIProcess_GetPackageThatIsRunning_2(p);
    if (*(uint32_t*)((char*)r + 0xc0) != 50) return;
    Actor_EndInterruptPackage(s, 0);
}

// @f4 0x140027d30  shared/ai/BGSProcedureStayAway.cpp:346
namespace ns_BGSProcedureStayAwayExecState_SaveGame {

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
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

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
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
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


// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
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
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};


// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};


// src: PC_PDB_2019 (BGSProcedureStayAwayExecState)
class BGSProcedureStayAwayExecState : public IProcedureTreeExecState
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

    BSTSmartPointer<BSPathingRequest> spRequest;            // 08
    float fStayAwayDist;                                    // 10
    float fDestinationRadius;                               // 14
    float fAvoidNodeRadius;                                 // 18
    ObjectRefHandleArray AvoidRefsA;                        // 20
    bool bQuiet;                                            // 38
    bool bFaceTarget;                                       // 39
};

// src: PC_PDB_2019 0x140027d30
void BGSProcedureStayAwayExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    apSaveGameBuffer->Write(fStayAwayDist);
    apSaveGameBuffer->Write(fDestinationRadius);
    apSaveGameBuffer->Write(fAvoidNodeRadius);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
    apSaveGameBuffer->Write(bQuiet);
    apSaveGameBuffer->Write(bFaceTarget);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureStayAwayExecState_SaveGame

// @f4 0x140027f50  shared/ai/BGSProcedureStayAway.cpp:364
namespace ns_BGSProcedureStayAwayExecState_LoadGame {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    void BGSLoadGameBuffer_LoadStringA_BSFixedString(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};






// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};




// src: PC_PDB_2019 (BGSProcedureStayAwayExecState)
class BGSProcedureStayAwayExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    BSTSmartPointer<BSPathingRequest> spRequest;                                        // 08
    float fStayAwayDist;                                                                // 10
    float fDestinationRadius;                                                           // 14
    float fAvoidNodeRadius;                                                             // 18
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> AvoidRefsA;         // 20
    bool bQuiet;                                                                        // 38
    bool bFaceTarget;                                                                   // 39
};

// src: PC_PDB_2019 0x140027f50
void BGSProcedureStayAwayExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    apLoadGameBuffer->LoadDataEndian(&fStayAwayDist, sizeof(fStayAwayDist), sizeof(fStayAwayDist));
    apLoadGameBuffer->LoadDataEndian(&fDestinationRadius, sizeof(fDestinationRadius), sizeof(fDestinationRadius));
    apLoadGameBuffer->LoadDataEndian(&fAvoidNodeRadius, sizeof(fAvoidNodeRadius), sizeof(fAvoidNodeRadius));
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    AvoidRefsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(AvoidRefsA[i]);
    apLoadGameBuffer->LoadDataEndian(&bQuiet, sizeof(bQuiet), sizeof(bQuiet));
    apLoadGameBuffer->LoadDataEndian(&bFaceTarget, sizeof(bFaceTarget), sizeof(bFaceTarget));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    stream.Stream().ReadRequest(spRequest);
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureStayAwayExecState_LoadGame

// @f4 0x140028060  shared/ai/BGSProcedureStayAway.cpp:381
// Does nothing (an empty override or callback).
void BGSProcedureStayAwayExecState_InitLoadGame()
{
}

// @f4 0x140028260  shared/ai/BGSProcedureStayAway.cpp:292
void BGSProcedureStayAwayExecState_AddAvoidedRef(void* self, const uint32_t* value)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<unsigned char*>(self) + 0x20);
    BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);

    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t index = invalidIndex;
    for (uint32_t i = 0; i < array->size && index == invalidIndex; ++i) {
        if (static_cast<const uint32_t*>(allocator->data)[i] == *value)
            index = i;
    }

    if (index == invalidIndex) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        index = array->AddUninitialized(functor, allocator->capacity, sizeof(uint32_t));
        if (index != invalidIndex) {
            uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
            if (item)
                *item = *value;
        }
    }
}

// @f4 0x140028300  shared/ai/BGSProcedureStayAway.cpp:300
namespace ns_BGSProcedureStayAwayExecState_RemoveAvoidedRef {
// Array of 32-bit IDs.
struct IDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* items() { return (uint32_t*)data; }

    uint32_t Find(const uint32_t& id)
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == id)
                index = i;
        }
        return index;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tailCount = size - index - count;
        uint32_t moveCount = count;
        if (tailCount < count)
            moveCount = tailCount;
        MoveItems(data, index, size - moveCount, moveCount, 4);
        size -= count;
    }
};

struct BGSProcedureStayAwayExecState
{
    uint8_t pad00[0x20];
    IDArray ids;  // 0x20

    void BGSProcedureStayAwayExecState_RemoveAvoidedRef(const uint32_t& id);
};

// Removes the first occurrence of the ID, filling its slot from the end of the array.
void BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState_RemoveAvoidedRef(const uint32_t& ahRef)
{
    uint32_t index = ids.Find(ahRef);
    if (index < ids.size)
        ids.RemoveFast(index, 1);
}
}   // namespace ns_BGSProcedureStayAwayExecState_RemoveAvoidedRef

// @f4 0x140028730  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureStayAway_lambda_0593fafb_operator_call {
extern "C" void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);
int BGSProcedureStayAway_lambda_0593fafb_operator_call(void** self)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureStayAway_lambda_0593fafb_operator_call

// @f4 0x140028760  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureStayAway_lambda_91a42b29_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);
int BGSProcedureStayAway_lambda_91a42b29_operator_call(void** self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*self);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureStayAway_lambda_91a42b29_operator_call

// @f4 0x140028780  shared/ai/BGSProcedureStayAway.cpp:421
namespace ns_UnitTestBGSProcedureStayAway {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureStayAway

// @f4 0x140028840  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureStayAway_lambda_bf8f52c9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1400288c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureStayAway_lambda_19c585d7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureStayAway_lambda_19c585d7_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureStayAway_lambda_19c585d7_operator_call

// @f4 0x140028970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureStayAway_lambda_3316f5d2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureStayAway_lambda_3316f5d2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureStayAway_lambda_3316f5d2_operator_call

// @f4 0x1400289c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureStayAway_lambda_3316f5d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureStayAway_lambda_3316f5d2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureStayAway_lambda_3316f5d2_helper_func_cdecl

// @f4 0x140028a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureStayAway_lambda_326c8701_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSProcedureStayAway_lambda_326c8701_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureStayAway_lambda_326c8701_operator_call

// @f4 0x140028a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureStayAway_lambda_326c8701_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureStayAway_lambda_326c8701_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureStayAway_lambda_326c8701_helper_func_cdecl

// @f4 0x140028af0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureStayAway_lambda_29b9aa74_operator_call {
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
}   // namespace ns_BGSProcedureStayAway_lambda_29b9aa74_operator_call

// @f4 0x140028b30  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureStayAway_lambda_1158f7be_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedureStayAway_lambda_1158f7be_operator_call(void** a)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*(void**)*a);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureStayAway_lambda_1158f7be_operator_call

// @f4 0x140028b70  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureStayAway_lambda_fb5cd639_operator_call {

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

uint32_t BGSProcedureStayAway_lambda_fb5cd639_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSProcedureStayAway_lambda_fb5cd639_operator_call

// @f4 0x140028bd0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSProcedureStayAway {
// src: PC_PDB_2019 0x140028bd0
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingAvoidNode const&>
// (Shared/AI/BGSProcedureStayAway.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class BSPathingAvoidNode {
public:
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    unsigned int eType;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const BSPathingAvoidNode&>(unsigned int, unsigned int, const BSPathingAvoidNode&);
}   // namespace ns_BSTArray_ConstructItems_BGSProcedureStayAway

// @f4 0x140028da0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray(const Arr* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (((const uint32_t*)arArray->data)[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTArray

// @f4 0x140028df0  bscore/bstarrayalg.h:220
struct FormIdArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArray(const uint32_t& formId) const;
};

uint32_t FormIdArray::Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArray(const uint32_t& formId) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == formId)
            found = index;
    }
    return found;
}

// @f4 0x140028e40  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BGSProcedureStayAway {
struct IntArray {
    int* data;
    char pad[8];
    int count;
};

bool IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BGSProcedureStayAway(IntArray* arArray, int* arValue)
{
    unsigned int count = (unsigned int)arArray->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arArray->data[i] == *arValue) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BGSProcedureStayAway

// @f4 0x140028ea0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BGSProcedureStayAway {
struct IntArray {
    int* data;
    char pad[8];
    int count;
};

bool IsInArray_BGSProcedureStayAway(IntArray* arArray, int* arValue)
{
    unsigned int count = (unsigned int)arArray->count;
    int found = -1;
    unsigned int i = 0;
    if (count != 0) {
        do {
            if (found != -1) break;
            if (arArray->data[i] == *arValue) found = (int)i;
            i++;
        } while (i < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BGSProcedureStayAway

// @f4 0x140028f00  bssystem/bstcreatefactory.h:124
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureStayAway;
// vtable of AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSProcedureStayAway;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureStayAway, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureStayAway(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureStayAway;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureStayAway;
    return creator;
}

// @f4 0x140028f50  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureStayAway {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureStayAway;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureStayAway, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureStayAway(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureStayAway;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureStayAway

// @f4 0x140028fb0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ParameterArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ParameterArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ParameterArray storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped();
};

// src: RTTI typed procedure and its StayAway parameter table.
template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::BGSProcedureTyped() {}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_ctor

// @f4 0x140029010  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct IntegerArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_InitialReserve(BSTArrayBase* array,
                        BSTArrayBase::IAllocatorFunctor* allocator,
                        unsigned int count, unsigned int itemSize);

// src: reasoned name; initializes a heap-backed array and reserves four-byte elements.
IntegerArrayStorage* InitializeIntegerArrayWithCapacity(
    IntegerArrayStorage* array, unsigned int aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, &allocator, aiReserveSize, 4);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x140029070  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor

// @f4 0x1400290b0  bsmain/bstarrayptr.h:48
namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct LocalS { char pad[0x10]; char pad2[8]; int field18; };

LocalS* BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor(LocalS* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((char*)self + 0x10);
    self->field18 = 0;
    return self;
}
}   // namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_ctor

// @f4 0x140029110  shared/ai/BGSProcedureStayAway.h:57
namespace ns_BGSProcedureStayAway_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ParameterArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ParameterArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ParameterArray storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Procedure, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Procedure {
public:
    BGSProcedureTyped() {}
};

class BGSProcedureStayAway : public BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    BGSProcedureStayAway();
};

// src: RTTI StayAway procedure and its typed procedure base.
BGSProcedureStayAway::BGSProcedureStayAway() {}
}   // namespace ns_BGSProcedureStayAway_ctor

// @f4 0x1400291d0
namespace ns_BSPathingAvoidNodeArray_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
struct BSPathingAvoidNodeArray { char pad[0x18]; uint32_t f18; };
void* BSPathingAvoidNodeArray_ctor(BSPathingAvoidNodeArray* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor((char*)self + 0x10);
    self->f18 = 0;
    return self;
}
}   // namespace ns_BSPathingAvoidNodeArray_ctor

// @f4 0x140029250  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSProcedureStayAway {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureStayAway();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::BSTArray_dtor_BGSProcedureStayAway()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureStayAway

// @f4 0x140029290  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPathingAvoidNodeArray::BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor

// @f4 0x140029310  bsmain/bstarrayptr.h:62
namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayLength
{
    uint32_t count;
};

struct Array
{
    ArrayStorage storage;
    ArrayLength length;

    void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayLength* length);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void Array::BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor()
{
    if (storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        length.count = 0;
    }
    if (storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        length.count = 0;
    }
    BSTArrayBase_dtor(&length);
    return BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace ns_BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_dtor

// @f4 0x140029410
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureStayAway {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureStayAway(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureStayAway
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029460
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureStayAway {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureStayAway(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureStayAway
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400294b0
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_IAITarget {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_dtor_IAITarget(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_IAITarget
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140029500
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureStayAwayParamTypes {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureBase_dtor(void* object);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureStayAwayParamTypes(void* object, unsigned int flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureStayAwayParamTypes

// @f4 0x140029560
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureStayAwayExecState {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* BGSTypedItem_scalar_deleting_dtor_BGSProcedureStayAwayExecState(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureStayAwayExecState
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1400295b0
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureStayAway_IProcedure_scalar_deleting_dtor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_scalar_deleting_dtor
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140029600
namespace ns_BGSProcedureStayAway_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureStayAway, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureStayAway
{
public:
	virtual ~BGSProcedureStayAway() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureStayAway_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureStayAway::BGSProcedureStayAway_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureStayAway::~BGSProcedureStayAway();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureStayAway_scalar_deleting_dtor

// @f4 0x140029660
namespace ns_BGSProcedureStayAwayExecState_scalar_deleting_dtor {
class BGSProcedureStayAwayExecState {
public:
    void* BGSProcedureStayAwayExecState_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureStayAwayExecState_dtor(void* object);

void* BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState_scalar_deleting_dtor(unsigned int flags)
{
    BGSProcedureStayAwayExecState_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSProcedureStayAwayExecState_scalar_deleting_dtor

// @f4 0x1400296c0  bscore/BSTArray.inl:584
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_Add_BGSProcedureStayAway(UInt32Array* array, const uint32_t* value)
{
    return array->PushBack(*value);
}

// @f4 0x140029720  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Add_BGSProcedureStayAway {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_DEFAULT = 0
    };

    NiPoint3 Point1;          // 00
    NiPoint3 Point2;          // 0C
    float fRadius;            // 18
    float fCost;              // 1C
    AVOID_NODE_TYPE eType;    // 20

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:

    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x140029720
template <>
unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add(const BSPathingAvoidNode& aValue)
{
    unsigned int currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(BSPathingAvoidNode));
    if (index != 0xFFFFFFFF)
        new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(aValue);
    return index;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Add_BGSProcedureStayAway

// @f4 0x1400297c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSProcedureStayAway {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSProcedureStayAway

// @f4 0x140029800  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_AddUninitialized {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingAvoidNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140029840  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSProcedureStayAway {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureStayAway

// @f4 0x140029870  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Clear {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPathingAvoidNodeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Clear

// @f4 0x140029970  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Destroy {
class BGSProcedureStayAway;

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureStayAway, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAway* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureStayAway, IProcedure>::Destroy(IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Destroy

// @f4 0x140029990  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSProcedureStayAway()
{
}

// @f4 0x1400299a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1400299b0  shared/ai/IPackageData.h:148
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_IAITarget {
// Static data object of the package data type check.
extern uint8_t kPackageDataObjectListTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget, BGSPackageDataObjectList>, virtual slot 2)
struct LocalBGSPackageDataTypeCheck {
    void* BGSPackageDataTypeCheck_GetDefaultTypeName_IAITarget();
};

// Returns the address of the static type data.
void* LocalBGSPackageDataTypeCheck::BGSPackageDataTypeCheck_GetDefaultTypeName_IAITarget()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_IAITarget

// @f4 0x1400299c0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureStayAwayParamTypes {

// kProcedureStayAwayParamTypes
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes_0_bRequired[];

// BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>.
class StayAwayProcedure
{
public:
    uint8_t BGSProcedureTyped_GetParamRequired_kProcedureStayAwayParamTypes(uint32_t index) const;
};

// Type of the given parameter of the stay-away procedure.
uint8_t StayAwayProcedure::BGSProcedureTyped_GetParamRequired_kProcedureStayAwayParamTypes(uint32_t iparamIndex) const
{
    return kProcedureStayAwayParamTypes_0_bRequired[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureStayAwayParamTypes

// @f4 0x1400299e0  shared/ai/Package.h:458
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned int unkc0;
};

unsigned int TESPackage_GetProcedureType(C* self)
{
    return self->unkc0;
}

// @f4 0x1400299f0  shared/ai/IPackageData.h:143
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_GetTypeName {
extern int IAITarget_QTypeS_local_static_guard;
extern unsigned char IAITarget_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAITarget_QTypeS_str();

void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_GetTypeName()
{
    if ((IAITarget_QTypeS_local_static_guard & 1) == 0)
    {
        IAITarget_QTypeS_local_static_guard = IAITarget_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAITarget_QTypeS_str, "Target");
        atexit_atonexit(atexit_IAITarget_QTypeS_str);
    }
    return IAITarget_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_GetTypeName

// @f4 0x140029a50  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSProcedureStayAway {
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_InitialReserve_BGSProcedureStayAway(char* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self + 0x10, &f, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_InitialReserve_BGSProcedureStayAway

// @f4 0x140029a90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSProcedureStayAway {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSProcedureStayAway

// @f4 0x140029ac0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureStayAwayParamTypes {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[0x10];
};

extern Entry kProcedureStayAwayParamTypes_2[];

void* BGSProcedureTyped_QExpectedParamName_kProcedureStayAwayParamTypes(void* object, uint32_t iparamIndex)
{
    return kProcedureStayAwayParamTypes_2[iparamIndex].unknown000;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureStayAwayParamTypes

// @f4 0x140029ae0  shared/ai/BGSProcedure.h:336
extern "C" char kProcedureStayAwayParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_kProcedureStayAwayParamTypes(void* self, unsigned i) { return *(void**)(kProcedureStayAwayParamTypes_0_pTypeCheck + (unsigned __int64)i * 24); }

// @f4 0x140029b00  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureStayAwayParamTypes {
struct IPackageDataTypeCheck
{
    virtual void unknown000();
    virtual void GetTypeName(uint32_t index);
};

struct Entry
{
    IPackageDataTypeCheck* object;
    uint8_t GetTypeName[0x10];
};

extern Entry kProcedureStayAwayParamTypes_0_pTypeCheck[];

void BGSProcedureTyped_QExpectedParamTypeName_kProcedureStayAwayParamTypes(void* context, uint32_t iparamIndex)
{
    IPackageDataTypeCheck* object = kProcedureStayAwayParamTypes_0_pTypeCheck[iparamIndex].object;
    object->GetTypeName(iparamIndex);
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureStayAwayParamTypes

// @f4 0x140029b20  shared/ai/IPackageData.h:153
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_QInstanceS {
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList;
extern void* BGSPackageDataTypeCheck_Instance_IAITarget;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable;
extern char atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList;
void atexit_atonexit(void*);

void** BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_QInstanceS()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList |= 1;
        BGSPackageDataTypeCheck_Instance_IAITarget = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList);
    }
    return &BGSPackageDataTypeCheck_Instance_IAITarget;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_QInstanceS

// @f4 0x140029b60  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_QType

// @f4 0x140029b70  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureStayAwayExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;

class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureStayAwayExecState_IProcedureTreeExecState_QType

// @f4 0x140029b80  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_QTypeS {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes[];

// Hands out the address of the shared scratch block.
void* BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureStayAwayParamTypes_QTypeS

// @f4 0x140029b90  shared/ai/BGSPackageDataObjectList.h:179
namespace ns_BGSPackageDataObjectList_QTypeS {
extern unsigned char kPackageDataObjectListTypeName[];

// Hands out the address of the registry block.
void* BGSPackageDataObjectList_QTypeS()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataObjectList_QTypeS

// @f4 0x140029ba0  bscore/BSTArray.inl:1040
void BSTArray_Remove_BGSProcedureStayAway(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}

// @f4 0x140029c00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x140029c60  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_SetAllocSize {
struct BSPathingAvoidNode;  // BSPathingAvoidNode
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathingAvoidNodeArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140029ca0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSProcedureStayAway {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        clear();
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        ConstructRange(reinterpret_cast<uint32_t*>(data) + size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BGSProcedureStayAway

// @f4 0x1429a1b10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway

// @f4 0x1429a1b40  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureStayAway(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a1b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway

// @f4 0x1429a1b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway

// @f4 0x1429a1b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway

// @f4 0x1429a1b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway

// @f4 0x1429a1b90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway

// @f4 0x1429a1ba0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway

// @f4 0x1429a1bb0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway

// @f4 0x1429a1bd0  shared/ai/BGSProcedure.h:361
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway);
}

// @f4 0x1429a1bf0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway

// @f4 0x1429a1c10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway

// @f4 0x1429a1c30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureStayAwayExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway

// @f4 0x1429a1c50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTravelExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway

// @f4 0x1429a1c70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway

// @f4 0x1429a1c90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway

// @f4 0x1429a1cb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway

// @f4 0x1429a1cd0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway);
}

// @f4 0x1429a1cf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway

// @f4 0x1429a1d10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway

// @f4 0x1429a1d30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway

// @f4 0x1429a1d50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway

// @f4 0x1429a1d70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway

// @f4 0x1429a1d90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureStayAway {
extern float DEG_1_BGSProcedureStayAway;
extern float DEG_15_BGSProcedureStayAway;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureStayAway()
{
    DEG_15_BGSProcedureStayAway = DEG_1_BGSProcedureStayAway * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureStayAway

// @f4 0x1429a1db0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureStayAway {
extern float DEG_TO_RAD_BGSProcedureStayAway;
extern float DEG_1_BGSProcedureStayAway;

void init_DEG_1_BGSProcedureStayAway()
{
    DEG_1_BGSProcedureStayAway = DEG_TO_RAD_BGSProcedureStayAway;
}
}   // namespace ns_init_DEG_1_BGSProcedureStayAway

// @f4 0x1429a1dd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureStayAway[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureStayAway()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureStayAway, 0);
}

// @f4 0x1429a1de0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureStayAway {
extern float fHk2BSScaleSC_BGSProcedureStayAway;
extern float fBS2HkScaleSC_BGSProcedureStayAway;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureStayAway()
{
    fBS2HkScaleSC_BGSProcedureStayAway = 1.0f / fHk2BSScaleSC_BGSProcedureStayAway;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureStayAway

// @f4 0x1429a1e00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureStayAway {
extern float DEG_15_BGSProcedureStayAway;
extern float fMaxAngleToConsiderForwardC_BGSProcedureStayAway;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureStayAway()
{
    fMaxAngleToConsiderForwardC_BGSProcedureStayAway = DEG_15_BGSProcedureStayAway;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureStayAway

// @f4 0x1429a1e20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureStayAway {
extern float DEG_15_BGSProcedureStayAway;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureStayAway;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureStayAway()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureStayAway = DEG_15_BGSProcedureStayAway;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureStayAway

// @f4 0x1429a1e40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureStayAway {
extern float DEG_1_BGSProcedureStayAway;
extern float fSmallAngleS_BGSProcedureStayAway;

void init_Movement_Constants_fSmallAngleS_BGSProcedureStayAway()
{
    fSmallAngleS_BGSProcedureStayAway = DEG_1_BGSProcedureStayAway;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureStayAway

// @f4 0x1429a1e60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureStayAway {
extern float DEG_1_BGSProcedureStayAway;
extern float fSmallAngleSpeedS_BGSProcedureStayAway;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureStayAway()
{
    fSmallAngleSpeedS_BGSProcedureStayAway = DEG_1_BGSProcedureStayAway;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureStayAway

// @f4 0x1429a1e80  shared/ai/BGSProcedureStayAway.cpp:82
namespace ns_init_kProcedureStayAwayParamTypes {
extern const char* kProcedureStayAwayParamTypes_1_pParamName;
extern const char* kProcedureStayAwayParamTypes_2_pParamName;
extern const char* kProcedureStayAwayParamTypes_3_pParamName;
extern const char* kProcedureStayAwayParamTypes_4_pParamName;
extern const char* kProcedureStayAwayParamTypes_5_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable[];
extern unsigned char kProcedureStayAwayParamTypes_0_bRequired;
extern unsigned char kProcedureStayAwayParamTypes_1_bRequired;
extern unsigned char kProcedureStayAwayParamTypes_2_bRequired;
extern unsigned char kProcedureStayAwayParamTypes_3_bRequired;
extern unsigned char kProcedureStayAwayParamTypes_4_bRequired;
extern unsigned char kProcedureStayAwayParamTypes_5_bRequired;
extern void* kProcedureStayAwayParamTypes_0_pTypeCheck;
extern void* kProcedureStayAwayParamTypes_1_pTypeCheck;
extern void* kProcedureStayAwayParamTypes_2_pTypeCheck;
extern void* kProcedureStayAwayParamTypes_3_pTypeCheck;
extern void* kProcedureStayAwayParamTypes_4_pTypeCheck;
extern void* kProcedureStayAwayParamTypes_5_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern void* BGSPackageDataTypeCheck_Instance_IAITarget;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList();

void init_kProcedureStayAwayParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList | 1;
        BGSPackageDataTypeCheck_Instance_IAITarget = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList);
    }
    kProcedureStayAwayParamTypes_0_bRequired = 0;
    kProcedureStayAwayParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_IAITarget;
    kProcedureStayAwayParamTypes_1_pParamName = "StayAwayDist";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureStayAwayParamTypes_1_bRequired = 1;
    kProcedureStayAwayParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureStayAwayParamTypes_2_pParamName = "PathGoalRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureStayAwayParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureStayAwayParamTypes_2_bRequired = 1;
    kProcedureStayAwayParamTypes_3_pParamName = "AvoidNodeRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureStayAwayParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureStayAwayParamTypes_3_bRequired = 1;
    kProcedureStayAwayParamTypes_4_pParamName = "Quiet";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureStayAwayParamTypes_4_bRequired = 0;
    kProcedureStayAwayParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureStayAwayParamTypes_5_pParamName = "FaceTarget";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureStayAwayParamTypes_5_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureStayAwayParamTypes_5_bRequired = 0;
}
}   // namespace ns_init_kProcedureStayAwayParamTypes

// @f4 0x1429a2040  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureStayAway {
extern "C" float fBS2HkScaleSC_BGSProcedureStayAway;
extern "C" float vBS2HkScaleSC_BGSProcedureStayAway;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProcedureStayAway;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProcedureStayAway;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureStayAway()
{
    float v = fBS2HkScaleSC_BGSProcedureStayAway;
    vBS2HkScaleSC_BGSProcedureStayAway = v;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureStayAway = v;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureStayAway = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureStayAway

// @f4 0x1429a2070  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_BGSProcedureStayAway;
extern "C" float vHk2BSScaleSC_BGSProcedureStayAway;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSProcedureStayAway;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSProcedureStayAway;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureStayAway()
{
    float v = fHk2BSScaleSC_BGSProcedureStayAway;
    vHk2BSScaleSC_BGSProcedureStayAway = v;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureStayAway = v;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureStayAway = v;
}

// @f4 0x142b52280
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway {
extern ResourceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureStayAway

// @f4 0x142b522e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureStayAway

// @f4 0x142b522f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureStayAway

// @f4 0x142b52300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureStayAway

// @f4 0x142b52310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureStayAway

// @f4 0x142b52320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureStayAway

// @f4 0x142b52330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureStayAway

// @f4 0x142b52340
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureStayAway() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }

// @f4 0x142b52350
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSProcedureStayAway

// @f4 0x142b52360
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureStayAway

// @f4 0x142b52370
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureStayAway

// @f4 0x142b52380
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureStayAwayExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSProcedureStayAway

// @f4 0x142b52390
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureStayAway

// @f4 0x142b523a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureStayAway

// @f4 0x142b523b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway

// @f4 0x142b523c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }

// @f4 0x142b523d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway

// @f4 0x142b523e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureStayAway

// @f4 0x142b523f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureStayAway

// @f4 0x142b52400
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureStayAway

// @f4 0x142b52410
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureStayAway

// @f4 0x142b52420
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureStayAway

// @f4 0x142b52430
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_IAITarget;

void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList()
{
    BGSPackageDataTypeCheck_Instance_IAITarget = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList

// @f4 0x142b52440
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureStayAway;

void atexit_BGSProcedureStayAway_InitSDM_autoRegBGSProcedureStayAway()
{
    autoRegBGSProcedureStayAway = &IBSTCreator_IProcedure_vftable;
}

// Functions of shared/ai/BGSProcedureWander in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "shared/BGSTypedItem.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/IAIWorldLocation.h"
#include "TESForm.h"
#include "shared/BSPathingRequest.h"
#include "shared/IBSTCreator.h"
#include "Actor.h"
#include "shared/Form.h"
#include "fields/PathingRequestClosePoint.h"
#include "types/CustomActorPackageData.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x140714c10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureWander_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140714c30  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureWander_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureWander_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140714c70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureWander_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140714c80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureWander_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWander_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureWander_lambda_3917b636_operator_call

// @f4 0x140714cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWander_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureWander_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureWander_lambda_4b841932_operator_call

// @f4 0x140714d20  shared/ai/BGSProcedureWander.cpp:75
namespace ns_BGSProcedureWander_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureWander@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWander {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedureWander::GetNumParamsExpected()
{
    return 4;
}
}   // namespace ns_BGSProcedureWander_GetNumParamsExpected

// @f4 0x140714d30  shared/ai/BGSProcedureWander.cpp:153
namespace ns_BGSProcedureWander_Process {
struct BGSProcessContext;

struct BGSProcedureWander
{
	virtual void unk00() = 0;
	virtual void Copy() = 0;
	virtual void Compare() = 0;
	virtual void Save() = 0;
	virtual void Load() = 0;
	virtual void InitItem() = 0;
	virtual void Validate() = 0;
	virtual void ValidateExecState() = 0;
	virtual void CreateExecState() = 0;
	virtual void InitExecState(BGSProcessContext* holder) = 0;
	void* Parameters_ParametersA_pBuffer;
};

struct IAIWorldLocation
{
	virtual void unk00() = 0;
	virtual void Clone() = 0;
	virtual void RecycleChildren() = 0;
	virtual void IsInSameSpaceAs() = 0;
	virtual void GetRefDistanceSqFrom() = 0;
	virtual void IsRefAt() = 0;
	virtual void GetOrientation() = 0;
	virtual void GetLocationCoord() = 0;
	virtual void GetParentCell() = 0;
	virtual void GetWorldSpace() = 0;
	virtual void GetOuterBoundRadius() = 0;
	virtual void GetRadius() = 0;
	virtual void IsMobile() = 0;
	virtual void GetPathingShouldOrientAtEnd() = 0;
	virtual void GetPreferSoftPathing() = 0;
	virtual void GetPathingOrientAtEndTolerance() = 0;
	virtual void GetWorldLocation() = 0;
	virtual void IsSpherical() = 0;
	virtual void GetAsRef() = 0;
	virtual bool IsValid() = 0;
};

struct Sub
{
	uint64_t unk00;
	IAIWorldLocation* checker;
};

struct BGSProcessParams
{
	uint64_t* rProcessingActor;
	uint64_t pQuest;
	void* PackageData;
	uint64_t rActorPackage;
	uint64_t rVisitor;
	uint32_t fSeconds;
	uint32_t eProcessLevel;
};

struct BGSProcessContext
{
	BGSProcessParams* rParams;
	Sub* rExecState;
};

struct Result
{
	uint64_t unk00;
	uint8_t flags;
};

Result* BGSProcedureBase_ParameterArray_GetParam_2(void* context, int mode, void* extra);
void BGSProcedureWanderExecState_ProcessLow(Sub* sub, BGSProcessContext* holder, uint8_t bit);
void BGSProcedureWanderExecState_ProcessHigh(Sub* sub, BGSProcessContext* holder, uint8_t bit);

void BGSProcedureWander_Process(BGSProcedureWander* source, BGSProcessContext* arContext)
{
	BGSProcessParams* inner = arContext->rParams;
	Sub* sub = arContext->rExecState;
	void* extra = inner->PackageData;

	Result* result = BGSProcedureBase_ParameterArray_GetParam_2(&source->Parameters_ParametersA_pBuffer, 2, extra);
	uint8_t bit;
	if (result != 0)
		bit = (uint8_t)(result->flags >> 1) & 1;
	else
		bit = 0;

	IAIWorldLocation* checker = sub->checker;
	if (checker == 0 || !checker->IsValid())
	{
		source->InitExecState(arContext);
		checker = sub->checker;
		if (checker == 0 || !checker->IsValid())
			return;
	}

	BGSProcessParams* current = arContext->rParams;
	if (current->rProcessingActor[96] == 0)
		return;

	uint32_t state = current->eProcessLevel;
	if (state != 0)
	{
		--state;
		if (state <= 2)
			BGSProcedureWanderExecState_ProcessLow(sub, arContext, bit);
	}
	else
	{
		BGSProcedureWanderExecState_ProcessHigh(sub, arContext, bit);
	}
}
}   // namespace ns_BGSProcedureWander_Process

// @f4 0x140714e10  shared/ai/BGSProcedureWander.cpp:124
struct Node {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual bool IsValid();
};

struct Link {
    uint64_t unk00;
    Node* node;
};

struct Request {
    uint64_t unk00;
    Link* link;
};

struct Handler {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Reject(Request* request);
};

void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* target, Node* node);

void BGSProcedureWander_InitActorLocation(Handler* self, Request* request, void* target)
{
    Link* link = request->link;
    if (!(link->node && link->node->IsValid()))
        self->Reject(request);
    if (link->node && link->node->IsValid())
        BGSVisitProceduresInitActorLocation_SetInitialLocation(target, link->node);
}

// @f4 0x140714e90  shared/ai/BGSProcedureWander.cpp:96
namespace ns_BGSProcedureWander_InitExecState {
// addr: 0x140714e90
// src: public symbol name, PC_PDB_2019 0x140714e90
// BGSProcedureWander::InitExecState(arContext)

struct IAIWorldLocation
{
    virtual void v00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual bool IsValid();
};

struct ExecState
{
    void* m_00;
    IAIWorldLocation* m_location;
    char m_gap10[4];
    float m_wanderDistance;
    char m_gap18[0x10];
    unsigned char m_flag;
};

class TESQuest;
struct BGSProcessParams
{
    void* rProcessingActor;
    TESQuest* pQuest;
    void* PackageData;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
    ExecState* rExecState;
};

extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* array, unsigned int index, void* data);
extern "C" float fAIWanderDefaultMinDist_uValue_str;

struct DataBool
{
    void* m_vtbl;
    unsigned char m_flags;
};

struct DataFloat
{
    char m_gap00[0x10];
    float m_value;
};

inline unsigned char GetBoolData(DataBool* data)
{
    if (!data)
        return 0;
    unsigned char bits = data->m_flags;
    bits = (unsigned char)(bits >> 1);
    return (unsigned char)(bits & 1);
}

inline void* GetPackageData(void* array, unsigned int index, void* package)
{
    return BGSProcedureBase_ParameterArray_GetParam_2(array, index, package);
}

struct Procedure
{
    void* m_vtbl;
    char m_data[0x30];

    void BGSProcedureWander_InitExecState(BGSProcessContext& arContext);
};

extern "C" void* BGSProcedureBase_AllocateLocation(Procedure* self, BGSProcessContext* context, unsigned int index, IAIWorldLocation** location);

void Procedure::BGSProcedureWander_InitExecState(BGSProcessContext& arContext)
{
    ExecState* state = arContext.rExecState;
    if (!state->m_location || !state->m_location->IsValid())
    {
        BGSProcedureBase_AllocateLocation(this, &arContext, 0, &state->m_location);
        state->m_flag = GetBoolData((DataBool*)GetPackageData(m_data, 1, arContext.rParams->PackageData));
    }
    float fallback = fAIWanderDefaultMinDist_uValue_str;
    DataFloat* dist = (DataFloat*)GetPackageData(m_data, 3, arContext.rParams->PackageData);
    state->m_wanderDistance = dist ? dist->m_value : fallback;
}
}   // namespace ns_BGSProcedureWander_InitExecState

// @f4 0x140714f60  shared/ai/BGSProcedureWander.cpp:82
namespace ns_BGSProcedureWander_InitSDM {
class BGSProcedureWander; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureWander, IProcedure>       ProcedureWanderCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
extern "C" uint64_t      autoRegBGSProcedureWander;
extern "C" uint32_t      S14_BGSProcedureWander;
extern "C" void          atexit_BGSProcedureWander_InitSDM_autoRegBGSProcedureWander();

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

void RegisterProcedureWanderFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes.Assign( "Wander" );

    if ( ( S14_BGSProcedureWander & 1 ) == 0 )
    {
        S14_BGSProcedureWander |= 1;
        void* self = new ( &autoRegBGSProcedureWander )
            AutoRegisterFactory<ProcedureWanderCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureWander ) AutoRegisterCreator<BGSProcedureWander, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureWander_InitSDM_autoRegBGSProcedureWander );
    }
}
}   // namespace ns_BGSProcedureWander_InitSDM

// @f4 0x140715090  shared/ai/BGSProcedureWander.cpp:510
namespace ns_BGSProcedureWanderExecState_ctor {
// src: PC_PDB_2019 0x140715090 (class layouts from the same build)
class PathingRequest;
struct BSTSmartPointerIntrusiveRefCount {};

struct AITimeStamp
{
    float fTime;
    AITimeStamp() : fTime(-3.402823466e+38f) {}
};

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
};

class BGSProcedureWanderExecState : public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>
{
public:
    BGSProcedureWanderExecState();

    const IAIWorldLocation* pLocation;   // 08
    AITimeStamp fDelayTimer;             // 10
    float fMinDist;                      // 14
    int FramesWaitedForSuccess;          // 18
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;   // 20
    bool bPreferredOnly;                 // 28
};

BGSProcedureWanderExecState::BGSProcedureWanderExecState()
    : pLocation(0), fMinDist(0.0f), FramesWaitedForSuccess(0), bPreferredOnly(false)
{
}
}   // namespace ns_BGSProcedureWanderExecState_ctor

// @f4 0x1407150c0  shared/ai/BGSProcedureWander.cpp:540
namespace ns_BGSProcedureWanderExecState_SetTimeRemaining {
extern float AITimer_fTimer;

struct BGSProcedureWanderExecState {
    uint8_t pad0[0x10];
    float fDelayTimer;

    void BGSProcedureWanderExecState_SetTimeRemaining(float delta);
};

void BGSProcedureWanderExecState::BGSProcedureWanderExecState_SetTimeRemaining(float afTime)
{
    if (fDelayTimer - AITimer_fTimer > 0.0f) {
        fDelayTimer = AITimer_fTimer + afTime;
    }
}
}   // namespace ns_BGSProcedureWanderExecState_SetTimeRemaining

// @f4 0x1407150f0  shared/ai/BGSProcedureWander.cpp:185
namespace ns_BGSProcedureWanderExecState_Process {
uint64_t BGSProcedureWanderExecState_ProcessHigh(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BGSProcedureWanderExecState_ProcessLow(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BGSProcedureWanderExecState_Process(uint64_t self, uint64_t arContext, uint64_t abRideHorse)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arContext);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x300);
    if (!(value3 == 0)) {
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x2c);
        if (!(value4 == 0)) {
            if (!((value4 - 1) > 2)) {
                return BGSProcedureWanderExecState_ProcessLow(self, arContext, abRideHorse, value1);
            }
            return static_cast<uint64_t>((value4 - 1));
        }
        return BGSProcedureWanderExecState_ProcessHigh(self, arContext, abRideHorse, value1);
    }
    return value2;
}
}   // namespace ns_BGSProcedureWanderExecState_Process

// @f4 0x140715130  shared/ai/BGSProcedureWander.cpp:515
namespace ns_BGSProcedureWanderExecState_dtor {
struct PathingRequest {
    virtual void* Destroy(uint32_t flags) throw();
    volatile long refCount;
    int pad;
};

struct IProcedureTreeExecState {
    virtual ~IProcedureTreeExecState() throw() {}
};

struct BGSProcedureWanderExecState : IProcedureTreeExecState {
    char pad[0x18];
    PathingRequest* ref;

    void RecycleChildren() throw();
    virtual ~BGSProcedureWanderExecState() throw();
};

BGSProcedureWanderExecState::~BGSProcedureWanderExecState() throw() {
    RecycleChildren();
    PathingRequest* r = ref;
    if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
        r->Destroy(1);
}
}   // namespace ns_BGSProcedureWanderExecState_dtor

// @f4 0x140715180  shared/ai/BGSProcedureWander.cpp:550
namespace ns_BGSProcedureWanderExecState_RecycleChildren {
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);
extern "C" long _InterlockedDecrement(volatile long* p);

// A reference-counted engine object: vtable at +0, ref count at +8.  src: RTTI
struct BSIntrusiveRefCounted {
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

// The wander procedure held by the exec state.  src: RTTI
struct IAIWorldLocation {
    virtual void unk00() = 0;
    virtual void Clone() = 0;
    virtual void RecycleChildren() = 0;
    virtual void IsInSameSpaceAs() = 0;
    virtual void GetRefDistanceSqFrom() = 0;
    virtual void IsRefAt() = 0;
    virtual void GetOrientation() = 0;
    virtual void GetLocationCoord() = 0;
    virtual void GetParentCell() = 0;
    virtual void GetWorldSpace() = 0;
    virtual void GetOuterBoundRadius() = 0;
    virtual void GetRadius() = 0;
    virtual void IsMobile() = 0;
    virtual void GetPathingShouldOrientAtEnd() = 0;
    virtual void GetPreferSoftPathing() = 0;
    virtual void GetPathingOrientAtEndTolerance() = 0;
    virtual void GetWorldLocation() = 0;
    virtual void IsSpherical() = 0;
    virtual void GetAsRef() = 0;
    virtual void IsValid() = 0;
    virtual void IsAirborne() = 0;
    virtual void GetHeight() = 0;
    virtual void SetRadius() = 0;
    virtual void* getTarget() = 0;   // +0xb8
};

// The target resolved for the procedure.  src: RTTI
struct BGSTargetHandle {
    virtual void unk00() = 0;
    virtual void Create() = 0;
    virtual void setTarget(void* p) = 0;   // +0x10
};

// BGSProcedureWanderExecState, virtual function slot 2.  src: RTTI
struct BGSProcedureWanderExecState {
    virtual void unkSlot0() = 0;
    virtual void unkSlot1() = 0;
    void clear();

    IAIWorldLocation* volatile m_pProcedure;   // +0x08
    uint64_t m_unk10;              // +0x10
    uint64_t m_unk18;              // +0x18
    BSIntrusiveRefCounted* volatile m_pRef; // +0x20
};

// clear: reasoned name from the body (drops the procedure and releases the held reference).  src: RTTI
void BGSProcedureWanderExecState::clear() {
    IAIWorldLocation* p = m_pProcedure;
    if (p) {
        void* a = p->getTarget();
        void* b = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        void* c = BSTFactoryManager_GetFactory_IAIWorldLocation(b, a);
        if (c) {
            ((BGSTargetHandle*)c)->setTarget(p);
        }
    }
    m_pProcedure = 0;
    BSIntrusiveRefCounted* r = m_pRef;
    if (r) {
        m_pRef = 0;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            delete r;
        }
    }
}
}   // namespace ns_BGSProcedureWanderExecState_RecycleChildren

// @f4 0x140715210  shared/ai/BGSProcedureWander.cpp:522
namespace ns_BGSProcedureWanderExecState_Init_IAIWorldLocation {
struct IAIWorldLocation
{
    virtual ~IAIWorldLocation();
    virtual void* GetTarget();
};

extern float AITimer_fTimer;

struct BGSProcedureWanderExecState
{
    void* unk00;
    void* pLocation;
    float fDelayTimer;
    float fMinDist;
    uint32_t FramesWaitedForSuccess;
    uint32_t unk1C;
    uint64_t spPathRequest;
    bool bPreferredOnly;

    void BGSProcedureWanderExecState_Init(IAIWorldLocation* source, bool flag, float value);
};

void BGSProcedureWanderExecState::BGSProcedureWanderExecState_Init(IAIWorldLocation* apLocation, bool abPreferredOnly, float afMinDist)
{
    pLocation = apLocation->GetTarget();
    fDelayTimer = AITimer_fTimer;
    fMinDist = afMinDist;
    bPreferredOnly = abPreferredOnly;
    FramesWaitedForSuccess = 0;
}
}   // namespace ns_BGSProcedureWanderExecState_Init_IAIWorldLocation

// @f4 0x140715310  shared/ai/BGSProcedureWander.cpp:450
namespace ns_BGSProcedureWanderExecState_SaveGame {

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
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



// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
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

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};


// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715310
void BGSProcedureWanderExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    fDelayTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferredOnly);
    apSaveGameBuffer->Write(fMinDist);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureWanderExecState_SaveGame

// @f4 0x140715460  shared/ai/BGSProcedureWander.cpp:470
namespace ns_BGSProcedureWanderExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};


// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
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
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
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

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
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

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};


// src: PC_PDB_2019 (BGSProcedureWanderExecState)
class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                          // 08
    AITimeStamp fDelayTimer;                                    // 10
    float fMinDist;                                             // 14
    int32_t FramesWaitedForSuccess;                             // 18
    BSTSmartPointer<BSPathingRequest> spPathRequest;            // 20
    bool bPreferredOnly;                                        // 28
};

// src: PC_PDB_2019 0x140715460
void BGSProcedureWanderExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    fDelayTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bPreferredOnly, sizeof(bPreferredOnly), sizeof(bPreferredOnly));
    apLoadGameBuffer->LoadDataEndian(&fMinDist, sizeof(fMinDist), sizeof(fMinDist));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spPathRequest = sprequest;
    FramesWaitedForSuccess = 0;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureWanderExecState_LoadGame

// @f4 0x140715630  shared/ai/BGSProcedureWander.cpp:497
class DispatchInterface_c {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

void BGSProcedureWanderExecState_InitLoadGame(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface_c*>(value1)->Invoke();
    }
}

// @f4 0x140715f20  shared/ai/BGSProcedureWander.cpp:407
namespace ns_BGSProcedureWanderExecState_ProcessLow {
class TESWorldSpace;

class BGSProcessContext
{
public:
    struct Data { Actor* pActor; } *pData;
};

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext
{
    unsigned previous;
    __forceinline ScopedMemoryContext() throw() : previous(etMemContextS) { etMemContextS = 0x4a; }
    __forceinline ~ScopedMemoryContext() throw() { etMemContextS = previous; }
};

struct BSPathingGoal
{
    float fTargetAngle;
    char facingPoint[8];
    float fTargetAngleTolerance;
    char goalData[0x3b - 0x10];
    unsigned char flags;
};

struct BSIntrusiveRefCounted { long refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned flags) throw();
    char startLocation[0x48 - 0xc];
    BSPathingGoal Goal;
    char requestData[0x140 - 0x84];
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest* PathingRequest_ctor() throw();
};

void* operator_new(unsigned __int64 n) throw();

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
    __forceinline BSTSmartPointer(T* p = 0) throw() : pPtr(p) { if (p) _InterlockedIncrement(&p->refCount); }
    template <class U>
    __forceinline BSTSmartPointer(const BSTSmartPointer<U>& p) throw() : pPtr(p.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    __forceinline ~BSTSmartPointer() throw() { T* old = pPtr; if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis(1); }
    __forceinline T* operator->() const throw() { return pPtr; }
    void BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(T* p) throw();
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() throw();
    virtual void Clone() throw();
    virtual void RecycleChildren() throw();
    virtual bool IsInLocation(const Actor* apActor) const throw();
    virtual void GetRefDistanceSqFrom() throw();
    virtual void IsRefAt() throw();
    virtual void GetOrientation() throw();
    virtual const NiPoint3& GetCenter() const throw();
    virtual TESObjectCELL* GetCell() const throw();
    virtual TESWorldSpace* GetWorldSpace() const throw();
    virtual void GetOuterBoundRadius() throw();
    virtual float GetRadius() const throw();
};

bool Actor_IsPathing(const Actor*) throw();
bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext&, bool) throw();
void Actor_BuildRequest_TESObjectCELL(Actor*, const BSTSmartPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*, bool) throw();
bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor*, const BSTSmartPointer<BSPathingRequest>&) throw();
int Actor_GetActorBaseEnergyLevel(const Actor*) throw();
float AiFormulas_ComputeTimeTillNextWander(int) throw();
extern float AITimer_fTimer;
struct AITimeStamp
{
    float fTime;
    __forceinline void SetFromNow(float afSeconds) throw() { fTime = AITimer_fTimer + afSeconds; }
};

class BGSProcedureWanderExecState
{
public:
    void* vtbl;
    const IAIWorldLocation* pWanderLocation;
    AITimeStamp RepathTimer;
    char pad14[0xc];
    BSTSmartPointer<PathingRequest> spRequest;

    void BGSProcedureWanderExecState_ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw();
};

void BGSProcedureWanderExecState::BGSProcedureWanderExecState_ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw()
{
    Actor* pActor = arContext.pData->pActor;
    if (pWanderLocation)
    {
        if (!Actor_IsPathing(pActor) && !pWanderLocation->IsInLocation(pActor))
        {
            if (!BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse))
            {
                ScopedMemoryContext memoryContext;
                PathingRequest* pNew = (PathingRequest*)operator_new(0x140);
                pNew = pNew ? pNew->PathingRequest_ctor() : 0;
                spRequest.BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(pNew);
                Actor_BuildRequest_TESObjectCELL(pActor, spRequest, pWanderLocation->GetCenter(), pWanderLocation->GetCell(),
                              pWanderLocation->GetWorldSpace(), pWanderLocation->GetRadius(), 0, false);
                BSPathingGoal& goal = spRequest->Goal;
                goal.flags &= ~1;
                goal.flags |= 2;
                if (Actor_SetPathfindingGoal_BSTSmartPointer(pActor, spRequest))
                    RepathTimer.SetFromNow(AiFormulas_ComputeTimeTillNextWander(Actor_GetActorBaseEnergyLevel(pActor)));
            }
        }
    }
}
}   // namespace ns_BGSProcedureWanderExecState_ProcessLow

// @f4 0x140716140  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureWander_lambda_5f3f689f_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureWander_lambda_5f3f689f_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureWander_lambda_5f3f689f_operator_call

// @f4 0x140716170  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureWander_lambda_96be119a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureWander_lambda_96be119a_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureWander_lambda_96be119a_operator_call

// @f4 0x140716190  shared/ai/BGSProcedureWander.cpp:560
namespace ns_UnitTestBGSProcedureWander {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureWander

// @f4 0x140716250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureWander_lambda_b374c971_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWander_lambda_b374c971_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureWander_lambda_b374c971_operator_call

// @f4 0x1407162d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureWander_lambda_661e83b7_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWander_lambda_661e83b7_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureWander_lambda_661e83b7_operator_call

// @f4 0x140716380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWander_lambda_22ff365c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureWander_lambda_22ff365c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureWander_lambda_22ff365c_operator_call

// @f4 0x1407163d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWander_lambda_22ff365c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureWander_lambda_22ff365c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureWander_lambda_22ff365c_helper_func_cdecl

// @f4 0x140716450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWander_lambda_c13a2231_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureWander_lambda_c13a2231_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureWander_lambda_c13a2231_operator_call

// @f4 0x140716470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWander_lambda_c13a2231_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureWander_lambda_c13a2231_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureWander_lambda_c13a2231_helper_func_cdecl

// @f4 0x1407164c0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureWander_lambda_a5373626_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSProcedureWander_lambda_a5373626_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureWander_lambda_a5373626_operator_call

// @f4 0x140716500  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureWander_lambda_0e936e3b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureWander_lambda_0e936e3b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureWander_lambda_0e936e3b_operator_call

// @f4 0x140716540  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureWander_lambda_55b30771_operator_call {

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

uint32_t BGSProcedureWander_lambda_55b30771_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSProcedureWander_lambda_55b30771_operator_call

// @f4 0x140716590  bssystem/BSTSmartPointer.h:224
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_PathingRequest_PathingRequestClosePoint(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}

// @f4 0x1407165d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureWander {
class BGSProcedureWander;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureWander, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureWander

// @f4 0x140716620  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureWander {
class BGSProcedureWander;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureWander

// @f4 0x140716670
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_ctor {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage) throw();
void BSTArrayBase_ctor(uint32_t* count) throw();

struct ParameterArray
{
    HeapArrayStorage ParametersA;
    uint32_t ParametersA_iSize;
    uint32_t flags;
    bool bPointerMode;

    __forceinline ParameterArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&ParametersA);
        BSTArrayBase_ctor(&ParametersA_iSize);
        bPointerMode = false;
    }
};

class BGSProcedureBase
{
public:
    virtual void Evaluate();
    ParameterArray conditions;

    struct Target
    {
        uint32_t id;
        void* object;

        Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureBase() throw() {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template<class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base
{
public:
    virtual void Evaluate();

    __forceinline BGSProcedureTyped() throw() {}
};

typedef BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> WanderProcedure;

WanderProcedure* BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_ctor(WanderProcedure* procedure)
{
    procedure->WanderProcedure::BGSProcedureTyped();
    return procedure;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_ctor

// @f4 0x140716700  shared/ai/BGSProcedureWander.h:56
namespace ns_BGSProcedureWander_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureWander)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureWander : public BGSProcedureBase
{
public:
    BGSProcedureWander();
};

BGSProcedureWander::BGSProcedureWander()
{
}
}   // namespace ns_BGSProcedureWander_ctor

// @f4 0x1407167e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWander {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWander(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWander

// @f4 0x140716830
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWander {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWander(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWander

// @f4 0x140716880
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureWanderParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureWanderParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureWanderParamTypes

// @f4 0x1407168e0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureWanderExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureWanderExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureWanderExecState

// @f4 0x140716930
namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureWander, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureWander_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureWander_IProcedure_scalar_deleting_dtor

// @f4 0x140716980
namespace ns_BGSProcedureWander_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureWander, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureWander
{
public:
	virtual ~BGSProcedureWander() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureWander_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureWander::BGSProcedureWander_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureWander::~BGSProcedureWander();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureWander_scalar_deleting_dtor

// @f4 0x1407169e0
namespace ns_BGSProcedureWanderExecState_scalar_deleting_dtor {
struct BGSProcedureWanderExecState;
struct PathingRequest;

struct BGSProcedureWanderExecState
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    PathingRequest* spPathRequest; // +0x20
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureWanderExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSProcedureWanderExecState_RecycleChildren(BGSProcedureWanderExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureWanderExecState_scalar_deleting_dtor(BGSProcedureWanderExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureWanderExecState_vftable;
    BGSProcedureWanderExecState_RecycleChildren(apArg1, apArg2);
    if (apArg1->spPathRequest != 0)
    {
        PathingRequest* value2 = apArg1->spPathRequest;
        if (_InterlockedDecrement((long*)&apArg1->spPathRequest->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = IProcedureTreeExecState_vftable;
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
}   // namespace ns_BGSProcedureWanderExecState_scalar_deleting_dtor

// @f4 0x140716b20  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureWander_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140716b40  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureWanderParamTypes {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureWanderParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureWanderParamTypes(void* apThis, unsigned int iparamIndex)
{
	return kProcedureWanderParamTypes_0_bRequired[iparamIndex].ucValue;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureWanderParamTypes

// @f4 0x140716b60  shared/ai/BGSProcedure.h:342
extern "C" char kProcedureWanderParamTypes_2[];

void* BGSProcedureTyped_QExpectedParamName_kProcedureWanderParamTypes(void* self, unsigned i) { return *(void**)(kProcedureWanderParamTypes_2 + (unsigned __int64)i * 24); }

// @f4 0x140716b80  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureWanderParamTypes {
extern "C" char kProcedureWanderParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_kProcedureWanderParamTypes(void* self, unsigned iparamIndex) { return *(void**)(kProcedureWanderParamTypes_0_pTypeCheck + (unsigned __int64)iparamIndex * 24); }
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureWanderParamTypes

// @f4 0x140716ba0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureWanderParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureWanderParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureWanderParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureWanderParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureWanderParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureWanderParamTypes(uint32_t iparamIndex)
{
    kProcedureWanderParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureWanderParamTypes

// @f4 0x140716bc0  shared/pathfinding/searches/PathingRequestClosePoint.h:76
// PathingRequestClosePoint_QSucceeded: 8 bytes.
// Returns the byte stored at offset 0x183 in the object pointed to by its argument.
uint8_t PathingRequestClosePoint_QSucceeded(void* a)
{
    return *(uint8_t *)&((fields::PathingRequestClosePoint *)a)->bSucceeded;
}

// @f4 0x140716bd0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_QType

// @f4 0x140716be0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QType {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureWanderExecState[];

void* BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QType()
{
    return BGSTypedItem_TypeName_BGSProcedureWanderExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QType

// @f4 0x140716bf0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWanderParamTypes_QTypeS

// @f4 0x140716c00  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestClosePoint_Release {
struct PathingRequestClosePoint
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestClosePoint_Release(PathingRequestClosePoint* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestClosePoint_Release

// @f4 0x140716c20  shared/pathfinding/searches/PathingRequestClosePoint.h:125
namespace ns_PathingRequestClosePoint_SetMaxDistance {
// PathingRequestClosePoint_SetMaxDistance: sets the float at +0x17C.
// src: reasoned (name unknown)
struct PathingRequestClosePoint {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spValidGoalFunc;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t MinDistLoc_pNavMesh;  // 158
    uint64_t MinDistLoc_pNavMeshes;  // 160
    uint64_t MinDistLoc_spCell;  // 168
    uint64_t unk170;  // 170
    uint32_t fMinDistance;  // 178
    float    fMaxDistance;  // 17C

    void PathingRequestClosePoint_SetMaxDistance(float a_value);
};

void PathingRequestClosePoint::PathingRequestClosePoint_SetMaxDistance(float afDistance)
{
    fMaxDistance = afDistance;
}
}   // namespace ns_PathingRequestClosePoint_SetMaxDistance

// @f4 0x140716c30  shared/pathfinding/searches/PathingRequestClosePoint.h:117
namespace ns_PathingRequestClosePoint_SetMinDistance {
// PathingRequestClosePoint_SetMinDistance: sets the float at +0x178.
// src: reasoned (name unknown)
struct PathingRequestClosePoint {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spValidGoalFunc;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t MinDistLoc_pNavMesh;  // 158
    uint64_t MinDistLoc_pNavMeshes;  // 160
    uint64_t MinDistLoc_spCell;  // 168
    uint64_t unk170;  // 170
    float    fMinDistance;  // 178

    void PathingRequestClosePoint_SetMinDistance(float a_value);
};

void PathingRequestClosePoint::PathingRequestClosePoint_SetMinDistance(float afDistance)
{
    fMinDistance = afDistance;
}
}   // namespace ns_PathingRequestClosePoint_SetMinDistance

// @f4 0x140716c40  shared/pathfinding/searches/PathingRequestClosePoint.h:121
struct PathingRequestClosePoint;

struct PathingRequestClosePoint
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
    void SetMinDistanceLocation();
};

void BSPathingLocation_operator_assign(void*);

void PathingRequestClosePoint::SetMinDistanceLocation()
{
    BSPathingLocation_operator_assign(&m8);
}

// @f4 0x140716c50  shared/pathfinding/searches/PathingRequestClosePoint.h:135
namespace ns_PathingRequestClosePoint_SetNonPreferredTrisOnly {
struct PathingRequestClosePoint
{
    uint8_t unknown000[0x180];
    uint8_t bPreferredTrisOnly;
    uint8_t NonPreferredTrisOnly;
    void SetNonPreferredTrisOnly(bool value);
};

void PathingRequestClosePoint::SetNonPreferredTrisOnly(bool aNonPreferredTrisOnly)
{
    NonPreferredTrisOnly = aNonPreferredTrisOnly;
    if (aNonPreferredTrisOnly != 0)
    {
        bPreferredTrisOnly = 0;
    }
}
}   // namespace ns_PathingRequestClosePoint_SetNonPreferredTrisOnly

// @f4 0x140716c70  shared/pathfinding/searches/PathingRequestClosePoint.h:129
namespace ns_PathingRequestClosePoint_SetPreferredTrisOnly {
struct PathingRequestClosePoint
{
    uint8_t unknown000[0x180];
    uint8_t bPreferredTrisOnly;
    uint8_t NonPreferredTrisOnly;
    void SetPreferredTrisOnly(bool value);
};

void PathingRequestClosePoint::SetPreferredTrisOnly(bool abPreferredTrisOnly)
{
    bPreferredTrisOnly = abPreferredTrisOnly;
    if (abPreferredTrisOnly != 0)
        NonPreferredTrisOnly = 0;
}
}   // namespace ns_PathingRequestClosePoint_SetPreferredTrisOnly

// @f4 0x140716c90  shared/pathfinding/searches/PathingRequestClosePoint.h:65
namespace ns_PathingRequestClosePoint_SetStochasticGoalSearch {
struct PathingRequestClosePoint {
    char m_pad[0x182];
    unsigned char bStochastic;
    void SetStochasticGoalSearch(bool v);
};

void PathingRequestClosePoint::SetStochasticGoalSearch(bool abStochastic) { bStochastic = abStochastic; }
}   // namespace ns_PathingRequestClosePoint_SetStochasticGoalSearch

// @f4 0x142a61fc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander

// @f4 0x142a61ff0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureWander()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a62000  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander

// @f4 0x142a62010  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander

// @f4 0x142a62020  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander {
// Data object whose address is passed to the callee.
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander;

// Callee taking the object address.
void atexit_atonexit(void* object);

// Forwards the address of the data object to the callee in tail position.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander

// @f4 0x142a62030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander

// @f4 0x142a62040  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander

// @f4 0x142a62060  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander

// @f4 0x142a62080  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander

// @f4 0x142a620a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander

// @f4 0x142a620c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander

// @f4 0x142a620e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander

// @f4 0x142a62100  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander

// @f4 0x142a62120  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142a62140  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander

// @f4 0x142a62160  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142a62180  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander

// @f4 0x142a621a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander

// @f4 0x142a621c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander

// @f4 0x142a621e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142a62200  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander

// @f4 0x142a62220  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureWanderExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureWanderExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander

// @f4 0x142a62240  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureWander {
extern float DEG_1_BGSProcedureWander;
extern float DEG_15_BGSProcedureWander;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureWander()
{
    DEG_15_BGSProcedureWander = DEG_1_BGSProcedureWander * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureWander

// @f4 0x142a62260  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureWander {
extern float DEG_TO_RAD_BGSProcedureWander;
extern float DEG_1_BGSProcedureWander;

void init_DEG_1_BGSProcedureWander()
{
    DEG_1_BGSProcedureWander = DEG_TO_RAD_BGSProcedureWander;
}
}   // namespace ns_init_DEG_1_BGSProcedureWander

// @f4 0x142a62280  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureWander[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureWander()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureWander, 0);
}

// @f4 0x142a62290  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureWander {
extern float fHk2BSScaleSC_BGSProcedureWander;
extern float fBS2HkScaleSC_BGSProcedureWander;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureWander()
{
    fBS2HkScaleSC_BGSProcedureWander = 1.0f / fHk2BSScaleSC_BGSProcedureWander;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureWander

// @f4 0x142a622b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWander {
extern float DEG_15_BGSProcedureWander;
extern float fMaxAngleToConsiderForwardC_BGSProcedureWander;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWander()
{
    fMaxAngleToConsiderForwardC_BGSProcedureWander = DEG_15_BGSProcedureWander;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWander

// @f4 0x142a622d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWander {
extern float DEG_15_BGSProcedureWander;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWander;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWander()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWander = DEG_15_BGSProcedureWander;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWander

// @f4 0x142a622f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureWander {
extern float DEG_1_BGSProcedureWander;
extern float fSmallAngleS_BGSProcedureWander;

void init_Movement_Constants_fSmallAngleS_BGSProcedureWander()
{
    fSmallAngleS_BGSProcedureWander = DEG_1_BGSProcedureWander;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureWander

// @f4 0x142a62310  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWander {
extern float DEG_1_BGSProcedureWander;
extern float fSmallAngleSpeedS_BGSProcedureWander;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWander()
{
    fSmallAngleSpeedS_BGSProcedureWander = DEG_1_BGSProcedureWander;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWander

// @f4 0x142a62390  shared/ai/BGSProcedureWander.cpp:66
namespace ns_init_kProcedureWanderParamTypes {
extern const char* kProcedureWanderParamTypes_1_pParamName;
extern const char* kProcedureWanderParamTypes_2_pParamName;
extern const char* kProcedureWanderParamTypes_3_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureWanderParamTypes_0_bRequired;
extern unsigned char kProcedureWanderParamTypes_1_bRequired;
extern unsigned char kProcedureWanderParamTypes_2_bRequired;
extern unsigned char kProcedureWanderParamTypes_3_bRequired;
extern void* kProcedureWanderParamTypes_0_pTypeCheck;
extern void* kProcedureWanderParamTypes_1_pTypeCheck;
extern void* kProcedureWanderParamTypes_2_pTypeCheck;
extern void* kProcedureWanderParamTypes_3_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void* init_kProcedureWanderParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureWanderParamTypes_0_bRequired = 1;
    kProcedureWanderParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureWanderParamTypes_1_pParamName = "Preferred Path Only";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureWanderParamTypes_1_bRequired = 1;
    kProcedureWanderParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureWanderParamTypes_2_pParamName = "RideHorseIfPossible";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureWanderParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureWanderParamTypes_2_bRequired = 0;
    kProcedureWanderParamTypes_3_pParamName = "MinimumDistance";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureWanderParamTypes_3_bRequired = 0;
    kProcedureWanderParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
}
}   // namespace ns_init_kProcedureWanderParamTypes

// @f4 0x142a624d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureWander {
extern float fBS2HkScaleSC_BGSProcedureWander;
extern float vBS2HkScaleSC_BGSProcedureWander;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureWander;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureWander;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureWander()
{
    vBS2HkScaleSC_BGSProcedureWander = fBS2HkScaleSC_BGSProcedureWander;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureWander = fBS2HkScaleSC_BGSProcedureWander;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureWander = fBS2HkScaleSC_BGSProcedureWander;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureWander

// @f4 0x142a62500  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureWander {
extern float fHk2BSScaleSC_BGSProcedureWander;
extern float vHk2BSScaleSC_BGSProcedureWander;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureWander;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureWander;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureWander()
{
    vHk2BSScaleSC_BGSProcedureWander = fHk2BSScaleSC_BGSProcedureWander;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureWander = fHk2BSScaleSC_BGSProcedureWander;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureWander = fHk2BSScaleSC_BGSProcedureWander;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureWander

// @f4 0x142bbc530
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWander

// @f4 0x142bbc590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWander

// @f4 0x142bbc5a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWander

// @f4 0x142bbc5b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWander

// @f4 0x142bbc5c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWander

// @f4 0x142bbc5d0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWander

// @f4 0x142bbc5e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureWander

// @f4 0x142bbc5f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureWander

// @f4 0x142bbc600
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureWander

// @f4 0x142bbc610
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWander

// @f4 0x142bbc620
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureWander

// @f4 0x142bbc630
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bbc640
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142bbc650
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWander

// @f4 0x142bbc660
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142bbc670
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWander

// @f4 0x142bbc680
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWander

// @f4 0x142bbc690
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWander

// @f4 0x142bbc6a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWander

// @f4 0x142bbc6b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWander

// @f4 0x142bbc6c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureWanderExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureWanderExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureWander

// @f4 0x142bbc6d0
namespace ns_atexit_BGSProcedureWander_InitSDM_autoRegBGSProcedureWander {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureWander;

void atexit_BGSProcedureWander_InitSDM_autoRegBGSProcedureWander()
{
    autoRegBGSProcedureWander = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureWander_InitSDM_autoRegBGSProcedureWander

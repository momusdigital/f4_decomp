// src/f4staging/f4blk_141020000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1410204f0
namespace f4m_1410204f0 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1410204f0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1410204f0SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1410204f0SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1410204f0HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1410204f0
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410204f0

// @f4 0x141020570
namespace f4m_141020570 {
extern "C" void* FUN_14108b190(void* self);

struct RefCounted_141020570 {
    void* vtable;
    long refCount;
};

extern "C" void FUN_141020570(void* self, void* arg, RefCounted_141020570** slot)
{
    RefCounted_141020570* obj = static_cast<RefCounted_141020570*>(FUN_14108b190(arg));
    RefCounted_141020570* old = *slot;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        *slot = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = reinterpret_cast<void**>(old->vtable);
                typedef void (*ReleaseFunc)(RefCounted_141020570*);
                ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[1]);
                release(old);
            }
        }
    }
}
}   // namespace f4m_141020570

// @f4 0x1410205c0
namespace f4m_1410205c0 {
class CombatBlackboardMemberBase;

class CombatCoverLocation;

template <class T0, class T1> class CombatBlackboardMember;

template <class T> class NiPointer;

// src: RTTI (slot 5 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>'s vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_1410205c0(CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>* object)
{
}
}   // namespace f4m_1410205c0

// @f4 0x1410205d0
namespace f4m_1410205d0 {
struct Obj {
    char m_pad_0x0[0xac];
    unsigned m_value;
};

unsigned FUN_1410205d0(Obj* self) { return (self->m_value >> 13) & 1; }
}   // namespace f4m_1410205d0

// @f4 0x1410205e0
namespace f4m_1410205e0 {
// FUN_1410205e0: copy dword from arg1 to arg2, return arg2.
// src: reasoned â€” load/store/return-second shape (L42 companion).
int* FUN_1410205e0(int* src, int* out) { *out = *src; return out; }
}   // namespace f4m_1410205e0

// @f4 0x1410205f0
namespace f4m_1410205f0 {
struct CoverSearchWeights
{
    float distanceWeight;
    float directionWeight;
    float exposureWeight;
    float pathWeight;
    float obstacleWeight;
    float heightWeight;
    float reachabilityWeight;
    float fullCoverWeight;
    float partialCoverWeight;
};

float FUN_1410205f0(const CoverSearchWeights* weights, uint32_t coverKind)
{
    if (coverKind == 6)
        return weights->fullCoverWeight;
    return weights->partialCoverWeight;
}
}   // namespace f4m_1410205f0

// @f4 0x141020610
namespace f4m_141020610 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float FUN_141020610(C* self)
{
    return self->unk18;
}
}   // namespace f4m_141020610

// @f4 0x141020620
namespace f4m_141020620 {
// Stand-in for the object this getter reads; only the field at 0x24 is known.
struct Unk141020620 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    float unk24;
};

float FUN_141020620(Unk141020620* obj) {
    return obj->unk24;
}
}   // namespace f4m_141020620

// @f4 0x141020630
namespace f4m_141020630 {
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
    unsigned int unka8;
};

unsigned int FUN_141020630(C* self)
{
    return self->unka8;
}
}   // namespace f4m_141020630

// @f4 0x141020640
namespace f4m_141020640 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141020640(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141020640

// @f4 0x141020650
namespace f4m_141020650 {
// FUN_141020650: returns address 0x8c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_141020650(void* self) { return (char*)self + 0x8c; }
}   // namespace f4m_141020650

// @f4 0x141020660
namespace f4m_141020660 {
// src: reasoned - float at offset 0xb4
float FUN_141020660(void* self)
{
    return *(float*)((char*)self + 0xb4);
}
}   // namespace f4m_141020660

// @f4 0x141020670
namespace f4m_141020670 {
// An object whose byte at +6 carries a two-bit state in its low bits.
struct StateBitsObject_141020670
{
	unsigned int unk00;
	unsigned short unk04;
	unsigned char m_flags;  // 06

	bool FUN_141020670() const;
};

// True when both low state bits are set.
bool StateBitsObject_141020670::FUN_141020670() const
{
	return (m_flags & 3) == 3;
}
}   // namespace f4m_141020670

// @f4 0x141020680
namespace f4m_141020680 {
// An object with two byte counters at +0x2E and +0x2F (its earlier fields are not known here).
struct ByteCounterObject_141020680
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	int unk28;
	short unk2C;
	unsigned char m_limit;  // 2E
	unsigned char m_count;  // 2F

	bool FUN_141020680() const;
};

// Whether the count at +0x2F is below the limit at +0x2E.
bool ByteCounterObject_141020680::FUN_141020680() const
{
	return m_count < m_limit;
}
}   // namespace f4m_141020680

// @f4 0x141020690
namespace f4m_141020690 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
	float fc;
};



float FUN_141020690(Object* apThis)
{

	return (apThis->fc + apThis->f8) * 0.5f;
}
}   // namespace f4m_141020690

// @f4 0x1410206b0
namespace f4m_1410206b0 {
extern uint32_t DAT_1438a55d8;
extern uint32_t DAT_1438a55e8;

struct FlagsHolder_1410206b0 {
    int unk00;
    uint32_t flags;
};

uint32_t FUN_1410206b0(const FlagsHolder_1410206b0* holder)
{
    return (DAT_1438a55e8 | DAT_1438a55d8) & holder->flags;
}
}   // namespace f4m_1410206b0

// @f4 0x1410206c0
namespace f4m_1410206c0 {
// An 88-byte record held in an array by the owner below.
struct Record58
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
};

// An object whose array of 88-byte records starts at the pointer held at +0x88.
struct RecordArrayOwner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	Record58* m_records;  // 88

	Record58* FUN_1410206c0(unsigned int a_index);
};

// Returns the address of record a_index.
Record58* RecordArrayOwner::FUN_1410206c0(unsigned int a_index)
{
	return &m_records[a_index];
}
}   // namespace f4m_1410206c0

// @f4 0x1410206d0
namespace f4m_1410206d0 {
// FUN_1410206d0: indexed word getter, table at 0x50.
// src: reasoned â€” unsigned index keeps zero-extend + scaled word load (L37).
unsigned short FUN_1410206d0(void* self, unsigned int index) {
    return *(unsigned short*)((char*)self + 0x50 + (size_t)index * 2);
}
}   // namespace f4m_1410206d0

// @f4 0x1410206e0
namespace f4m_1410206e0 {
unsigned short FUN_1410206e0(const unsigned short* value)
{
    return *value;
}
}   // namespace f4m_1410206e0

// @f4 0x1410206f0
namespace f4m_1410206f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint16_t unk34;
};

unsigned int FUN_1410206f0(UnkObject* self) {
    return self->unk34;
}
}   // namespace f4m_1410206f0

// @f4 0x141020700
namespace f4m_141020700 {
// An object whose array of pointer-sized entries starts at the pointer held at +0xB8.
struct EntryArrayOwner_141020700
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void** m_entries;  // B8

	void** FUN_141020700(unsigned int a_index);
};

// Returns the address of entry a_index.
void** EntryArrayOwner_141020700::FUN_141020700(unsigned int a_index)
{
	return &m_entries[a_index];
}
}   // namespace f4m_141020700

// @f4 0x141020710
namespace f4m_141020710 {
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
    long long unkc0;
    unsigned int unkc8;
};

unsigned int FUN_141020710(C* self)
{
    return self->unkc8;
}
}   // namespace f4m_141020710

// @f4 0x141020720
namespace f4m_141020720 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtA0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[20] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_141020720

// @f4 0x141020740
namespace f4m_141020740 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_141020740(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_141020740

// @f4 0x141020750
namespace f4m_141020750 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_141020750(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141020750

// @f4 0x141020760
namespace f4m_141020760 {
// The object whose float at 4 is read.
struct ScalarHolder
{
    uint32_t unk00;
    float value;
};

float FUN_141020760(ScalarHolder* self)
{
    return self->value;
}
}   // namespace f4m_141020760

// @f4 0x141020770
namespace f4m_141020770 {
int FUN_141020770(int *value)
{
    return *value;
}
}   // namespace f4m_141020770

// @f4 0x141020780
namespace f4m_141020780 {
enum COVER_TYPE { COVER_NONE = 0, COVER_A = 1, COVER_B = 2, COVER_C = 3, COVER_D = 4 };

struct CombatFlagsT
{
    unsigned int flags;
    bool IsSet(int bit) const { return (flags >> bit) & 1; }
};

struct CombatCoverEdgeSegment
{
    char pad[6];
    short sFlags;
    bool IsFlagSet(int bit) const { return ((unsigned int)sFlags >> bit) & 1; }
};

class CombatCoverLocation
{
public:
    COVER_TYPE QCoverType() const;
    bool QLeanCover() const { return Flags.IsSet(10) && CoverEdgeSegment.IsFlagSet(2); }
    bool QBlindCover() const { return Flags.IsSet(10) && !CoverEdgeSegment.IsFlagSet(2); }
    char pad00[0x68];
    CombatCoverEdgeSegment CoverEdgeSegment;
    char pad2[0xac - 0x68 - 8];
    CombatFlagsT Flags;
};

// src: PC_PDB_2019 0x141020780
COVER_TYPE CombatCoverLocation::QCoverType() const
{
    if (Flags.IsSet(1))
        return COVER_A;
    if (QLeanCover())
        return COVER_C;
    return QBlindCover() ? COVER_B : COVER_D;
}
}   // namespace f4m_141020780

// @f4 0x1410207f0
namespace f4m_1410207f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint16_t unk2C;
    uint8_t unk2E;
    uint8_t unk2F;
};

unsigned int FUN_1410207f0(UnkObject* self) {
    return self->unk2F;
}
}   // namespace f4m_1410207f0

// @f4 0x141020800
namespace f4m_141020800 {
struct MovementState {
    const NiPoint3* FUN_141020800() const;

    uint8_t unk00[0x80];
    NiPoint3 basePosition;
    NiPoint3 activePosition;
    uint8_t unk98[0x10];
    int32_t state;
};

// The position to use for the current state.
const NiPoint3* MovementState::FUN_141020800() const {
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        return &activePosition;
    default:
        return &basePosition;
    }
}
}   // namespace f4m_141020800

// @f4 0x141020820
namespace f4m_141020820 {
// src: reasoned - float at offset 0x164
float FUN_141020820(void* self)
{
    return *(float*)((char*)self + 0x164);
}
}   // namespace f4m_141020820

// @f4 0x141020830
namespace f4m_141020830 {
// FUN_141020830: returns address 0x158 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_141020830(void* self) { return (char*)self + 0x158; }
}   // namespace f4m_141020830

// @f4 0x141020840
namespace f4m_141020840 {
// FUN_141020840: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141020840(void* self) { return *(long long*)((char*)self + 0x118); }
}   // namespace f4m_141020840

// @f4 0x141020850
namespace f4m_141020850 {
// FUN_141020850: qword getter at far offset 0x118.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141020850(void* self) { return *(long long*)((char*)self + 0x118); }
}   // namespace f4m_141020850

// @f4 0x141020860
namespace f4m_141020860 {
void* FUN_141020860(void* value)
{
    return value;
}
}   // namespace f4m_141020860

// @f4 0x141020870
namespace f4m_141020870 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_141020870(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_141020870

// @f4 0x141020880
namespace f4m_141020880 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int FUN_141020880(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_141020880

// @f4 0x141020890
namespace f4m_141020890 {
extern const uint32_t DAT_1438a5648[];

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexArray[4];
    uint32_t uiData;

    unsigned int QExtendEdge(unsigned int auiDirection) const;
};

// src: PC_PDB_2019 0x141020890
unsigned int BSNavmeshCoverEdge::QExtendEdge(unsigned int auiDirection) const
{
    uint64_t index = auiDirection;
    uint32_t data = *(const uint32_t*)((const uint8_t*)this + 4);
    const uint8_t* table = (const uint8_t*)DAT_1438a5648;
    index += index;
    data &= *(const uint32_t*)(table + index * 8);
    uint32_t shift = *(const uint32_t*)(table + index * 8 + 12);
    return data >> shift;
}
}   // namespace f4m_141020890

// @f4 0x1410208b0
namespace f4m_1410208b0 {
// Reasoned: bit 4 or bit 3 of the signed 16-bit flags at 0x06, chosen by the argument.
struct FUN_1410208b0_Object
{
    bool FUN_1410208b0(int32_t which) const;

    uint8_t unk00[6];
    int16_t flags; // 0x06
};

bool FUN_1410208b0_Object::FUN_1410208b0(int32_t which) const
{
    int32_t f = flags;
    if (which)
        return (((uint32_t)f >> 4) & 1) ? true : false;
    return (((uint32_t)f >> 3) & 1) ? true : false;
}
}   // namespace f4m_1410208b0

// @f4 0x1410208e0
namespace f4m_1410208e0 {
// Reasoned: whether all bits of the mask are set in the 16-bit flags at 0x06.
struct FUN_1410208e0_Object
{
    bool FUN_1410208e0(uint16_t mask) const;

    uint8_t  unk00[6];
    uint16_t flags; // 0x06
};

bool FUN_1410208e0_Object::FUN_1410208e0(uint16_t mask) const
{
    return (flags & mask) == mask;
}
}   // namespace f4m_1410208e0

// @f4 0x141020900
namespace f4m_141020900 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_141020900(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_141020900

// @f4 0x141020910
namespace f4m_141020910 {
struct FUN_141020900_Base {
    
    
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
};


void* FUN_141020910(void* self) {
    if (self) {
        return (void*)((uintptr_t)self + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_141020910

// @f4 0x141020920
namespace f4m_141020920 {
// FUN_141020920: returns address 0x168 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_141020920(void* self) { return (char*)self + 0x168; }
}   // namespace f4m_141020920

// @f4 0x141020970
namespace f4m_141020970 {
struct FUN_141020970_Info
{
    uint32_t mask;
    uint8_t  unk04[0xc];
};

extern const FUN_141020970_Info DAT_1438a5628[]; // 16-byte entries

// Reasoned: this object's flags (0x04) under the mask for entry i.
struct FUN_141020970_Object
{
    uint32_t FUN_141020970(uint32_t index) const;

    uint32_t unk00;
    uint32_t flags; // 0x04
};

uint32_t FUN_141020970_Object::FUN_141020970(uint32_t index) const
{
    return DAT_1438a5628[index].mask & flags;
}
}   // namespace f4m_141020970

// @f4 0x141020990
namespace f4m_141020990 {
extern uint32_t DAT_1438a5628;
extern uint32_t DAT_1438a5638;

struct FlagsHolder {
    int unk00;
    uint32_t flags;
};

uint32_t FUN_141020990(const FlagsHolder* holder)
{
    return (DAT_1438a5638 | DAT_1438a5628) & holder->flags;
}
}   // namespace f4m_141020990

// @f4 0x1410209a0
namespace f4m_1410209a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
    uint8_t unk2D;
};

unsigned int FUN_1410209a0(UnkObject* self) {
    return self->unk2D;
}
}   // namespace f4m_1410209a0

// @f4 0x1410209b0
namespace f4m_1410209b0 {
// FUN_1410209b0: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* DAT_145ad73f0;
void* FUN_1410209b0(void* self) { return DAT_145ad73f0; }
}   // namespace f4m_1410209b0

// @f4 0x1410209c0
namespace f4m_1410209c0 {
// FUN_1410209c0: reads a global pointer.
// src: reasoned â€” DAT_-bound global load.
extern "C" void* DAT_145ad73f0;
void* FUN_1410209c0(void* self) { return DAT_145ad73f0; }
}   // namespace f4m_1410209c0

// @f4 0x1410209d0
namespace f4m_1410209d0 {
// src: reasoned - indexed float at 0x10
float FUN_1410209d0(void* self, unsigned int index)
{
    return ((float*)((char*)self + 0x10))[index];
}
}   // namespace f4m_1410209d0

// @f4 0x1410209e0
namespace f4m_1410209e0 {
// src: REASONED tests whether the leading 32-bit value is one.
bool IsLeadingValueOne(const uint32_t* value) {
    return *value == 1;
}
}   // namespace f4m_1410209e0

// @f4 0x1410209f0
namespace f4m_1410209f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
};

unsigned int FUN_1410209f0(UnkObject* self) {
    return self->unk2A;
}
}   // namespace f4m_1410209f0

// @f4 0x141020a00
namespace f4m_141020a00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int FUN_141020a00(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_141020a00

// @f4 0x141020a10
namespace f4m_141020a10 {
extern char DAT_1458d5490;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141020a10() const;
};

const void* BGSProcedureRangeExecState::FUN_141020a10() const
{
    return &DAT_1458d5490;
}
}   // namespace f4m_141020a10

// @f4 0x141020a20
namespace f4m_141020a20 {
extern char DAT_1458d5488;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141020a20() const;
};

const void* BGSProcedureRangeExecState::FUN_141020a20() const
{
    return &DAT_1458d5488;
}
}   // namespace f4m_141020a20

// @f4 0x141020a30
namespace f4m_141020a30 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

unsigned int FUN_141020a30(UnkObject* self) {
    return self->unk05;
}
}   // namespace f4m_141020a30

// @f4 0x141020a40
namespace f4m_141020a40 {
// FUN_141020a40: byte getter at far offset 0x211.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char FUN_141020a40(void* self) { return *(unsigned char*)((char*)self + 0x211); }
}   // namespace f4m_141020a40

// @f4 0x141020a50
namespace f4m_141020a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
};

unsigned int FUN_141020a50(UnkObject* self) {
    return self->unk2C;
}
}   // namespace f4m_141020a50

// @f4 0x141020a60
namespace f4m_141020a60 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_141020a60(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_141020a60

// @f4 0x141020a70
namespace f4m_141020a70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_141020a70(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_141020a70

// @f4 0x141020a80
namespace f4m_141020a80 {
// FUN_141020a80: byte getter at far offset 0x210.
// src: reasoned â€” movzx via byte arithmetic (Q4).
unsigned char FUN_141020a80(void* self) { return *(unsigned char*)((char*)self + 0x210); }
}   // namespace f4m_141020a80

// @f4 0x141020a90
namespace f4m_141020a90 {
// An object with a signed 16-bit flag word at +0x6E (its earlier fields are not known here).
struct ShortFlagObject_141020a90
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	int unk68;
	short unk6C;
	short m_flags;  // 6E

	unsigned int FUN_141020a90() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int ShortFlagObject_141020a90::FUN_141020a90() const
{
	return (m_flags & 4u) >> 2;
}
}   // namespace f4m_141020a90

// @f4 0x141020aa0
namespace f4m_141020aa0 {
__int64 FUN_141020aa0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141020aa0

// @f4 0x141020ab0
namespace f4m_141020ab0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_141020ab0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141020ab0

// @f4 0x141020ac0
namespace f4m_141020ac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_141020ac0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141020ac0

// @f4 0x141020ad0
namespace f4m_141020ad0 {
struct Obj {
    char m_pad_0x0[0xac];
    unsigned m_value;
};

unsigned FUN_141020ad0(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_141020ad0

// @f4 0x141020ae0
namespace f4m_141020ae0 {
extern char DAT_1458d5378;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141020ae0() const;
};

const void* BGSProcedureRangeExecState::FUN_141020ae0() const
{
    return &DAT_1458d5378;
}
}   // namespace f4m_141020ae0

// @f4 0x141020af0
namespace f4m_141020af0 {
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is not set.
struct FUN_141020af0_Object
{
    bool FUN_141020af0() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)flags6e >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  flags6e; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool FUN_141020af0_Object::FUN_141020af0() const
{
    return IsA() && !IsB();
}
}   // namespace f4m_141020af0

// @f4 0x141020b10
namespace f4m_141020b10 {
// Reasoned: whether flag bit 10 (0xac) is set and the 16-bit flag bit 2 (0x6e) is set.
struct FUN_141020b10_Object
{
    bool FUN_141020b10() const;
    bool IsA() const { return a ? true : false; }
    bool IsB() const { return ((uint32_t)(int32_t)flags6e >> 2) & 1; }

    uint8_t  unk00[0x6e];
    int16_t  flags6e; // 0x6e
    uint8_t  unk70[0x3c];
    uint32_t unkacLow : 10;
    uint32_t a : 1;
    uint32_t unkacHigh : 21;
};

bool FUN_141020b10_Object::FUN_141020b10() const
{
    return IsA() && IsB();
}
}   // namespace f4m_141020b10

// @f4 0x141020b30
namespace f4m_141020b30 {
// FUN_141020b30: returns address 0x16c into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_141020b30(void* self) { return (char*)self + 0x16c; }
}   // namespace f4m_141020b30

// @f4 0x141020b40
namespace f4m_141020b40 {
extern "C" void* FUN_141020b40(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_141020b40

// @f4 0x141020b50
namespace f4m_141020b50 {
extern "C" void* FUN_141020b50(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_141020b50

// @f4 0x141020b60
namespace f4m_141020b60 {
// FUN_141020b60: returns address 0x178 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_141020b60(void* self) { return (char*)self + 0x178; }
}   // namespace f4m_141020b60

// @f4 0x141020b70
namespace f4m_141020b70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58;
};

void* FUN_141020b70(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_141020b70

// @f4 0x141020b80
namespace f4m_141020b80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
};
int FUN_141020b80(const UnknownRecord* record)
{
    return record->unk74;
}
}   // namespace f4m_141020b80

// @f4 0x141020b90
namespace f4m_141020b90 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int FUN_141020b90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141020b90

// @f4 0x141020ba0
namespace f4m_141020ba0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_141020ba0(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_141020ba0

// @f4 0x141020bb0
namespace f4m_141020bb0 {
struct ContainerStruct
{
    uint8_t unk00[0x138];
    void* unk138;
};

struct DataStruct
{
    uint8_t unk00[0xdc];
    uint8_t unkdc;
};

extern "C" uint8_t FUN_141020bb0(ContainerStruct* self)
{
    void* data_ptr = self->unk138;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unkdc;
    }

    return 1;
}
}   // namespace f4m_141020bb0

// @f4 0x141020bd0
namespace f4m_141020bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
};

unsigned int FUN_141020bd0(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_141020bd0

// @f4 0x141020be0
namespace f4m_141020be0 {
// src: REASONED loads a word at the given unsigned index.
uint16_t ReadIndexedWord(const uint16_t* words, uint32_t index) {
    return words[index];
}
}   // namespace f4m_141020be0

// @f4 0x141020bf0
namespace f4m_141020bf0 {
// A 12-byte element: three floats (a point).
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

// Returns the address of element a_index of a run of points that starts two elements in (after a 24-byte header).
Point3* FUN_141020bf0(Point3* a_points, unsigned int a_index)
{
	return &a_points[a_index + 2ull];
}
}   // namespace f4m_141020bf0

// @f4 0x141020c00
namespace f4m_141020c00 {
// A 12-byte element: three floats (a point).
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
};

// Returns the address of element a_index of a run of points.
Point3* FUN_141020c00(Point3* a_points, unsigned int a_index)
{
	return &a_points[a_index];
}
}   // namespace f4m_141020c00

// @f4 0x141020c10
namespace f4m_141020c10 {
// The scale the table's counters are converted with.  src: reasoned name
extern "C" float DAT_14302fb00;

// Converts one table counter to a scaled float.  src: reasoned name
float FUN_141020c10(const unsigned short* aTable, unsigned int aIndex)
{
    return aTable[aIndex] * DAT_14302fb00;
}
}   // namespace f4m_141020c10

// @f4 0x141020c30
namespace f4m_141020c30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
};

unsigned int FUN_141020c30(UnkObject* self) {
    return self->unk29;
}
}   // namespace f4m_141020c30

// @f4 0x141020c40
namespace f4m_141020c40 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_141020c40(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_141020c40

// @f4 0x141020c90
namespace f4m_141020c90 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141020c90(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 0xd0);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141020c90

// @f4 0x141020cf0
namespace f4m_141020cf0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141020cf0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141020cf0

// @f4 0x141020d50
namespace f4m_141020d50 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141020d50(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141020d50

// @f4 0x141020db0
namespace f4m_141020db0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141020db0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141020db0

// @f4 0x141020e10
namespace f4m_141020e10 {
struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void* unknown010(uint32_t value);
};

extern Manager* DAT_145a05f90;

uint8_t FUN_141020e10(Source* object, void** result)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *result = DAT_145a05f90->unknown010(value);
    }
    else
    {
        *result = NULL;
    }
    return success;
}
}   // namespace f4m_141020e10

// @f4 0x141020e80
namespace f4m_141020e80 {
class DispatchInterface141020e80_20 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141020e80_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141020e80_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141020e80_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145a05f90;

uint8_t FUN_141020e80(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface141020e80_20*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = DAT_145a05f90;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141020e80_35*>(value5)->Invoke(value4);
        *reinterpret_cast<uint64_t*>(arg2) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface141020e80_4e*>(arg1)->Invoke(arg2 + 0x8);
        const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface141020e80_5b*>(arg1)->Invoke(arg2 + 0x10);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141020e80_4e*>(arg1)->Invoke(arg2 + 0x8);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141020e80_5b*>(arg1)->Invoke(arg2 + 0x10);
    return 1;
}
}   // namespace f4m_141020e80

// @f4 0x141020ef0
namespace f4m_141020ef0 {
class DispatchInterface141020ef0_20 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141020ef0_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141020ef0_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145a05f90;

uint8_t FUN_141020ef0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface141020ef0_20*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value4 = outputValue1;
    if (!(value4 == 0)) {
        const uint64_t value5 = DAT_145a05f90;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141020ef0_35*>(value5)->Invoke(value4);
        *reinterpret_cast<uint64_t*>(arg2) = callResult2;
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface141020ef0_4e*>(arg1)->Invoke(arg2 + 0x8);
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141020ef0_4e*>(arg1)->Invoke(arg2 + 0x8);
    return 1;
}
}   // namespace f4m_141020ef0

// @f4 0x141020fb0
namespace f4m_141020fb0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141020fb0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141020fb0

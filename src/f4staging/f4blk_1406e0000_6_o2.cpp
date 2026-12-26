// src/f4staging/f4blk_1406e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1406e6070
namespace f4m_1406e6070 {
class BGSSaveFormBuffer;
class CustomActorPackageData;
class PathingRequest;
class BSTSmartPointerIntrusiveRefCount;

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019 0x140d09b30
    void SaveString(const char* text, unsigned int flags);

    // src: reasoned names for the growable save buffer
    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPosition;

    void SaveData(const unsigned char* pData, unsigned int uiSize, unsigned int uiFlags)
    {
        if (uiSize != 1 || uiFlags != 0)
        {
            SaveDataToBuffer(pData, uiSize, uiFlags, false);
            return;
        }
        const unsigned char cData = *pData;
        unsigned int uiEnd = uiPosition + 1;
        if (uiEnd > uiCapacity)
            ExpandBuffer(uiEnd);
        pBuffer[uiPosition] = cData;
        uiPosition = uiEnd;
    }

protected:
    // src: PC_PDB_2019 0x140d0a090
    void SaveDataToBuffer(const void* data, unsigned int size, unsigned int flags, bool useEndian);

    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int requiredSize);
};

// src: PC_PDB_2019 0x1406e6070
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    using BGSSaveGameBuffer::ExpandBuffer;
};

// src: RTTI
class IAIWorldLocation
{
    // src: reasoned names for unidentified virtual entries preceding serialization
    virtual ~IAIWorldLocation();
    virtual void UnidentifiedVirtual01();
    virtual void UnidentifiedVirtual02();
    virtual void UnidentifiedVirtual03();
    virtual void UnidentifiedVirtual04();
    virtual void UnidentifiedVirtual05();
    virtual void UnidentifiedVirtual06();
    virtual void UnidentifiedVirtual07();
    virtual void UnidentifiedVirtual08();
    virtual void UnidentifiedVirtual09();
    virtual void UnidentifiedVirtual10();
    virtual void UnidentifiedVirtual11();
    virtual void UnidentifiedVirtual12();
    virtual void UnidentifiedVirtual13();
    virtual void UnidentifiedVirtual14();
    virtual void UnidentifiedVirtual15();
    virtual void UnidentifiedVirtual16();
    virtual void UnidentifiedVirtual17();
    virtual void UnidentifiedVirtual18();
    virtual void UnidentifiedVirtual19();
    virtual void UnidentifiedVirtual20();
    virtual void UnidentifiedVirtual21();
    virtual void UnidentifiedVirtual22();

public:
    // src: reasoned name for the serialized location type identifier
    virtual const BSFixedString& GetTypeName() const;
    // src: PC_PDB_2019 0x140009460
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1406e6070
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject; // src: reasoned name for the stored pointer
};

// src: PC_PDB_2019 0x1406e6070
class BGSProcedureHoverExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pTargetLocation;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    bool bHasPathingRequest;
};

// src: PC_PDB_2019 0x1406e6070
void BGSProcedureHoverExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasTargetLocation),
                               sizeof(bhasTargetLocation), 0);

    if (bhasTargetLocation)
    {
        apSaveGameBuffer->SaveString(pTargetLocation->GetTypeName().QString(), 0);
        pTargetLocation->SaveGame(apSaveGameBuffer);
    }

    const bool bHasRequest = spPathRequest.pObject != 0;
    bHasPathingRequest = bHasRequest;

    unsigned int uiEnd = apSaveGameBuffer->uiPosition + sizeof(bHasRequest);
    if (uiEnd > apSaveGameBuffer->uiCapacity)
        apSaveGameBuffer->ExpandBuffer(uiEnd);
    memcpy(apSaveGameBuffer->pBuffer + apSaveGameBuffer->uiPosition, &bHasRequest, sizeof(bHasRequest));
    apSaveGameBuffer->uiPosition = uiEnd;
}
}   // namespace f4m_1406e6070

// @f4 0x1406e6140
namespace f4m_1406e6140 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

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
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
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

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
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
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureHoverExecState)
class BGSProcedureHoverExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pTargetLocation;            // 08
    BSTSmartPointer<BSPathingRequest> spPathRequest;    // 10
    bool bHasPathingRequest;                            // 18
};

// src: PC_PDB_2019 0x1406e6140
void BGSProcedureHoverExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&bHasPathingRequest, sizeof(bHasPathingRequest), sizeof(bHasPathingRequest));
    spPathRequest.reset();
}
}   // namespace f4m_1406e6140

// @f4 0x1406e6370
namespace f4m_1406e6370 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e6370(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406e6370

// @f4 0x1406e63a0
namespace f4m_1406e63a0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406e63a0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406e63a0

// @f4 0x1406e63c0
namespace f4m_1406e63c0 {
struct Actor;
struct ActorProcess;
struct AnimationState;

struct ProcessAnimation
{
    unsigned char animationState[0x24];
    uint32_t flags;
    unsigned char blendState[3];
    uint8_t activeSlot;

    bool HasActiveSlot() const { return (static_cast<uint8_t>(flags >> 13) & 1) != 0; }
};

ProcessAnimation* FUN_140e72d30(ActorProcess* process);
uint16_t FUN_140e22e60(AnimationState* animation, uint8_t slot);
void FUN_140e3bc40(ActorProcess* process, Actor* actor, uint32_t state, bool refresh);

struct Actor
{
    unsigned char referenceState[0x128];
    unsigned char animationState[0x1d8];
    ActorProcess* process;

    void FUN_1406e63c0();
};

void Actor::FUN_1406e63c0()
{
    ActorProcess* currentProcess = process;
    if (currentProcess)
    {
        ProcessAnimation* animation = FUN_140e72d30(currentProcess);
        const uint32_t state = animation && animation->HasActiveSlot()
            ? FUN_140e22e60(reinterpret_cast<AnimationState*>(animationState), animation->activeSlot)
            : 0x41;
        FUN_140e3bc40(currentProcess, this, state, true);
    }
}
}   // namespace f4m_1406e63c0

// @f4 0x1406e6440
namespace f4m_1406e6440 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e6440(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e6440

// @f4 0x1406e64c0
namespace f4m_1406e64c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e64c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e64c0

// @f4 0x1406e6570
namespace f4m_1406e6570 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406e6570(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406e6570

// @f4 0x1406e6590
namespace f4m_1406e6590 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406e6590(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406e6590

// @f4 0x1406e65e0
namespace f4m_1406e65e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e65e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406e65e0

// @f4 0x1406e6630
namespace f4m_1406e6630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406e6630(ManagedObject* const& object)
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
}   // namespace f4m_1406e6630

// @f4 0x1406e66b0
namespace f4m_1406e66b0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406e66b0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e66b0

// @f4 0x1406e66f0
namespace f4m_1406e66f0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406e66f0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406e66f0

// @f4 0x1406e6730
namespace f4m_1406e6730 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406e6730(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406e6730

// @f4 0x1406e6780
namespace f4m_1406e6780 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1406e6780(RefCounted** apThis, RefCounted* const* apOther)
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
}   // namespace f4m_1406e6780

// @f4 0x1406e67c0
namespace f4m_1406e67c0 {
class BGSProcedureHover;
class BSFixedString;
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
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureHover, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureHover, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHover, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406e67c0

// @f4 0x1406e6810
namespace f4m_1406e6810 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf6530;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406e6810(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf6530;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406e6810

// @f4 0x1406e6860
namespace f4m_1406e6860 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406e6860 {
    ParamArray_1406e6860()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406e6860();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406e6860 {
    ParamList_1406e6860() { flag = false; }

    ParamArray_1406e6860 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406e6860  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406e6860

// @f4 0x1406e68f0
namespace f4m_1406e68f0 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureHover)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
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
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureHover : public BGSProcedureBase
{
public:
    BGSProcedureHover();
};

BGSProcedureHover::BGSProcedureHover()
{
}
}   // namespace f4m_1406e68f0

// @f4 0x1406e6a20
namespace f4m_1406e6a20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e6a20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406e6a20

// @f4 0x1406e6a70
namespace f4m_1406e6a70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e6a70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406e6a70

// @f4 0x1406e6ac0
namespace f4m_1406e6ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e6ac0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406e6ac0

// @f4 0x1406e6b20
namespace f4m_1406e6b20 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e6b20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406e6b20

// @f4 0x1406e6b70
namespace f4m_1406e6b70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class IProcedure;

// Factory creator interface (RTTI name IBSTCreator<T>).
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// BSTDerivedCreator<BGSProcedureHover, IProcedure> (RTTI name).
class ProcedureHoverCreator : public IBSTCreator<IProcedure>
{
public:
    ProcedureHoverCreator* FUN_1406e6b70(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
ProcedureHoverCreator* ProcedureHoverCreator::FUN_1406e6b70(uint32_t flags)
{
    this->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406e6b70

// @f4 0x1406e6bc0
namespace f4m_1406e6bc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureHover, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHover
{
public:
	virtual ~BGSProcedureHover() { FUN_140010cf0(this); }

	void* FUN_1406e6bc0(unsigned int flags);
};

void* BGSProcedureHover::FUN_1406e6bc0(unsigned int flags)
{
	this->BGSProcedureHover::~BGSProcedureHover();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e6bc0

// @f4 0x1406e6c20
namespace f4m_1406e6c20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cf64b8[];
extern unsigned char DAT_1438cc980[];
void* FUN_1406e5ff0(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1406e6c20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf64b8;
    FUN_1406e5ff0(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c49808;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406e6c20

// @f4 0x1406e6d60
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e6d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e6d60(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e6d60
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e6d80
namespace f4m_1406e6d80 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373ef30[];

uint8_t FUN_1406e6d80(const void*, uint32_t index)
{
    return DAT_14373ef30[index].type;
}
}   // namespace f4m_1406e6d80

// @f4 0x1406e6da0
namespace f4m_1406e6da0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
};


void FUN_1406e6da0(Object* apArg1)
{
    apArg1->vf32();
}
}   // namespace f4m_1406e6da0

// @f4 0x1406e6db0
namespace f4m_1406e6db0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373ef30[];

const char* FUN_1406e6db0(const void*, uint32_t index)
{
    return DAT_14373ef30[index].name;
}
}   // namespace f4m_1406e6db0

// @f4 0x1406e6dd0
namespace f4m_1406e6dd0 {
extern "C" {
    extern void* DAT_14373ef38[];
}

extern "C" void* FUN_1406e6dd0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373ef38[index];
}
}   // namespace f4m_1406e6dd0

// @f4 0x1406e6df0
namespace f4m_1406e6df0 {
// FUN_1406e6df0: calls virtual function 1 of the object in entry a_index of the table DAT_14373ef38.
// src: reasoned (name unknown)
class Inner_1406e6df0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e6df0 {
    Inner_1406e6df0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e6df0 DAT_14373ef38[];

struct Object_1406e6df0 {
    uint64_t unk00;  // 00

    void FUN_1406e6df0(uint32_t a_index);
};

void Object_1406e6df0::FUN_1406e6df0(uint32_t a_index)
{
    DAT_14373ef38[a_index].object->Unk01();
}
}   // namespace f4m_1406e6df0

// @f4 0x1406e6e10
namespace f4m_1406e6e10 {
class BSFixedString;
extern BSFixedString DAT_145a03178;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e6e10() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>::FUN_1406e6e10() const
{
    return DAT_145a03178;
}
}   // namespace f4m_1406e6e10

// @f4 0x1406e6e20
namespace f4m_1406e6e20 {
class BSFixedString;
extern BSFixedString DAT_145a03180;

class BGSProcedureHoverExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406e6e20() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState>::FUN_1406e6e20() const
{
    return DAT_145a03180;
}
}   // namespace f4m_1406e6e20

// @f4 0x1406e6e30
namespace f4m_1406e6e30 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a03178;

const char* FUN_1406e6e30()
{
    return &DAT_145a03178;
}
}   // namespace f4m_1406e6e30

// @f4 0x1406e6e40
namespace f4m_1406e6e40 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406e6e40(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406e6e40

// @f4 0x1406e6e60
namespace f4m_1406e6e60 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};

void FUN_1425035e0(void*);

void FUN_1406e6e60(Object* apArg1)
{
    FUN_1425035e0(&apArg1->m48);
}
}   // namespace f4m_1406e6e60

// @f4 0x1406e6e70
namespace f4m_1406e6e70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e6e70(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e6e70

// @f4 0x1406e6e90
namespace f4m_1406e6e90 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e6e90(void **item);
};

bool HolderStub::FUN_1406e6e90(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e6e90

// @f4 0x1406e6ed0
namespace f4m_1406e6ed0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e6ed0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e6ed0

// @f4 0x1406e6ee0
namespace f4m_1406e6ee0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e6ee0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e6ee0

// @f4 0x1406e6f30
namespace f4m_1406e6f30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e6f30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e6f30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e6f30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1406e6f30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406e6f30(void* context, Entry1406e6f30** item)
{
    EntryManager1406e6f30* manager = DAT_1458cd0a0;
    Entry1406e6f30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e6f30

// @f4 0x1406e6f80
namespace f4m_1406e6f80 {
// src: RTTI .?AVBGSProcedureKeepAnEyeOn@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureKeepAnEyeOn {
public:
    virtual uint32_t FUN_1406e6f80();  // vtable slot 17
    virtual bool FUN_1406e8190();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureKeepAnEyeOn::FUN_1406e6f80()
{
    return 3;
}
}   // namespace f4m_1406e6f80

// @f4 0x1406e6f90
namespace f4m_1406e6f90 {
extern "C" void FUN_1406c0780(void* self, void* b, uint32_t idx, void* slot);
extern "C" void FUN_1406e7170(void* self, void* b);
extern "C" void FUN_140717100(void* b);

struct Cls_1406e6f90 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Vtbl_1406e6f90 {
    uint8_t unk00[0x98];
    bool (*fn98)(void*);
};

struct Inner_1406e6f90 {
    uint8_t unk00[0x2c];
    uint32_t unk2c;
};

struct Obj_1406e6f90 {
    uint8_t unk00[8];
    Cls_1406e6f90* unk08;
};

extern "C" void FUN_1406e6f90(void* self, Obj_1406e6f90* b)
{
    Cls_1406e6f90* rbp = b->unk08;
    void* p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl_1406e6f90*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    FUN_1406c0780(self, b, 1, &rbp->unk08);
    FUN_1406c0780(self, b, 2, &rbp->unk10);
    p = rbp->unk08;
    if (p != nullptr) {
        if (reinterpret_cast<Vtbl_1406e6f90*>(*reinterpret_cast<void**>(p))->fn98(p)) {
            goto label_74;
        }
    }
    FUN_140717100(b);
    return;

label_74:
    if (reinterpret_cast<Inner_1406e6f90*>(*reinterpret_cast<void**>(b))->unk2c > 1) {
        return;
    }
    FUN_1406e7170(self, b);
}
}   // namespace f4m_1406e6f90

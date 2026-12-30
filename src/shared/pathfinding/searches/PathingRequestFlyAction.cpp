// Functions of shared/pathfinding/searches/PathingRequestFlyAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "shared/EntryManager.h"
#include "shared/Factory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x140792ff0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PathingRequestFlyAction_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140793010  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PathingRequestFlyAction_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PathingRequestFlyAction_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140793050  shared/pathfinding/searches/PathingRequestFlyAction.cpp:33
namespace ns_PathingRequestFlyAction_ctor {
extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

// Stand-in for the PathingRequest base constructor (PathingRequestFly_ctor).
struct NiPoint3
{
    NiPoint3() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

class PathingRequestBase_PathingRequestFly_ctor
{
public:
    PathingRequestBase_PathingRequestFly_ctor() throw();
    virtual ~PathingRequestBase_PathingRequestFly_ctor() throw();

    char pad08[0x160 - 8];
};

// src: RTTI (vtable ??_7PathingRequestFlyAction@@6B@)
class TESIdleForm;
class PathingRequestFlyAction : public PathingRequestBase_PathingRequestFly_ctor
{
public:
    PathingRequestFlyAction() throw();
    virtual ~PathingRequestFlyAction() throw();

    uint64_t actionType;            // 0x160
    NiPoint3 direction;       // 0x168
    uint32_t pad174;
    TESIdleForm* pFormEntry;
    TESIdleForm* pFormAction;
    TESIdleForm* pFormActionFailed;
    uint8_t flag190;
    uint32_t uiTargetCollisionGroup;
};

PathingRequestFlyAction::PathingRequestFlyAction() throw()
    : actionType(0x18a), pFormEntry(0), pFormAction(0), pFormActionFailed(0), flag190(0), uiTargetCollisionGroup(0)
{
}
}   // namespace ns_PathingRequestFlyAction_ctor

// @f4 0x1407930e0  shared/pathfinding/searches/PathingRequestFlyAction.cpp:47
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x158];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	char pad174[0x4];
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned char u190;
	char pad191[0x3];
	unsigned int u194;
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	char pad174[0x4];
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned char u190;
	char pad191[0x3];
	unsigned int u194;
};

extern void* PathingRequestFlyAction_vftable[];
void PathingRequestFly_ctor_2();

Object* PathingRequestFlyAction_ctor_2(Object* apThis, Arg1* apArg1)
{
	PathingRequestFly_ctor_2();
	apThis->pVtable = PathingRequestFlyAction_vftable;
	apThis->u160 = apArg1->u160;
	apThis->u164 = apArg1->u164;
	apThis->u168 = apArg1->u168;
	apThis->u16c = apArg1->u16c;
	apThis->u170 = apArg1->u170;
	apThis->u178 = apArg1->u178;
	apThis->u180 = apArg1->u180;
	apThis->u188 = apArg1->u188;
	apThis->u190 = (unsigned char)apArg1->u190;
	apThis->u194 = apArg1->u194;
	return apThis;
}

// @f4 0x1407931a0  shared/pathfinding/searches/PathingRequestFlyAction.cpp:52
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyAction_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x1407931d0  shared/pathfinding/searches/PathingRequestFlyAction.cpp:60
uint64_t PathingRequestFly_CopyTo(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t PathingRequestFlyAction_CopyTo(uint64_t self, uint64_t apDest, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x160);
    *reinterpret_cast<uint32_t*>(apDest + 0x160) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x164);
    *reinterpret_cast<uint32_t*>(apDest + 0x164) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x168);
    *reinterpret_cast<uint32_t*>(apDest + 0x168) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(self + 0x16c);
    *reinterpret_cast<uint32_t*>(apDest + 0x16c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(self + 0x170);
    *reinterpret_cast<uint32_t*>(apDest + 0x170) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(self + 0x178);
    *reinterpret_cast<uint64_t*>(apDest + 0x178) = value11;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(self + 0x180);
    *reinterpret_cast<uint64_t*>(apDest + 0x180) = value13;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(self + 0x188);
    *reinterpret_cast<uint64_t*>(apDest + 0x188) = value15;
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(self + 0x190);
    *reinterpret_cast<uint8_t*>(apDest + 0x190) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(self + 0x194);
    *reinterpret_cast<uint32_t*>(apDest + 0x194) = value19;
    return PathingRequestFly_CopyTo(self, apDest, arg3, arg4);
}

// @f4 0x140793260  shared/pathfinding/searches/PathingRequestFlyAction.cpp:75
namespace ns_PathingRequestFlyAction_GetType {
extern int icrc_PathingRequestFlyAction;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyAction_GetType()
{
    if (icrc_PathingRequestFlyAction == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyAction, "PathingRequestFlyAction", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyAction;
}
}   // namespace ns_PathingRequestFlyAction_GetType

// @f4 0x1407932a0  shared/pathfinding/searches/PathingRequestFlyAction.cpp:81
namespace ns_PathingRequestFlyAction_GetClassType {
extern int icrc_PathingRequestFlyAction;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyAction_GetClassType()
{
    if (icrc_PathingRequestFlyAction == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyAction, "PathingRequestFlyAction", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyAction;
}
}   // namespace ns_PathingRequestFlyAction_GetClassType

// @f4 0x140793480  shared/pathfinding/searches/PathingRequestFlyAction.cpp:136
namespace ns_PathingRequestFlyAction_Read {
class TESObjectREFR;
class TESIdleForm;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long uiRefCount;
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
};

class TESFileArray;
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual TESObjectREFR *AsReference();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadInt(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUShort(unsigned short &) = 0;
  virtual void ReadChar(char &) = 0;
  virtual void ReadByte(unsigned char &) = 0;
  virtual void ReadString(void *) = 0;
  virtual void ReadBool(bool &) = 0;
  virtual void ReadLocation(void *) = 0;
  virtual void ReadFormID(unsigned &) = 0;
};
class NiPoint3 {
public:
  float x, y, z;
  void Read(BSPathingStreamRead &arStream) {
    arStream.ReadFloat(x);
    arStream.ReadFloat(y);
    arStream.ReadFloat(z);
  }
};
enum DEFAULT_OBJECT {};

class PathingRequestFly {
public:
  virtual ~PathingRequestFly();
  virtual void Read(BSPathingStreamRead &arStream);
  char pad08[0x160 - 0x08];
};

class PathingRequestFlyAction : public PathingRequestFly {
public:
  virtual void Read(BSPathingStreamRead &arStream);
  DEFAULT_OBJECT eActionType;
  BSPointerHandle<TESObjectREFR> hTarget;
  NiPoint3 TargetLocation;
  const TESIdleForm *pFormEntry;
  const TESIdleForm *pFormAction;
  const TESIdleForm *pFormActionFailed;
  bool bDisableCollisionChecks;
  unsigned int uiTargetCollisionGroup;
};

static inline const TESIdleForm *AsIdle(TESForm *apForm) {
  const TESIdleForm *pIdle = 0;
  if (apForm && apForm->formType == 0x51)
    pIdle = reinterpret_cast<const TESIdleForm *>(apForm);
  return pIdle;
}

// src: PC_PDB_2019 0x140793480
void PathingRequestFlyAction::Read(BSPathingStreamRead &arStream) {
  PathingRequestFly::Read(arStream);
  unsigned uivalue = 0;
  arStream.ReadUnsigned(uivalue);
  eActionType = static_cast<DEFAULT_OBJECT>(uivalue);
  bool bhasTarget = false;
  arStream.ReadBool(bhasTarget);
  if (bhasTarget) {
    unsigned formID;
    arStream.ReadFormID(formID);
    TESForm *pForm = TESForm::GetFormByNumericID(formID);
    hTarget = GetHandle(pForm ? pForm->AsReference() : 0);
  }
  TargetLocation.Read(arStream);
  bool bhasIdle = false;
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormEntry = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormAction = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormActionFailed = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bDisableCollisionChecks);
  arStream.ReadUnsigned(uiTargetCollisionGroup);
}
}   // namespace ns_PathingRequestFlyAction_Read

// @f4 0x140793660  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFlyAction_lambda_2feccaa0_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1407936e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingRequestFlyAction_lambda_ec1ee69e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFlyAction_lambda_ec1ee69e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestFlyAction_lambda_ec1ee69e_operator_call

// @f4 0x140793770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFlyAction_lambda_64845043_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PathingRequestFlyAction_lambda_64845043_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PathingRequestFlyAction_lambda_64845043_operator_call

// @f4 0x1407937c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFlyAction_lambda_64845043_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestFlyAction_lambda_64845043_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PathingRequestFlyAction_lambda_64845043_helper_func_cdecl

// @f4 0x140793840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingRequestFlyAction_lambda_40a06804_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingRequestFlyAction_lambda_40a06804_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingRequestFlyAction_lambda_40a06804_operator_call

// @f4 0x140793860  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingRequestFlyAction_lambda_40a06804_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140793890  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyAction {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyAction;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyAction

// @f4 0x1407938e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyAction {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyAction;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyAction

// @f4 0x140793930  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyAction {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestFlyAction;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyAction;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyAction(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestFlyAction;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyAction;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyAction

// @f4 0x140793a50
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyAction {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template <class Request>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyAction(uint32_t flags);
};

template <>
IBSTCreator<BSPathingRequest>* IBSTCreator<BSPathingRequest>::AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyAction(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyAction

// @f4 0x140793aa0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyAction {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyAction(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyAction

// @f4 0x140793af0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyAction {
extern const unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction,BSPathingRequest,64>::`scalar deleting destructor'  // src: PDB 1.10.155
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyAction(void* thisPtr, unsigned int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = IBSTCreator_BSPathingRequest_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyAction

// @f4 0x140793b40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyAction {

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
//   BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyAction_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyAction

// @f4 0x140793b90
namespace ns_PathingRequestFlyAction_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyAction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_PathingRequestFlyAction_scalar_deleting_dtor

// @f4 0x140793bf0  bssystem/bstcreatefactory.h:110
class MemoryManager;
class PathingRequestFlyAction;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyAction* PathingRequestFlyAction_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyAction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyAction* BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestFlyAction_ctor(storage);
    }
    return nullptr;
}

// @f4 0x140793c40  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestFlyAction_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140793c60  shared/pathfinding/searches/PathingRequestFlyAction.h:186
namespace ns_PathingRequestFlyAction_QActionFailedIdle {
class TESIdleForm;
struct PathingRequestFlyAction {
    char m_pad_0x0[0x188];
    TESIdleForm* pFormActionFailed;
    const TESIdleForm* QActionFailedIdle();
};

const TESIdleForm* PathingRequestFlyAction::QActionFailedIdle() { return pFormActionFailed; }
}   // namespace ns_PathingRequestFlyAction_QActionFailedIdle

// @f4 0x140793c70  shared/pathfinding/searches/PathingRequestFlyAction.h:172
namespace ns_PathingRequestFlyAction_QActionIdle {
class TESIdleForm;
struct PathingRequestFlyAction {
    char m_pad_0x0[0x180];
    TESIdleForm* pFormAction;
    const TESIdleForm* QActionIdle();
};

const TESIdleForm* PathingRequestFlyAction::QActionIdle() { return pFormAction; }
}   // namespace ns_PathingRequestFlyAction_QActionIdle

// @f4 0x140793c80  shared/pathfinding/searches/PathingRequestFlyAction.h:158
namespace ns_PathingRequestFlyAction_QEntryIdle {
class TESIdleForm;
struct PathingRequestFlyAction {
    char m_pad_0x0[0x178];
    TESIdleForm* pFormEntry;
    const TESIdleForm* QEntryIdle();
};

const TESIdleForm* PathingRequestFlyAction::QEntryIdle() { return pFormEntry; }
}   // namespace ns_PathingRequestFlyAction_QEntryIdle

// @f4 0x140793c90  shared/pathfinding/searches/PathingRequestFlyAction.h:130
namespace ns_PathingRequestFlyAction_QTarget {
    struct PathingRequestFlyAction { char m_pad[1];
    PathingRequestFlyAction* QTarget();
};
PathingRequestFlyAction* PathingRequestFlyAction::QTarget() { return (PathingRequestFlyAction*)(this + 0x164); }
}   // namespace ns_PathingRequestFlyAction_QTarget

// @f4 0x142a66250  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PathingRequestFlyAction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestFlyAction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathingRequestFlyAction, 0);
}

// @f4 0x142a66260  shared/pathfinding/searches/PathingRequestFlyAction.cpp:21
namespace ns_init_autoRegisterPathingRequestFlyAction {
extern int icrc_PathingRequestFlyAction;
extern unsigned char autoRegisterPathingRequestFlyAction[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyAction(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyAction();

void init_autoRegisterPathingRequestFlyAction()
{
    if (icrc_PathingRequestFlyAction == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyAction, "PathingRequestFlyAction", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyAction(autoRegisterPathingRequestFlyAction, icrc_PathingRequestFlyAction);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyAction);
}
}   // namespace ns_init_autoRegisterPathingRequestFlyAction

// @f4 0x142bbe440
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

// @f4 0x142bbe4c0
namespace ns_atexit_autoRegisterPathingRequestFlyAction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyAction;

void atexit_autoRegisterPathingRequestFlyAction()
{
    autoRegisterPathingRequestFlyAction = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlyAction

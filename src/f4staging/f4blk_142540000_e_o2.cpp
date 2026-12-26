// src/f4staging/f4blk_142540000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <DirectXMath.h>

// @f4 0x14254e0c0
namespace f4m_14254e0c0 {
extern const float DAT_142c48d60;

static inline __m128 loadRow(const NiPoint4 &row) {
    return _mm_load_ps(row.m_pt);
}

static inline NiPoint4 rotate(const __m128& basisX, const __m128& basisY, const __m128& basisZ, __m128 v) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), basisX);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), basisY);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), basisZ);
    NiPoint4 row;
    _mm_store_ps(row.m_pt, _mm_add_ps(_mm_add_ps(x, y), z));
    return row;
}

static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
    NiMatrix3 result;
    const __m128& basisX = loadRow(rhs.m_pEntry[0]);
    const __m128& basisY = loadRow(rhs.m_pEntry[1]);
    const __m128& basisZ = loadRow(rhs.m_pEntry[2]);
    NiPoint4 first = lhs.m_pEntry[0];
    NiPoint4 second = lhs.m_pEntry[1];
    NiPoint4 rotatedFirst = rotate(basisX, basisY, basisZ, loadRow(first));
    NiPoint4 third = lhs.m_pEntry[2];
    NiPoint4 rotatedSecond = rotate(basisX, basisY, basisZ, loadRow(second));
    NiPoint4 rotatedThird = rotate(basisX, basisY, basisZ, loadRow(third));
    result.m_pEntry[0] = rotatedFirst;
    result.m_pEntry[1] = rotatedSecond;
    result.m_pEntry[2] = rotatedThird;
    return result;
}

struct BSPathingLocation;

// Slot nine is unresolved on IMovementState. Both calls pass a point by reference.
class MovementRotationSource : public IMovementInterface {
public:
  virtual ~MovementRotationSource();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};

class IMovementTransformInterface {
public:
  virtual ~IMovementTransformInterface();
  virtual void unresolved_vfunc_1();
  virtual void GetTransform(NiTransform &) const = 0;
};

extern const char DAT_146594740;

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual IMovementTransformInterface *QueryInterface(const void *) = 0;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
};

class MovementStateTransformOverride : public MovementRotationSource {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation);
}

// src: PC_PDB_2019 0x14254e0c0
void MovementStateTweener::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiMatrix3 actorMovementRot;
  NiMatrix3 untweenedMovementRot;
  NiPoint3 actorMovementRotEuler;
  if (pRegisterInterface) {
    IMovementTransformInterface *pTweener = pRegisterInterface->QueryInterface(&DAT_146594740);
    if (pTweener) {
      reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
      MovementUtils::ComputeRotationFromEulerAngles(actorMovementRotEuler.z, actorMovementRotEuler.x, actorMovementRotEuler.y, actorMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = DAT_142c48d60;
      pTweener->GetTransform(tweenerXForm);
      untweenedMovementRot = multiply(actorMovementRot, tweenerXForm.m_Rotate);
      untweenedMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(arRetMovementRotation);
}
}   // namespace f4m_14254e0c0

// @f4 0x14254e250
namespace f4m_14254e250 {
struct Source_14254e250 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void FUN_1424cb650(void* source, void* record);

// Lets the object's source (+0x10) fill the record's part at +0x30, completes the record with FUN_1424cb650 and sets
// its float at +0x3C to 1.
void FUN_14254e250(char* object, char* record)
{
    (*reinterpret_cast<Source_14254e250**>(object + 0x10))->Fill(record + 0x30);
    FUN_1424cb650(*reinterpret_cast<Source_14254e250**>(object + 0x10), record);
    *reinterpret_cast<float*>(record + 0x3C) = 1.0f;
}
}   // namespace f4m_14254e250

// @f4 0x14254e290
namespace f4m_14254e290 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateTweener;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementStateTweener, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14254e290

// @f4 0x14254e2e0
namespace f4m_14254e2e0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_1430353a0[];

struct Key14254e2e0 {
    const void* data;
};

struct FactoryManager14254e2e0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14254e2e0* FUN_140282470();
// Register a creator under a key.
void FUN_140282840(void* factories, const Key14254e2e0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14254e2e0 {
    const void* const* vftable;

    AutoRegisterFactory14254e2e0* FUN_14254e2e0(const Key14254e2e0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14254e2e0* AutoRegisterFactory14254e2e0::FUN_14254e2e0(const Key14254e2e0& key)
{
    vftable = DAT_1430353a0;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, key, self);
    return this;
}
}   // namespace f4m_14254e2e0

// @f4 0x14254e330
namespace f4m_14254e330 {
// Vtables stored into the object during construction.
extern void* DAT_1430353a0;
extern void* DAT_1430353e0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14254e330(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430353a0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430353e0;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14254e330

// @f4 0x14254e420
namespace f4m_14254e420 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254e420(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254e420(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e420

// @f4 0x14254e470
namespace f4m_14254e470 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254e470(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254e470(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e470

// @f4 0x14254e4c0
namespace f4m_14254e4c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254e4c0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254e4c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e4c0

// @f4 0x14254e510
namespace f4m_14254e510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254e510(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254e510(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e510

// @f4 0x14254e560
namespace f4m_14254e560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { FUN_1424ef0d0(this); }

	void* FUN_14254e560(unsigned int flags);
};

void* IMovementState::FUN_14254e560(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254e560

// @f4 0x14254e5c0
namespace f4m_14254e5c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14254d6d0(void*, int);

void* FUN_14254e5c0(void* apArg1, int apArg2)
{
    FUN_14254d6d0(apArg1, apArg2);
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
}   // namespace f4m_14254e5c0

// @f4 0x14254e620
namespace f4m_14254e620 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateTweener@@6B@
extern const void* const DAT_1430351e8[];
// src: RTTI vtable ??_7MovementStateTweener@@6BMovementStateTransformOverride@@@
extern const void* const DAT_143035268[];

// MovementStateTweener (src: RTTI), 0x28 bytes
struct MovementStateTweener {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void FUN_1424e6cc0(MovementStateTweener* object);

// src: RTTI (allocates and constructs a MovementStateTweener)
MovementStateTweener* CreateMovementStateTweener()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementStateTweener* object = static_cast<MovementStateTweener*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementStateTweener), 0, false));
    if (object) {
        FUN_1424e6cc0(object);
        object->field20 = 0;
        object->vtable = DAT_1430351e8;
        object->vtableMovementStateTransformOverride = DAT_143035268;
        return object;
    }
    return 0;
}
}   // namespace f4m_14254e620

// @f4 0x14254e6a0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254e6a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14254e6a0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14254e6a0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14254e6c0
namespace f4m_14254e6c0 {
// MovementStateFollowPath: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateFollowPath {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateFollowPath and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const DAT_143035438[];
extern const void* const DAT_1430354b8[];
// base-class constructor
void FUN_1424e6cc0(MovementStateFollowPath* object);

// src: RTTI: constructor of MovementStateFollowPath
MovementStateFollowPath* ConstructMovementStateFollowPath(MovementStateFollowPath* object)
{
    FUN_1424e6cc0(object);
    object->vtable = DAT_143035438;
    object->interfaceVtable = DAT_1430354b8;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_14254e6c0

// @f4 0x14254e700
namespace f4m_14254e700 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594f08;
extern unsigned char DAT_142d3f208[];
extern unsigned char DAT_143035438[];
extern unsigned char DAT_1430354b8[];
extern unsigned char DAT_146594f00[];
void* FUN_141b41d40(void*, const char*);
void FUN_1424e6d00(Object*);
void* FUN_1424ef0d0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142c03c50();

void FUN_14254e700(Object* apArg1)
{
    apArg1->m0 = DAT_143035438;
    apArg1->m18 = DAT_1430354b8;
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594f08 & 1) == 0)
        {
            DAT_146594f08 = DAT_146594f08 | 1;
            FUN_141b41d40(DAT_146594f00, "Path Following Movement State");
            FUN_142936bcc(FUN_142c03c50);
        }
        apArg1->m20->vf4(DAT_146594f00);
        apArg1->m20 = 0;
    }
    apArg1->m18 = DAT_142d3f208;
    FUN_1424ef0d0(&apArg1->m18);
    FUN_1424e6d00(apArg1);
}
}   // namespace f4m_14254e700

// @f4 0x14254e7a0
namespace f4m_14254e7a0 {
extern int DAT_146594f08;
extern unsigned char DAT_146594f00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03c50();

void* FUN_14254e7a0()
{
    if ((DAT_146594f08 & 1) == 0)
    {
        DAT_146594f08 = DAT_146594f08 | 1;
        FUN_141b41d40(DAT_146594f00, "Path Following Movement State");
        FUN_142936bcc(FUN_142c03c50);
    }
    return DAT_146594f00;
}
}   // namespace f4m_14254e7a0

// @f4 0x14254e800
namespace f4m_14254e800 {
extern int DAT_146594f08;
extern unsigned char DAT_146594f00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03c50();

void* FUN_14254e800()
{
    if ((DAT_146594f08 & 1) == 0)
    {
        DAT_146594f08 = DAT_146594f08 | 1;
        FUN_141b41d40(DAT_146594f00, "Path Following Movement State");
        FUN_142936bcc(FUN_142c03c50);
    }
    return DAT_146594f00;
}
}   // namespace f4m_14254e800

// @f4 0x14254e860
namespace f4m_14254e860 {
class MovementStateFollowPath;

bool FUN_14254e860(const MovementStateFollowPath*)
{
    return false;
}
}   // namespace f4m_14254e860

// @f4 0x14254e870
namespace f4m_14254e870 {
// Always false (a trivial override).
bool FUN_14254e870()
{
    return false;
}
}   // namespace f4m_14254e870

// @f4 0x14254e880
namespace f4m_14254e880 {
class MovementStateFollowPath;

int FUN_14254e880(const MovementStateFollowPath*)
{
    return 0;
}
}   // namespace f4m_14254e880

// @f4 0x14254e890
namespace f4m_14254e890 {
struct Object_14254e890
{
    void* unk00;                     
};

struct MovementState_14254e890
{
    virtual void unk00();                                                   
    virtual void unk08(Object_14254e890* name, void* outParam); 
};

struct Event_14254e890
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    void* outParam;                  
    MovementState_14254e890* state;  
};

extern Object_14254e890 DAT_146594f00;
extern uint32_t DAT_146594f08;
extern char DAT_143035648[];
extern uint8_t DAT_142c03c50;

void FUN_141b41d40(Object_14254e890* self, const char* text);
void FUN_142936bcc(void* target);

void FUN_14254e890(Event_14254e890* __restrict event, MovementState_14254e890* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = DAT_146594f08;
    if ((flags & 1) == 0)
    {
        DAT_146594f08 = flags | 1;
        FUN_141b41d40(&DAT_146594f00, DAT_143035648);
        FUN_142936bcc(&DAT_142c03c50);
    }
    state->unk08(&DAT_146594f00, outParam);
}
}   // namespace f4m_14254e890

// @f4 0x14254e900
namespace f4m_14254e900 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int DAT_146594f08;
extern unsigned char DAT_146594f00[];
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142c03c50();

void FUN_14254e900(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((DAT_146594f08 & 1) == 0)
        {
            DAT_146594f08 = DAT_146594f08 | 1;
            FUN_141b41d40(DAT_146594f00, "Path Following Movement State");
            FUN_142936bcc(FUN_142c03c50);
        }
        apArg1->m20->vf4(DAT_146594f00);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_14254e900

// @f4 0x14254e970
namespace f4m_14254e970 {
void* FUN_14254e970(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace f4m_14254e970

// @f4 0x14254e980
namespace f4m_14254e980 {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

class BSPathingLocation;
class IMovementInterface;
class IMovementState;

extern unsigned char DAT_1465948e0[];  // IMovementQueryPathFollowing::TypeString, src: PDB 1.10.155

// src: PDB 1.10.155 (IMovementInterface / IMovementState)
class IMovementInterface
{
public:
    virtual ~IMovementInterface() = 0;                                                                      // 00
};

class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                                                        // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0;                            // 02
    virtual void FUN_14254e980(NiPoint3* arRetLocation) = 0;                                                // 03
};

// src: RTTI (MovementStateFollowPath : MovementAgent, MovementStateTransformOverride; PDB 1.10.155)
class MovementStateTransformOverride : public IMovementState
{
};

// src: PDB 1.10.155 (IMovementControllerRegisterInterface_vtbl: RegisterInterface / GetInterface x2 / UnregisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                                                    // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0;                        // 02
    virtual const IMovementInterface* GetInterface(const BSFixedString* acsTypeString) const = 0;            // 03
    virtual void UnregisterInterface(const BSFixedString* acsTypeString) = 0;                                // 04
};

// src: PDB 1.10.155 (IMovementQueryPathFollowing_vtbl, slot 16 = FindClosestPointOnPath at vtable offset 0x80)
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing() = 0;                                                             // 00
    virtual bool QLastGoalReached() = 0;                                                                    // 01
    virtual bool QLastPathInterrupted() = 0;                                                                // 02
    virtual float QCurrentPathParameter() = 0;                                                              // 03
    virtual bool IsPathing() = 0;                                                                           // 04
    virtual bool IsMoving() = 0;                                                                            // 05
    virtual bool GetCurrentRequest(void* apRequest) = 0;                                                    // 06
    virtual bool GetCurrentPath(void* apPath) = 0;                                                          // 07
    virtual bool GetCurrentGoalAndRadius(NiPoint3* arRetGoal, float* afRetRadius) = 0;                      // 08
    virtual bool GetDistanceToCurrentGoal(float* afRetDistance) = 0;                                        // 09
    virtual bool HasCurrentGoalAngle() = 0;                                                                 // 0A
    virtual bool CalculateAnticipatedLocation(float afAhead, NiPoint3* arRetLocation) = 0;                  // 0B
    virtual bool CalculateAnticipatedLocationAndDirection(float afAhead, NiPoint3* arRetLocation, NiPoint3* arRetDirection) = 0; // 0C
    virtual bool CalculateMaximumSpeedToFollowPath(float afX, float afY, float afZ, float afA, float afB, float afC, float* afRet) = 0; // 0D
    virtual bool FindPointOnPath(float afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection, float* afRet) = 0;         // 0E
    virtual bool FindPointOnPathFromParameter(float afParameter, NiPoint3A* arRetPoint) = 0;                // 0F
    virtual bool FindClosestPointOnPath(const NiPoint3A* acpLocation, const float& afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection) = 0; // 10
};

// src: PDB 1.10.155 (MovementAgent : BSIntrusiveRefCounted, member pMovementState)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    unsigned long uiRefCount;         // BSIntrusiveRefCounted
    IMovementState* pMovementState;   // +0x10, the base movement state this agent drives
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x20, src: PDB 1.10.155
    void FUN_14254e980(NiPoint3* arRetLocation);               // IMovementState slot 03
};

// 0x14254e980 - MovementStateFollowPath::DoGetLocation // src: RTTI (vtable slot 3), PDB 1.10.155
void MovementStateFollowPath::FUN_14254e980(NiPoint3* arRetLocation)
{
    NiPoint3A actorLoc;
    NiPoint3A tempLocation;
    NiPoint3A ignoreTangent;
    IMovementQueryPathFollowing* pQuery;

    pMovementState->FUN_14254e980(&actorLoc);

    if (pRegisterInterface != nullptr &&
        ((pQuery = reinterpret_cast<IMovementQueryPathFollowing*>(pRegisterInterface->GetInterface(
              (const BSFixedString*)DAT_1465948e0))) != nullptr) &&
        pQuery->FindClosestPointOnPath(&actorLoc, 0.0f, &tempLocation, &ignoreTangent)) {
        arRetLocation->x = tempLocation.x;
        arRetLocation->y = tempLocation.y;
        arRetLocation->z = tempLocation.z;
    } else {
        arRetLocation->x = actorLoc.x;
        arRetLocation->y = actorLoc.y;
        arRetLocation->z = actorLoc.z;
    }
}
}   // namespace f4m_14254e980

// @f4 0x14254ea40
namespace f4m_14254ea40 {
// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString DAT_146594740;

// The tween interface a movement controller publishes: destructor, GetTransform, GetCCTransform (MovementTweenerArbiter).
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual bool GetTransform(NiTransform& arTransform) const = 0;
};

// The wrapped state as this function reads it: IMovementState's slot 4 is GetEulerAngles (the shared header leaves it unnamed,
// and without the NiPoint3& it takes).
struct IMovementStateEuler_14254ea40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementStateEuler_14254ea40* pMovementState;
};

// Introduces the DoGet... implementation slots the derived states override (vtable slot 4: DoGetEulerAngles).
struct MovementStateTransformOverride : IMovementState {
private:
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float fZAngle, float fXAngle, float fYAngle, NiMatrix3& kRot);
}

// Q14: the inline NiMatrix3::Transpose(NiMatrix3&), shaped like its kept copies 0x14013f2c0 / 0x14013f260: DirectX's 4x4
// transpose of the three padded rows and g_XMIdentityR3; the fourth row is not stored.
static inline void TransposeNiMatrix3(const NiMatrix3& arMat, NiMatrix3& result)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
}

// Q14: the inline NiMatrix3::operator*(const NiMatrix3&), shaped like its kept copy 0x14013e380: row i of the result
// combines the rows of arLhs with the elements of arRhs's row i (arRhs * arLhs). The row loads are staged as the original
// stages them.
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    __m128 a2 = _mm_load_ps(arLhs.m_pEntry[2].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2)));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2)));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), a2)));
    return result;
}

// src: PC_PDB_2019 0x14254ea40

void MovementStateFollowPath::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    NiPoint3 baseEulerAngles;
    pMovementState->GetEulerAngles(baseEulerAngles);

    IMovementControllerRegisterInterface* pRegister = pRegisterInterface;
    if (pRegister)
    {
        const IMovementQueryTweener* pTweener = static_cast<const IMovementQueryTweener*>(
            pRegister->GetMutableInterface(DAT_146594740));
        if (pTweener)
        {
            NiMatrix3 actorRot;
            MovementUtils::ComputeRotationFromEulerAngles(baseEulerAngles.z, baseEulerAngles.x, baseEulerAngles.y, actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 transposed;
            TransposeNiMatrix3(tweenerXForm.m_Rotate, transposed);
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(transposed, actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }

    arRetEulerAngles = baseEulerAngles;
}
}   // namespace f4m_14254ea40

// @f4 0x14254ee10
namespace f4m_14254ee10 {
class FUN_14254ee10_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct FUN_14254ee10_Outer
{
    FUN_14254ee10_Target* target;
};

struct FUN_14254ee10_Inner
{
    void FUN_14254ee10();
};

void FUN_14254ee10_Inner::FUN_14254ee10()
{
    reinterpret_cast<FUN_14254ee10_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace f4m_14254ee10

// @f4 0x14254ee30
namespace f4m_14254ee30 {
class FUN_14254ee30_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct FUN_14254ee30_Outer
{
    FUN_14254ee30_Target* target;
};

struct FUN_14254ee30_Inner
{
    void FUN_14254ee30();
};

void FUN_14254ee30_Inner::FUN_14254ee30()
{
    reinterpret_cast<FUN_14254ee30_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace f4m_14254ee30

// @f4 0x14254ee50
namespace f4m_14254ee50 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

// Interface id passed to the controller's interface lookup (name unknown).
extern const char DAT_146594740[];

// The interface DAT_146594740 identifies (name unknown): slot 3 reports a translation and a heading change.
class IMovementQueryHeadingDelta
{
public:
    virtual ~IMovementQueryHeadingDelta();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void GetDelta(NiPoint3& arTranslation, float& arHeading) const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementStateTransformOverride; slot 8 is DoGetRotationSpeed)
struct MovementStateTransformOverride
{
    virtual ~MovementStateTransformOverride();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const = 0;
};

// src: PC_PDB_2019 (MovementAgent, reduced; the field at 0x10 is the transform the state falls back to, reasoned name)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    MovementStateTransformOverride* pBaseTransform;     // 10
};

// src: PC_PDB_2019 (MovementStateFollowPath)
class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 20
};

// src: PC_PDB_2019 0x14254ee50 (BSPathfinding/MovementStateFollowPath.cpp)
// The rotation speed of the fallback transform; when the controller offers a heading change, it is taken off the
// rotation speed's z.
void MovementStateFollowPath::DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const
{
    arOutRotationSpeed = DAT_145c08da0;
    if (pRegisterInterface)
    {
        IMovementQueryHeadingDelta* pQuery = (IMovementQueryHeadingDelta*)pRegisterInterface->QueryInterface(DAT_146594740);
        if (pQuery)
        {
            NiPoint3 kTranslation = DAT_145c08da0;
            float fHeading = 0.0f;
            pQuery->GetDelta(kTranslation, fHeading);
            NiPoint3 kRotationSpeed;
            pBaseTransform->DoGetRotationSpeed(kRotationSpeed);
            arOutRotationSpeed.x = kRotationSpeed.x;
            arOutRotationSpeed.y = kRotationSpeed.y;
            arOutRotationSpeed.z = kRotationSpeed.z - fHeading;
            return;
        }
    }
    pBaseTransform->DoGetRotationSpeed(arOutRotationSpeed);
}
}   // namespace f4m_14254ee50

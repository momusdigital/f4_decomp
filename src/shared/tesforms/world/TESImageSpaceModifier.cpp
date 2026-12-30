// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "shared/IFormFactory.h"
#include "shared/Vector3.h"
#include "types/NiInterpolator.h"
#include "types/NiFloatInterpolator.h"
#include "types/NiColorInterpolator.h"
#include "types/NiRTTI.h"
#include "types/NiColorData.h"
#include "types/NiColorKey.h"

// @f4 0x14039a040  shared/tesforms/world/TESImageSpaceModifier.cpp:231
extern "C" {
extern void* TESImageSpaceModifier_pGetHit;
extern void* TESImageSpaceModifier_pConcussion;
extern void* TESImageSpaceModifier_pExplosionInFace;
extern void* ImageSpaceManager_pInstance;
extern unsigned char ImageSpaceManager_kInitBaseData;

void ImageSpaceManager_SetOverrideBaseData(void* owner, void* value);
void ImageSpaceManager_SetBaseData(void* owner, void* value);

void TESImageSpaceModifier_ClearCachedModifiers()
{
    TESImageSpaceModifier_pGetHit = nullptr;
    TESImageSpaceModifier_pConcussion = nullptr;
    TESImageSpaceModifier_pExplosionInFace = nullptr;
    ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager_pInstance, nullptr);
    ImageSpaceManager_SetBaseData(ImageSpaceManager_pInstance, &ImageSpaceManager_kInitBaseData);
}
}

// @f4 0x14039a210  shared/tesforms/world/TESImageSpaceModifier.cpp:130
namespace ns_TESImageSpaceModifier_dtor {

template <class T> struct InterpolatorRef {
  T *object;
  void release() {
    if (object)
      object->DecRefCount();
  }
};
struct TESImageSpaceModifier;
extern void TESForm_dtor(TESImageSpaceModifier *);

struct FormHeader {
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESImageSpaceModifier {
  virtual ~TESImageSpaceModifier();
  virtual unsigned GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void CopyComponent(void *, void *);
  virtual void CopyComponent(void *);
  virtual void InitializeData();
  virtual void ClearData();
  FormHeader form;
  struct ModifierData {
    bool animatable;
    float duration;
    unsigned keySize[21][2];
    unsigned tintColorKeySize;
    unsigned blurKeySize;
    unsigned doubleKeySize;
    unsigned radialBlurStrengthKeySize;
    unsigned radialBlurRampupKeySize;
    unsigned radialBlurStartKeySize;
    bool useTargetForRadialBlur;
    float radialBlurCenter[2];
    unsigned depthOfFieldStrengthKeySize;
    unsigned depthOfFieldDistanceKeySize;
    unsigned depthOfFieldRangeKeySize;
    bool useTargetForDepthOfField;
    signed char depthOfFieldMode;
    unsigned radialBlurRampDownKeySize;
    unsigned radialBlurDownStartKeySize;
    unsigned fadeColorKeySize;
    unsigned motionBlurStrengthKeySize;
    unsigned depthOfFieldVignetteRadiusKeySize;
    unsigned depthOfFieldVignetteStrengthKeySize;
  } data;
  InterpolatorRef<NiFloatInterpolator> interpolator[42];
  InterpolatorRef<NiFloatInterpolator> blurInterpolator;
  InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
  InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
  InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
  InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
  InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
  InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
  void *animationData;
};
struct MemoryManager {
  void UpdateInitState(unsigned *state);
  void Deallocate(void *memory, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static inline void freeMemory(void *memory) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

extern void TESImageSpaceModifier_ClearData(TESImageSpaceModifier *);

// src: RTTI and the form's deleting destructor
TESImageSpaceModifier::~TESImageSpaceModifier() {
  TESImageSpaceModifier_ClearData(this);
  if (animationData) {
    freeMemory(animationData);
    animationData = 0;
  }
  motionBlurStrengthInterpolator.release();
  depthOfFieldVignetteStrengthInterpolator.release();
  depthOfFieldVignetteRadiusInterpolator.release();
  depthOfFieldRangeInterpolator.release();
  depthOfFieldDistanceInterpolator.release();
  depthOfFieldStrengthInterpolator.release();
  radialBlurDownStartInterpolator.release();
  radialBlurRampDownInterpolator.release();
  radialBlurStartInterpolator.release();
  radialBlurRampupInterpolator.release();
  radialBlurStrengthInterpolator.release();
  fadeColorInterpolator.release();
  tintColorInterpolator.release();
  doubleInterpolator.release();
  blurInterpolator.release();
  InterpolatorRef<NiFloatInterpolator> *end = interpolator + 42;
  for (int i = 41; i >= 0; --i)
    (--end)->release();
  TESForm_dtor(this);
}
}   // namespace ns_TESImageSpaceModifier_dtor

// @f4 0x14039abc0  shared/tesforms/world/TESImageSpaceModifier.cpp:508
// Reasoned: whether the limit (0x24) is active (0x20) and the value exceeds it.
struct TESImageSpaceModifier_IsExpired_Limit
{
    bool TESImageSpaceModifier_IsExpired(float value) const;

    uint8_t unk00[0x20];
    bool    active; // 0x20
    uint8_t unk21[3];
    float   limit;  // 0x24
};

bool TESImageSpaceModifier_IsExpired_Limit::TESImageSpaceModifier_IsExpired(float value) const
{
    return active ? value > limit : false;
}

// @f4 0x14039b240  shared/tesforms/world/TESImageSpaceModifier.cpp:168
struct Float2
{
    float x;
    float y;
};

struct Self
{
    uint8_t pad00[0x20];
    uint8_t b20;
    uint8_t pad21[3];
    float f24;
    uint8_t pad28[0xc0];
    uint8_t bE8;
    uint8_t padE9[3];
    Float2 pair;
    uint8_t padF4[0xc];
    uint8_t b100;
    uint8_t b101;
    uint16_t pad102;
};

// addr: 0x14039b240
// src: reasoned; clears the state block and writes the default fields.
void TESImageSpaceModifier_InitializeData(Self* self)
{
    memset(&self->b20, 0, 0xfc);
    Float2 half;
    half.x = 0.5f;
    half.y = 0.5f;
    self->b20 = 0;
    self->f24 = 1.0f;
    self->bE8 = 0;
    self->b100 = 0;
    self->b101 = 0;
    self->pair = half;
}

// @f4 0x14039b2b0  shared/tesforms/world/TESImageSpaceModifier.cpp:193
namespace ns_TESImageSpaceModifier_ClearData {

template<class T> struct InterpolatorRef {
    T* object;
    void reset() {
        T* old = object;
        if (old) {
            object = 0;
            old->DecRefCount();
        }
    }
};
struct ImageModifierFormBase {
    virtual ~ImageModifierFormBase();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void InitializeData();
    virtual void ClearData();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TESImageSpaceModifier : ImageModifierFormBase {
    struct ModifierData {
        bool          animatable;
        float         duration;
        unsigned keySize[21][2];
        unsigned tintColorKeySize;
        unsigned blurKeySize;
        unsigned doubleKeySize;
        unsigned radialBlurStrengthKeySize;
        unsigned radialBlurRampupKeySize;
        unsigned radialBlurStartKeySize;
        bool          useTargetForRadialBlur;
        float         radialBlurCenter[2];
        unsigned depthOfFieldStrengthKeySize;
        unsigned depthOfFieldDistanceKeySize;
        unsigned depthOfFieldRangeKeySize;
        bool          useTargetForDepthOfField;
        signed char   depthOfFieldMode;
        unsigned radialBlurRampDownKeySize;
        unsigned radialBlurDownStartKeySize;
        unsigned fadeColorKeySize;
        unsigned motionBlurStrengthKeySize;
        unsigned depthOfFieldVignetteRadiusKeySize;
        unsigned depthOfFieldVignetteStrengthKeySize;
    } data;
    InterpolatorRef<NiFloatInterpolator> interpolator[21][2];
    InterpolatorRef<NiFloatInterpolator> blurInterpolator;
    InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
    InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
    InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
    virtual void ClearData();
};
extern void TESForm_ClearData(ImageModifierFormBase*);

// src: RTTI TESImageSpaceModifier and TESForm virtual slot 8
void TESImageSpaceModifier::ClearData() {
    for (unsigned i = 0; i < 21; ++i) {
        for (unsigned j = 0; j < 2; ++j) interpolator[i][j].reset();
    }
    tintColorInterpolator.reset();
    fadeColorInterpolator.reset();
    blurInterpolator.reset();
    doubleInterpolator.reset();
    radialBlurStrengthInterpolator.reset();
    radialBlurRampupInterpolator.reset();
    radialBlurStartInterpolator.reset();
    radialBlurRampDownInterpolator.reset();
    radialBlurDownStartInterpolator.reset();
    depthOfFieldStrengthInterpolator.reset();
    depthOfFieldDistanceInterpolator.reset();
    depthOfFieldRangeInterpolator.reset();
    depthOfFieldVignetteRadiusInterpolator.reset();
    depthOfFieldVignetteStrengthInterpolator.reset();
    motionBlurStrengthInterpolator.reset();
    TESForm_ClearData(this);
}
}   // namespace ns_TESImageSpaceModifier_ClearData

// @f4 0x14039b510  shared/tesforms/world/TESImageSpaceModifier.cpp:137
struct ObjectSlots
{
    void* vtable;
    void* owner;
    void* parent;
    void* context;
    void* allocator;
    void* slots[21];
    void* firstObject;
    void* lastObject;
    void* currentObject;
    void* source;
    uint32_t state;
    Vector3 origin;
    uint32_t flags;
    uint32_t count;
    void* activeObject;
    Vector3 direction;
};

void TESImageSpaceModifier_SetupDefaultInterpolators(ObjectSlots* object)
{
    for (size_t index = 0; index < sizeof(object->slots) / sizeof(object->slots[0]); ++index)
    {
        object->slots[index] = 0;
    }
    object->firstObject = 0;
    object->activeObject = 0;
    object->lastObject = 0;
    object->currentObject = 0;
    object->count = 0;
    object->origin.x = 0.0f;
    object->origin.y = 0.0f;
    object->origin.z = 0.0f;
    object->direction.y = 0.0f;
    object->direction.z = 0.0f;
    object->direction.x = 0.0f;
}

// @f4 0x14039b5b0  shared/tesforms/world/TESImageSpaceModifier.cpp:762
// src: reasoned — invokes the virtual initialization hook and marks the object
// ready.
void InitializeAndMarkObjectReady(void *object) {
  typedef void (*Initialize)(void *);
  Initialize *methods = *static_cast<Initialize **>(object);
  methods[7](object);
  *(static_cast<uint8_t *>(object) + 0x20) = 1;
}

// @f4 0x14039b5d0  shared/tesforms/world/TESImageSpaceModifier.cpp:62
namespace ns_TESImageSpaceModifier_GetConcussion {
extern bool TESImageSpaceModifier_bAllowGetHit;
extern void* TESImageSpaceModifier_pConcussion;
extern void* ConcussionEffect_pForm;

void* TESImageSpaceModifier_GetConcussion()
{
    if (TESImageSpaceModifier_bAllowGetHit)
    {
        void* value = TESImageSpaceModifier_pConcussion;
        if (value == 0)
        {
            value = ConcussionEffect_pForm;
            TESImageSpaceModifier_pConcussion = value;
        }
        return value;
    }

    TESImageSpaceModifier_pConcussion = 0;
    return 0;
}
}   // namespace ns_TESImageSpaceModifier_GetConcussion

// @f4 0x14039b610  shared/tesforms/world/TESImageSpaceModifier.cpp:83
extern "C" {
    extern void* TESImageSpaceModifier_pPowerArmorHudRain;
    extern void* PowerArmorHudRainEffect_pForm;
}

void* TESImageSpaceModifier_GetPowerArmorHudRain()
{
    void* result = TESImageSpaceModifier_pPowerArmorHudRain;

    if (result == nullptr)
    {
        result = PowerArmorHudRainEffect_pForm;
    }

    TESImageSpaceModifier_pPowerArmorHudRain = result;
    return result;
}

// @f4 0x14039b630  shared/tesforms/world/TESImageSpaceModifier.cpp:768
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint8_t bShouldUseDialogueImageSpace_uValue_str;
extern uint64_t TESImageSpaceModifier_pDialogueIMod;
extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESImageSpaceModifier_GetDialogueIMod()
{
    const uint8_t value1 = bShouldUseDialogueImageSpace_uValue_str;
    const uint64_t value2 = TESImageSpaceModifier_pDialogueIMod;
    if (value1 == 0) {
        return value2;
    }
    if (value2 != 0) {
        return value2;
    }
    const uint64_t callResult1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xb48);
    const uint64_t callResult2 = RTDynamicCast(value4, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESImageSpaceModifier_RTTI_Type_Descriptor), 0);
    TESImageSpaceModifier_pDialogueIMod = callResult2;
    return callResult2;
}

// @f4 0x14039b690  shared/tesforms/world/TESImageSpaceModifier.cpp:790
extern "C" void* InterfaceStrings_QPowerArmorModMenu(void* self);
extern "C" bool operator_eq_char_BSFixedString(void* self, void* arg);
extern "C" void* InspectImageSpace_DO_pForm;
extern "C" void* InspectImageSpacePowerArmor_DO_pForm;

extern "C" void* TESImageSpaceModifier_GetInspectIMod(void* self)
{
    void* r = InterfaceStrings_QPowerArmorModMenu(self);
    bool b = operator_eq_char_BSFixedString(self, r);
    void* result = InspectImageSpace_DO_pForm;
    if (b) {
        result = InspectImageSpacePowerArmor_DO_pForm;
    }
    return result;
}

// @f4 0x14039bb40  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_ctor {
class TESImageSpaceModifier;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(93, this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_ctor

// @f4 0x14039bbf0  gamebryo/corelibs/nianimation/NiColorData.inl:17
namespace ns_NiColorData_ctor {
struct Base_NiObject_ctor
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_NiObject_ctor() throw();
};
struct NiColorData : Base_NiObject_ctor
{
    unsigned int count;
    NiColorKey* keys;
    int type;
    unsigned char typeByte;
    NiColorData() throw();
};
// src: RTTI vtable.
NiColorData::NiColorData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace ns_NiColorData_ctor

// @f4 0x14039bc40  gamebryo/corelibs/nianimation/NiFloatData.inl:17
extern void* NiFloatData_vftable[];
struct BaseData {
 void* vtable; long references;
 void NiObject_ctor();
};
struct Data : BaseData {
 int count; void* keys; int type; unsigned char typeByte;
 Data* NiFloatData_ctor();
};
// Initializes the base and clears the key-data fields.
Data* Data::NiFloatData_ctor() {
 NiObject_ctor(); vtable=NiFloatData_vftable;
 count=0; keys=0; type=0; typeByte=0; return this;
}

// @f4 0x14039bcb0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_dtor {
class TESImageSpaceModifier;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(93);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_dtor

// @f4 0x14039bda0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiColorInterpolator_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiColorInterpolator_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiColorInterpolator_operator_assign

// @f4 0x14039bde0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiFloatInterpolator_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiFloatInterpolator_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiFloatInterpolator_operator_assign

// @f4 0x14039be50  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_NiColorInterpolator_operator_cast_NiColorInterpolator {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiColorInterpolator_operator_cast_NiColorInterpolator(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiColorInterpolator_operator_cast_NiColorInterpolator

// @f4 0x14039be60  gamebryo/corelibs/nimain/nismartpointer.h:125
namespace ns_NiPointer_NiFloatInterpolator_operator_cast_NiFloatInterpolator {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiFloatInterpolator_operator_cast_NiFloatInterpolator(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiFloatInterpolator_operator_cast_NiFloatInterpolator

// @f4 0x14039be70  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_NiColorInterpolator_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiColorInterpolator_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiColorInterpolator_operator_arrow

// @f4 0x14039be80  gamebryo/corelibs/nimain/nismartpointer.h:137
namespace ns_NiPointer_NiFloatInterpolator_operator_arrow {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_NiFloatInterpolator_operator_arrow(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_NiFloatInterpolator_operator_arrow

// @f4 0x14039be90
namespace ns_NiLinColorKey_vector_deleting_dtor {
struct MemoryManager;
struct Element;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, 0);
}

void* NiLinColorKey_vector_deleting_dtor(Element* object, uint8_t deleteFlags)
{
    if (deleteFlags & 2)
    {
        uint32_t* arrayHeader = reinterpret_cast<uint32_t*>(object) - 1;
        if (deleteFlags & 1)
        {
            ReleaseAllocation(arrayHeader);
        }
        return arrayHeader;
    }
    if (deleteFlags & 1)
    {
        ReleaseAllocation(object);
    }
    return object;
}
}   // namespace ns_NiLinColorKey_vector_deleting_dtor

// @f4 0x14039bf20
namespace ns_NiLinFloatKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinFloatKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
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
}   // namespace ns_NiLinFloatKey_vector_deleting_dtor

// @f4 0x14039bfb0
namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_scalar_deleting_dtor {
struct MemoryManager;
struct ImageSpaceModifierFactory
{
    const void* vtable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* ConcreteFormFactory_TESImageSpaceModifier_93_vftable[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ImageSpaceModifierFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceModifierFactory* ConcreteFormFactory_TESImageSpaceModifier_93_scalar_deleting_dtor(ImageSpaceModifierFactory* factory, uint32_t flags)
{
    const uint8_t imageSpaceModifierType = 0x5d;
    factory->vtable = ConcreteFormFactory_TESImageSpaceModifier_93_vftable;
    IFormFactory_UnregisterFormFactory(imageSpaceModifierType);
    IFormFactory_dtor(factory);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_scalar_deleting_dtor

// @f4 0x14039c020
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_TESImageSpaceModifier {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESImageSpaceModifier;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESImageSpaceModifier, 93>* ConcreteObjectFormFactory_scalar_deleting_dtor_TESImageSpaceModifier(ConcreteFormFactory<TESImageSpaceModifier, 93>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_TESImageSpaceModifier
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14039c090
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiColorData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiColorData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiColorData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14039c0f0
namespace ns_NiFloatData_scalar_deleting_dtor {
struct NiFloatData;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiFloatData_dtor(NiFloatData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeFloatDataMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

NiFloatData* NiFloatData_scalar_deleting_dtor(NiFloatData* data, uint32_t deleteFlags)
{
    NiFloatData_dtor(data);
    if (deleteFlags & 1)
        FreeFloatDataMemory(data);

    return data;
}
}   // namespace ns_NiFloatData_scalar_deleting_dtor

// @f4 0x14039c150
namespace ns_TESImageSpaceModifier_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESImageSpaceModifier_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESImageSpaceModifier_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESImageSpaceModifier_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESImageSpaceModifier_scalar_deleting_dtor

// @f4 0x14039c1d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_Create {
class MemoryManager;
class TESImageSpaceModifier;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESImageSpaceModifier* TESImageSpaceModifier_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESImageSpaceModifier* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESImageSpaceModifier* ConcreteFormFactory<TESImageSpaceModifier, static_cast<ENUM_FORM_ID>(93)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x2f8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESImageSpaceModifier_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_Create

// @f4 0x14039c230  shared/tesforms/world/TESImageSpaceModifier.h:355
extern "C" {
    extern uint64_t str_empty;
}

struct TargetStruct {
    uint8_t unk00[0x2e8];
    uint64_t unk2e8;
};

uint64_t TESImageSpaceModifier_GetFormEditorID(TargetStruct* self) {
    uint64_t rdx = self->unk2e8;
    uint64_t rax = (uint64_t)&str_empty;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}

// @f4 0x14039c250  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceModifierFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5d);
}

// @f4 0x14039c260  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESImageSpaceModifier_93_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpaceModifier_93_GetFormName

// @f4 0x14039c270  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_TESImageSpaceModifier {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceModifierFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_TESImageSpaceModifier

// @f4 0x14039c280  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_GetObjectName

// @f4 0x14039c290  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpaceModifier factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceModifierFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3c);
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_GetObjectType

// @f4 0x14039c2a0  gamebryo/corelibs/nianimation/NiColorData.h:32
extern const NiRTTI NiColorData_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorData::GetRTTI() const
{
    return &NiColorData_ms_RTTI;
}

// @f4 0x14039c2b0  gamebryo/corelibs/nianimation/NiFloatData.h:35
namespace ns_NiFloatData_GetRTTI {
class NiRTTI;
extern const NiRTTI NiFloatData_ms_RTTI;

class NiFloatData {
public:
    virtual const NiRTTI* NiFloatData_GetRTTI() const;
};

const NiRTTI* NiFloatData::NiFloatData_GetRTTI() const
{
    return &NiFloatData_ms_RTTI;
}
}   // namespace ns_NiFloatData_GetRTTI

// @f4 0x14039c2c0  gamebryo/corelibs/nianimation/NiFloatKey.inl:39
struct Self14039c2c0 {
    int f000;
    float value;
};

// src: reasoned - field accessor at offset 0x4
float NiFloatKey_GetValue(Self14039c2c0* self)
{
    return self->value;
}

// @f4 0x14039c2d0  bsshader/ImageSpaceManager.h:550
namespace ns_ImageSpaceManager_QInitBaseData {
// src: reasoned name

extern unsigned char ImageSpaceManager_kInitBaseData[];

void* ImageSpaceManager_QInitBaseData()
{
    return ImageSpaceManager_kInitBaseData;
}
}   // namespace ns_ImageSpaceManager_QInitBaseData

// @f4 0x14039c2e0  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_NiColorInterpolator_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c2e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c2e0 {
    uint64_t unk00;  // 00

    void NiPointer_NiColorInterpolator_Release(Inner_14039c2e0* a_object);
};

void Object_14039c2e0::NiPointer_NiColorInterpolator_Release(Inner_14039c2e0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}

// @f4 0x14039c300  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_NiFloatInterpolator_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_14039c300 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_14039c300 {
    uint64_t unk00;  // 00

    void NiPointer_NiFloatInterpolator_Release(Inner_14039c300* a_object);
};

void Object_14039c300::NiPointer_NiFloatInterpolator_Release(Inner_14039c300* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}

// @f4 0x14039c320  shared/tesforms/world/TESImageSpaceModifier.h:352
namespace ns_TESImageSpaceModifier_SetFormEditorID {
// Sets an image space modifier's editor ID: the string takes a copy of the text (its length measured).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h and BSStringT.h.
template <class CharT>
class BSStringT
{
public:
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const CharT* string, uint32_t length);   // copies the text; a length of 0 measures it

    CharT* _data;
    uint16_t _size;
    uint16_t _capacity;
};

// src: RTTI (TESImageSpaceModifier)
class TESImageSpaceModifier
{
public:
    virtual ~TESImageSpaceModifier();
    bool TESImageSpaceModifier_SetFormEditorID(const char* editorID);   // SetFormEditorID (src: CommonLibF4 TESForms.h, slot 0x3B)

    unsigned char unknown008[0x2E0];
    BSStringT<char> formEditorID;
};

bool TESImageSpaceModifier::TESImageSpaceModifier_SetFormEditorID(const char* apEditorID)
{
    formEditorID.BSStringT_char_1_DynamicMemoryManagementPol_Set(apEditorID, 0);
    return true;
}
}   // namespace ns_TESImageSpaceModifier_SetFormEditorID

// @f4 0x1429cb380  shared/tesforms/world/TESImageSpaceModifier.cpp:104
void TESImageSpaceModifier_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_TESImageSpaceModifier_sDefault();
extern uint64_t TESImageSpaceModifier_sDefault;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TESImageSpaceModifier_sDefault() {
    TESImageSpaceModifier_ctor(&TESImageSpaceModifier_sDefault);
    atexit_atonexit(atexit_TESImageSpaceModifier_sDefault);
}

// @f4 0x1429cb3a0  shared/tesforms/world/TESImageSpaceModifier.cpp:49
namespace ns_init_ConcussionEffect {
extern unsigned char ConcussionEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ConcussionEffect();

void init_ConcussionEffect()
{
    BGSDefaultObject_ctor(ConcussionEffect, "ImagespaceConcussion_DO", 0x5d, "The concussion effect used for crippled perception condition.");
    atexit_atonexit(atexit_ConcussionEffect);
}
}   // namespace ns_init_ConcussionEffect

// @f4 0x1429cb3e0  shared/tesforms/world/TESImageSpaceModifier.cpp:785
namespace ns_init_InspectImageSpacePowerArmor_DO {
extern unsigned char InspectImageSpacePowerArmor_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_InspectImageSpacePowerArmor_DO();

void init_InspectImageSpacePowerArmor_DO()
{
    BGSDefaultObject_ctor(InspectImageSpacePowerArmor_DO, "InspectImageSpacePowerArmor_DO", 0x5d, "Imagespace to use for the inspect menu in power armor mode.");
    atexit_atonexit(atexit_InspectImageSpacePowerArmor_DO);
}
}   // namespace ns_init_InspectImageSpacePowerArmor_DO

// @f4 0x1429cb420  shared/tesforms/world/TESImageSpaceModifier.cpp:784
namespace ns_init_InspectImageSpace_DO {
extern unsigned char InspectImageSpace_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_InspectImageSpace_DO();

void init_InspectImageSpace_DO()
{
    BGSDefaultObject_ctor(InspectImageSpace_DO, "InspectImageSpace_DO", 0x5d, "Imagespace to use for the inspect menu.");
    atexit_atonexit(atexit_InspectImageSpace_DO);
}
}   // namespace ns_init_InspectImageSpace_DO

// @f4 0x1429cb460  shared/tesforms/world/TESImageSpaceModifier.cpp:55
extern unsigned char PowerArmorHudRainEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmorHudRainEffect();

void init_PowerArmorHudRainEffect()
{
    BGSDefaultObject_ctor(PowerArmorHudRainEffect, "IMod_PowerArmorHudRain_DO", 0x5d, "Holds vignette blur data for the power armor HUD when in rain.");
    atexit_atonexit(atexit_PowerArmorHudRainEffect);
}

// @f4 0x1429cb500  shared/tesforms/world/TESImageSpaceModifier.cpp:46
namespace ns_init_sImageSpaceModFactory {
extern void* sImageSpaceModFactory;
extern void* ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sImageSpaceModFactory();
int atexit_atonexit(void (*apFunc)());

void init_sImageSpaceModFactory()
{
	IFormFactory_RegisterFormFactory(0x5d, &sImageSpaceModFactory);
	sImageSpaceModFactory = ConcreteObjectFormFactory_TESImageSpaceModifier_93_60_6_vftable;
	atexit_atonexit(atexit_sImageSpaceModFactory);
}
}   // namespace ns_init_sImageSpaceModFactory

// @f4 0x142b688a0
namespace ns_atexit_TESImageSpaceModifier_sDefault {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESImageSpaceModifier_sDefault;
void TESImageSpaceModifier_dtor(void *object);

void atexit_TESImageSpaceModifier_sDefault() { TESImageSpaceModifier_dtor(&TESImageSpaceModifier_sDefault); }
}   // namespace ns_atexit_TESImageSpaceModifier_sDefault

// @f4 0x142b688b0
namespace ns_atexit_ConcussionEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConcussionEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_ConcussionEffect() { BGSDefaultObject_dtor(&ConcussionEffect); }
}   // namespace ns_atexit_ConcussionEffect

// @f4 0x142b688c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectImageSpacePowerArmor_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_InspectImageSpacePowerArmor_DO() { BGSDefaultObject_dtor(&InspectImageSpacePowerArmor_DO); }

// @f4 0x142b688d0
namespace ns_atexit_InspectImageSpace_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InspectImageSpace_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_InspectImageSpace_DO() { BGSDefaultObject_dtor(&InspectImageSpace_DO); }
}   // namespace ns_atexit_InspectImageSpace_DO

// @f4 0x142b688e0
namespace ns_atexit_PowerArmorHudRainEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorHudRainEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmorHudRainEffect() { BGSDefaultObject_dtor(&PowerArmorHudRainEffect); }
}   // namespace ns_atexit_PowerArmorHudRainEffect

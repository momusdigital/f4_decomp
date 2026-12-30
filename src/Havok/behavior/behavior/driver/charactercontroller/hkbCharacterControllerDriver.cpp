// Functions of Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x14198bf70  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:32
namespace ns_hkbCharacterControllerDriver_ctor {
class hkbCharacterController;
template <class T> struct hkRefPtr { T* ptr; hkRefPtr() : ptr(0) {} };
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
    hkbCharacterControllerDriver();
    virtual ~hkbCharacterControllerDriver();
    hkRefPtr<hkbCharacterController> m_controller;
    hkVector4f m_expectedPosition;
    hkVector4f m_horizontalDisplacement;
    float m_verticalDisplacement;
    bool m_isSupported;
    hkVector4f m_supportingNormal;
    hkVector4f m_storedPosition;
    hkVector4f m_storedLinearVelocity;
    bool m_isEnabled;
};

// src: PC_PDB_2019 0x14198bf70
hkbCharacterControllerDriver::hkbCharacterControllerDriver()
    : m_expectedPosition(g_vectorfConstants_2_m128_f32_0), m_horizontalDisplacement(g_vectorfConstants_2_m128_f32_0),
      m_verticalDisplacement(0.0f), m_isSupported(true), m_supportingNormal(g_vectorfConstants_2_m128_f32_0),
      m_storedPosition(g_vectorfConstants_2_m128_f32_0), m_storedLinearVelocity(g_vectorfConstants_2_m128_f32_0), m_isEnabled(true)
{}
}   // namespace ns_hkbCharacterControllerDriver_ctor

// @f4 0x14198bfe0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:36
namespace ns_hkbCharacterControllerDriver_dtor {
struct hkbCharacterControllerDriver;

class hkbCharacterController;
struct hkbCharacterControllerDriver
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkbCharacterController* m_controller; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbCharacterControllerDriver_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbCharacterControllerDriver_dtor(hkbCharacterControllerDriver* apArg1)
{
    apArg1->m0 = hkbCharacterControllerDriver_vftable;
    if (apArg1->m_controller != 0)
    {
        HkRemoveReference(apArg1->m_controller);
    }
    apArg1->m_controller = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCharacterControllerDriver_dtor

// @f4 0x14198c2d0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:147
namespace ns_hkbCharacterControllerDriver_postPhysics {
class hkbFootIkDriver {
public:
  float getWorldFromModelFeedback() const;
};

class hkbCharacterController : public hkReferencedObject {
public:
  virtual void applyVelocityModifiers();
  virtual void integrate();
  virtual void isIntegratedWithPhysics();
  virtual void getPosition(hkVector4f &positionOut) const;
  virtual void setPosition();
  virtual void getLinearVelocity(hkVector4f &linearVelocityOut) const;
  virtual bool checkSupport(const hkVector4f &down, float timestep, hkVector4f &supportingNormalOut);
};

class hkbPhysicsInterface;
struct hkbCharacterControllerControlData;

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  char *accessData(int id) const {
    return reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
  }
};

struct hkbCharacter {
  char pad[0x58];
  hkbFootIkDriver *m_footIkDriver;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const;
  const hkVector4f &getWorldUpWS() const;
  void unmarkPhysicsForWrite() const;
};

extern void hkbContext_markPhysicsForWrite(const hkbContext *self);

struct hkbCharacterControllerDriverUtils {
  static void updateWorldFromModelPosition(const hkVector4f &worldUp,
                                           const hkVector4f &actualCharacterControllerPosition,
                                           const hkVector4f &expectedCharacterControllerPosition,
                                           const hkbCharacterControllerControlData &controlData,
                                           float verticalDisplacement,
                                           hkVector4f &horizontalDisplacementInOut,
                                           hkVector4f &worldFromModelPositionInOut);
};

class hkbCharacterControllerDriver {
public:
  char pad0[0x10];
  hkRefPtr<hkbCharacterController> m_controller;
  hkVector4f m_expectedPosition;
  hkVector4f m_horizontalDisplacement;
  float m_verticalDisplacement;
  hkBool m_isSupported;
  hkVector4f m_supportingNormal;
  hkVector4f m_storedPosition;
  hkVector4f m_storedLinearVelocity;
  hkBool m_isEnabled;

  void postPhysics(float timestep, const hkbContext &context, hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x14198c2d0
void hkbCharacterControllerDriver::postPhysics(float timestep, const hkbContext &context,
                                               hkbGeneratorOutput &inOut) {
  if (!context.getPhysicsInterface() || !m_controller ||
      !inOut.hasTrack(12)) {
    return;
  }
  const hkbCharacterControllerControlData &controlData =
      *reinterpret_cast<const hkbCharacterControllerControlData *>(inOut.accessData(12));
  hkbContext_markPhysicsForWrite(&context);
  const hkVector4f &worldUp = context.getWorldUpWS();
  const hkbFootIkDriver *footIk = context.m_character->m_footIkDriver;
  float feedback = footIk ? footIk->getWorldFromModelFeedback() : 0.0f;
  m_verticalDisplacement += feedback;
  hkVector4f position;
  m_controller->getPosition(position);
  hkVector4f &worldFromModel = *reinterpret_cast<hkVector4f *>(inOut.accessData(0));
  hkbCharacterControllerDriverUtils::updateWorldFromModelPosition(
      worldUp, position, m_expectedPosition, controlData, m_verticalDisplacement,
      m_horizontalDisplacement, worldFromModel);
  hkVector4f down;
  down.setNeg<4>(worldUp);
  m_supportingNormal.setZero();
  m_isSupported = m_controller->checkSupport(down, timestep, m_supportingNormal);
  m_controller->getPosition(m_storedPosition);
  m_controller->getLinearVelocity(m_storedLinearVelocity);
  context.unmarkPhysicsForWrite();
}
}   // namespace ns_hkbCharacterControllerDriver_postPhysics

// @f4 0x14198c450  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:190
namespace ns_hkbCharacterControllerDriver_isIntegratedWithPhysics {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbCharacterController
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void applyVelocityModifiers();
    virtual void integrate();
    virtual bool isIntegratedWithPhysics();
};

struct hkbCharacterControllerDriver
{
    uint8_t unknown000[0x10];
    hkbCharacterController* controller;
    bool isIntegratedWithPhysics() const;
};

bool hkbCharacterControllerDriver::isIntegratedWithPhysics() const
{
    hkbCharacterController* controller = this->controller;
    if (controller != NULL && controller->isIntegratedWithPhysics())
        return true;
    return false;
}
}   // namespace ns_hkbCharacterControllerDriver_isIntegratedWithPhysics

// @f4 0x14198c4a0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:200
namespace ns_hkbCharacterControllerDriver_getLinearVelocity {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkbCharacterController;
struct hkbCharacterControllerDriver
{
    uint8_t unknown000[0x10];
    hkbCharacterController* m_controller_m_pntr;
    uint8_t unknown018[0x58];
    hkVector4f unknown070;
    hkVector4f const& getLinearVelocity() const;
};

extern hkVector4f g_vectorfConstants_2_m128_f32_0;

hkVector4f const& hkbCharacterControllerDriver::getLinearVelocity() const
{
    if (m_controller_m_pntr != nullptr)
        return unknown070;
    return g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_hkbCharacterControllerDriver_getLinearVelocity

// @f4 0x14198c4c0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:205
namespace ns_hkbCharacterControllerDriver_isSupported {
struct hkbCharacterControllerDriver;

struct hkbCharacterControllerDriver
{
    uint8_t pad0[0x44];
    unsigned char m_isSupported; // +0x44
    bool isSupported();
};


bool hkbCharacterControllerDriver::isSupported()
{
    return (m_isSupported != 0);
}
}   // namespace ns_hkbCharacterControllerDriver_isSupported

// @f4 0x14198c4d0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:210
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hkbCharacterControllerDriver_getSupportingNormal(Word50Holder* object)
{
    return &object->unk50;
}

// @f4 0x14198c4e0  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:215
namespace ns_hkbCharacterControllerDriver_reset {
class hkbCharacterController;
struct hkbCharacterControllerDriver
{
    uint8_t pad0[0x10];
    hkbCharacterController* m_controller;
    uint8_t pad18[0x8];
    __m128 m_expectedPosition;
    __m128 m_horizontalDisplacement;
    float m_verticalDisplacement;
    unsigned char m_isSupported;
    int8_t pad45[0xb];
    __m128 m_supportingNormal;
    __m128 m_storedPosition;
    __m128 m_storedLinearVelocity;
    unsigned char m_isEnabled;
    void hkbCharacterControllerDriver_reset();
};


static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* __restrict o;
    o = (HkReferencedObject*)p;
    if ((0xffff & (o->m8 >> 16)) != 0)
    {
        long* word;
        long oldVal, newVal;
        word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 4294901760) | (0xffff & (oldVal - 1));
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if (0 == (0xffff & newVal))
        {
            o->vf3();
        }
    }
}

void hkbCharacterControllerDriver::hkbCharacterControllerDriver_reset()
{
    if (this->m_controller != 0)
    {
        HkRemoveReference((this->m_controller));
    }
    this->m_controller = 0;
    this->m_verticalDisplacement = 0;
    (&this->m_expectedPosition)[0] = _mm_setzero_ps();
    this->m_horizontalDisplacement = _mm_setzero_ps();
    this->m_isSupported = 1;
}
}   // namespace ns_hkbCharacterControllerDriver_reset

// @f4 0x14198c580  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.cpp:54
namespace ns_hkbCharacterControllerDriver_createController {
struct hkbCharacterControllerSetup { char pad[0x20]; void *m_marker; };
struct hkbCharacterControllerInstanceSetup {
    const class hkbContext *m_context;
    const hkQsTransformf *m_initialTransform;
    const hkVector4f *m_worldUp;
};
class hkbCharacterController : public hkReferencedObject {};
class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void createRagdollInterface();
    virtual hkbCharacterController *createCharacterController(const hkbCharacterControllerSetup &setup, const hkbCharacterControllerInstanceSetup &instanceSetup) const;
};
struct hkbCharacterDataX { char pad[0x10]; hkbCharacterControllerSetup m_controllerSetup; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
class hkbCharacter { public: char pad[0x78]; hkbCharacterSetupX *m_setup; };
class hkbContext {
public:
    hkbCharacter *m_character;
    const hkVector4f &getWorldUpWS() const;
};

class hkbCharacterControllerDriver {
public:
    char pad0[0x10];
    hkRefPtr<hkbCharacterController> m_controller;
    char pad1[0x40 - 0x18];
    float m_verticalDisplacement;
    hkBool m_isSupported;
    char pad2[0x50 - 0x45];
    hkVector4f m_supportingNormal;
    void createController(hkbPhysicsInterface *physicsInterface, const hkbContext &context, const hkQsTransformf &initialTransform);
};

// src: PC_PDB_2019 0x14198c580
void hkbCharacterControllerDriver::createController(hkbPhysicsInterface *physicsInterface, const hkbContext &context, const hkQsTransformf &initialTransform)
{
    m_isSupported = true;
    m_supportingNormal.setZero();
    hkbCharacter *character = context.m_character;
    if (character->m_setup && character->m_setup->m_data && character->m_setup->m_data->m_controllerSetup.m_marker && physicsInterface) {
        const hkVector4f &worldUp = context.getWorldUpWS();
        hkbCharacterControllerInstanceSetup instanceSetup;
        instanceSetup.m_initialTransform = &initialTransform;
        instanceSetup.m_context = &context;
        instanceSetup.m_worldUp = &worldUp;
        const hkbCharacterControllerSetup &controllerSetup = character->m_setup->m_data->m_controllerSetup;
        m_controller.setAndDontIncrementRefCount(physicsInterface->createCharacterController(controllerSetup, instanceSetup));
    }
}
}   // namespace ns_hkbCharacterControllerDriver_createController

// @f4 0x14198c6a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterController_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCharacterController_dtor

// @f4 0x14198c700  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterControllerDriver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14198c750  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbCharacterController_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14198c750
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterController_operator_assign

// @f4 0x14198c800
namespace ns_hkbCharacterControllerDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterControllerDriver_dtor(void* self);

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
    hkbCharacterControllerDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterControllerDriver_scalar_deleting_dtor

// @f4 0x14198c880  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbCharacterController_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x14198c880
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterController_setAndDontIncrementRefCount

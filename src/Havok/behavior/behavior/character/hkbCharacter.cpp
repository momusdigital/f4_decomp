// Functions of Havok/behavior/behavior/character/hkbCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbProjectData.h"
#include "fields/hkbCharacter.h"
#include "hkbContext.h"
#include "types/hkbAnimationBindingSet.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbDockingTarget.h"

// @f4 0x14187e160  Havok/behavior/behavior/character/hkbCharacter.cpp:141
struct Owner
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

struct Inner
{
    uint8_t unk00[0x40];
    void* unk40;
};

struct Deep
{
    uint8_t unk00[0xb0];
    void* unk_b0;
};

void hkStringPtr_ctor_2(void* result, void* source);
void hkStringPtr_ctor(void* result);

void* hkbCharacter_getName(Owner* self, void* result)
{
    if ((self->unk38 & ~1ull) != 0)
    {
        hkStringPtr_ctor_2(result, &self->unk38);
        return result;
    }

    void* inner = self->unk78;
    if (inner != 0)
    {
        Inner* innerObj = (Inner*)inner;
        void* deep = innerObj->unk40;
        if (deep != 0)
        {
            Deep* deepObj = (Deep*)deep;
            if (deepObj->unk_b0 != 0)
            {
                hkStringPtr_ctor_2(result, (uint8_t*)deepObj->unk_b0 + 0xa0);
                return result;
            }
        }
    }

    hkStringPtr_ctor(result);
    return result;
}

// @f4 0x14187e1e0  Havok/behavior/behavior/character/hkbCharacter.cpp:693
namespace ns_hkbCharacter_getSpatialQueryInterface {


class hkbPhysicsInterface;
class hkbWorld {
public:
    char m_reserved[0xf8];
    hkbPhysicsInterface* m_spatialQueryHolder;
};

class hkbCharacter {
public:
    char m_reserved[0x98];
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    char m_tail[0x70];

    hkbSpatialQueryInterface* getSpatialQueryInterface() const;
};

// src: PC_PDB_2019 0x14187e1e0
hkbSpatialQueryInterface* hkbCharacter::getSpatialQueryInterface() const
{
    hkbSpatialQueryInterface* iface = m_spatialQueryInterface;
    if (!iface && m_world) {
        void* holder = m_world->m_spatialQueryHolder;
        if (holder) {
            iface = (hkbSpatialQueryInterface*)((char*)holder + 0x10);
            return iface;
        }
        return (hkbSpatialQueryInterface*)holder;
    }
    return iface;
}
}   // namespace ns_hkbCharacter_getSpatialQueryInterface

// @f4 0x14187e220  Havok/behavior/behavior/character/hkbCharacter.cpp:118
class hkbWorld;

// src: PC_PDB_2019 (hkbCharacter; only the world pointer at 0xa0 is used here)
class hkbCharacter {
public:
    void setWorld(hkbWorld* world);

    uint8_t unk00[0xa0];
    hkbWorld* m_world;   // a0
};

// Sets the behavior world the character belongs to.
// src: PC_PDB_2019 0x14187e220
void hkbCharacter::setWorld(hkbWorld* world)
{
    m_world = world;
}

// @f4 0x14187e3d0  Havok/behavior/behavior/character/hkbCharacter.cpp:124
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbCharacter_getNearbyCharacters {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

struct TrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    int m_pad;
    unsigned char m_flags;
    char m_pad2[3];
};

class Tracks
{
public:
    int m_masterHeader;
    int m_masterHeader_m_numTracks;
    char m_pad[8];
    TrackHeader m_headers[1];
};

class hkbGeneratorOutput
{
public:
    Tracks* m_tracks;
    bool m_deleteTracks;

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_headers[0].m_dataOffset);
    }
};

class hkbCharacter : public hkReferencedObject
{
public:
    virtual void getNearbyRigidBodies();
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
};

// src: PC_PDB_2019 0x14187e3d0
void hkbCharacter::getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters)
{
    const hkVector4f& myPos = m_generatorOutput->getWorldFromModel().getTranslation();
    const int numNearby = m_nearbyCharacters.getSize();
    for (int i = 0; i < numNearby; ++i)
    {
        const hkVector4f& otherPos = m_nearbyCharacters[i]->m_generatorOutput->getWorldFromModel().getTranslation();
        const float dist = otherPos.distanceTo3(myPos);
        if (dist > maxDistance)
        {
            continue;
        }
        characters.pushBack(m_nearbyCharacters[i]);
    }
}
}   // namespace ns_hkbCharacter_getNearbyCharacters
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187e680  Havok/behavior/behavior/character/hkbCharacter.cpp:497
namespace ns_hkbCharacter_activate {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0) throw();
    ~hkbContext() throw();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const throw();
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

extern void hkStringPtr_ctor_char(void* self, const char* str) throw();

class hkStringPtr
{
public:
    __forceinline hkStringPtr() throw() { hkStringPtr_ctor_char(this, 0); }
private:
    const char* m_stringAndFlag;
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment() throw() : m_attachment(0), m_boneIndex(-1) {}

    hkStringPtr m_originalSkeletonName;
    char m_pad[8];
    hkMatrix4f m_boneFromAttachment;
    hkReferencedObject* m_attachment;
    hkStringPtr m_name;
    hkInt16 m_boneIndex;
};

class hkbCharacterData
{
public:
    int getNumBoneAttachments() const throw();
    void getBoneAttachment(int index, hkaBoneAttachment& attachmentOut) const throw();
};

class hkbCharacterSetup
{
public:
    char m_pad[0x40];
    hkbCharacterData* m_data;
};

class hkbBehaviorGraph
{
public:
    virtual void v00();
    virtual void v08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activateVirtual(const hkbContext& context);
    __forceinline void activate(const hkbContext& context) throw() { activateVirtual(context); }

    char m_pad[0x1aa - 8];
    hkBool m_isActive;
};

class hkbGeneratorOutput;
class hkbCharacter
{
public:
    void activate() throw();
    void allocateOutput() throw();

    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;

    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }
private:
    void activateInternal(const hkbContext* context) throw();
};

// src: PC_PDB_2019 0x14187e680
void hkbCharacter::activate() throw()
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        activateInternal(&context);
        m_behaviorGraph->activate(context);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }

    hkbCharacterData* characterData = m_setup->m_data;
    for (int i = 0; i < characterData->getNumBoneAttachments(); ++i)
    {
        hkaBoneAttachment* attachment = new hkaBoneAttachment();
        characterData->getBoneAttachment(i, *attachment);
        m_boneAttachments.pushBack(attachment);
    }

    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace ns_hkbCharacter_activate

// @f4 0x14187e9c0  Havok/behavior/behavior/character/hkbCharacter.cpp:566
namespace ns_hkbCharacter_deactivate {
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbCharacter {
public:
    void deactivate(bool cleanupOutput);
private:
    void deactivateInternal(hkbContext const *);
};
class hkbCharacterControllerDriver {
public:
    void reset();
};
class hkbFootIkDriver {
public:
    void reset();
};
class hkbHandIkDriver {
public:
    void reset();
};
class hkbRagdollDriver {
public:
    void reset();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkMemoryRouter_easyFree(uint8_t *, uint8_t *);
void hkReferencedObject_removeReferences(uint8_t * *, int, int);

uint8_t hkbContext_ctor_hkbCharacter(uint8_t *, uint8_t *, uint8_t *, uint8_t *);
void hkbContext_dtor(uint8_t *);

uint8_t * hkbWorld_getListeners(uint8_t *);

extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

inline uint8_t *GetF0_hkbCharacter_deactivate(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf0);
}

inline uint8_t *GetF8_hkbCharacter_deactivate(uint8_t *p)
{
    return p == 0 ? 0 : *(uint8_t **)(p + 0xf8);
}

// src: PC_PDB_2019 0x14187e9c0
void hkbCharacter::deactivate(bool cleanupOutput)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint64_t *v1;
    uint8_t *v2;
    uint8_t *listeners;
    uint8_t * v4;
    int index;
    int64_t v6;
    uint8_t context[96];

    if ((*(int64_t *)(self + 0x80) != 0) && (*(char *)(*(int64_t *)(self + 0x80) + 0x1aa) != '\0')) {
        v6 = *(int64_t *)(self + 0xa0);
        hkbContext_ctor_hkbCharacter(context,self,GetF8_hkbCharacter_deactivate(*(uint8_t **)(self + 0xa0)),GetF0_hkbCharacter_deactivate(*(uint8_t **)(self + 0xa0)));
        ((hkbCharacter *)(self))->deactivateInternal((hkbContext const *)(context));
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x80) + 0x50))(*(int64_t **)(self + 0x80),context);
        if (*(uint8_t **)(self + 0x58) != (uint8_t *)0x0) {
            ((hkbFootIkDriver *)(*(uint8_t **)(self + 0x58)))->reset();
        }
        if (*(uint8_t **)(self + 0x60) != (uint8_t *)0x0) {
            ((hkbHandIkDriver *)(*(uint8_t **)(self + 0x60)))->reset();
        }
        if (*(uint8_t **)(self + 0x50) != (uint8_t *)0x0) {
            ((hkbCharacterControllerDriver *)(*(uint8_t **)(self + 0x50)))->reset();
        }
        if (*(uint8_t **)(self + 0x40) != (uint8_t *)0x0) {
            ((hkbRagdollDriver *)(*(uint8_t **)(self + 0x40)))->reset();
        }
        this_00 = *(uint8_t **)(self + 0xa0);
        if (this_00 != (uint8_t *)0x0) {
            index = 0;
            listeners = hkbWorld_getListeners(this_00);
            if (0 < *(int *)(listeners + 8)) {
                v6 = 0;
                do {
                    listeners = hkbWorld_getListeners(this_00);
                    (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(v6 + *(int64_t *)listeners) + 0x30))(*(int64_t **)(v6 + *(int64_t *)listeners),self);
                    index = index + 1;
                    v6 = v6 + 8;
                    listeners = hkbWorld_getListeners(this_00);
                } while (index < *(int *)(listeners + 8));
            }
        }
        hkbContext_dtor(context);
    }
    hkReferencedObject_removeReferences(*(uint8_t ***)(self + 0xa8),*(int *)(self + 0xb0),8);
    *(uint32_t *)(self + 0xb0) = 0;
    if ((cleanupOutput) && (v1 = *(uint64_t **)(self + 0x30), v1 != (uint64_t *)0x0)) {
        if (*(char *)(v1 + 1) != '\0') {
            v2 = (uint8_t *)*v1;
            v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(*(uint8_t **)((int64_t)v4 + 0x58),v2);
        }
        v4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        (*(void (**)(int64_t *, uint64_t *, uint64_t))(**(int64_t **)((int64_t)v4 + 0x58) + 0x10))(*(int64_t **)((int64_t)v4 + 0x58),v1,0x10);
        *(uint64_t *)(self + 0x30) = 0;
    }
    return;
}
}   // namespace ns_hkbCharacter_deactivate

// @f4 0x14187ec60  Havok/behavior/behavior/character/hkbCharacter.cpp:264
namespace ns_hkbCharacter_allocateOutput {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14187ec60 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkbCharacter_getOutputSetupInternal(uint8_t*, uint8_t*);
void hkbCharacter_allocateOutputInternal(uint8_t*, uint8_t*);

void hkbCharacter_allocateOutput(uint8_t* self)
{
    uint64_t setup[6];
    uint32_t t0;
    *(uint64_t*)(setup) = (uint64_t)1;
    *(uint32_t*)((uint8_t*)setup + 0x14) = 0x15;
    *(uint32_t*)((uint8_t*)setup + 0x24) = 0x80000000u;
    *(uint64_t*)((uint8_t*)setup + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)setup + 0x10) = 0;
    *(uint64_t*)((uint8_t*)setup + 0x18) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)setup + 0x20) = 0;
    *(uint32_t*)((uint8_t*)setup + 0x28) = 0;
    hkbCharacter_getOutputSetupInternal(self, ((uint8_t*)setup));
    hkbCharacter_allocateOutputInternal(self, ((uint8_t*)setup));
    t0 = *(uint32_t*)((uint8_t*)setup + 0x24);
    *(uint32_t*)((uint8_t*)setup + 0x20) = 0;
    if (((int32_t)t0 >= 0)) {
        ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)setup + 0x18), ((t0 & 0x3fffffff) * 4));
    }
}
}   // namespace ns_hkbCharacter_allocateOutput

// @f4 0x14187ecf0  Havok/behavior/behavior/character/hkbCharacter.cpp:660
namespace ns_hkbCharacter_setCapabilities {
struct hkbCharacter;

struct hkbCharacter
{
    uint8_t pad0[0xd0];
    int m_capabilities; // +0xd0
    int m_effectiveCapabilities; // +0xd4
    void setCapabilities(int apArg2);
};

void hkbCharacter_ensureDriversSupportCapabilities(hkbCharacter*, int);
void hkbCharacter_refreshOutput(hkbCharacter*);

void hkbCharacter::setCapabilities(int capabilities)
{
    int value = m_effectiveCapabilities;
    m_capabilities = capabilities;
    m_effectiveCapabilities = capabilities;
    hkbCharacter_ensureDriversSupportCapabilities(this, capabilities);
    if (value != m_effectiveCapabilities)
    {
        hkbCharacter_refreshOutput(this);
    }
}
}   // namespace ns_hkbCharacter_setCapabilities

// @f4 0x14187ed40  Havok/behavior/behavior/character/hkbCharacter.cpp:677
namespace ns_hkbCharacter_optimizeCapabilities {
extern void hkbCharacter_clearUnsupportedBits(uint64_t, uint64_t, uint8_t);
extern void hkbCharacter_refreshOutput(uint64_t);

void hkbCharacter_optimizeCapabilities(int64_t self)
{
  int effectiveCapabilities;

  effectiveCapabilities = ((fields::hkbCharacter *)self)->m_effectiveCapabilities;
  *(uint32_t *)&((fields::hkbCharacter *)self)->m_effectiveCapabilities = *(uint32_t *)&((fields::hkbCharacter *)self)->m_capabilities;
  hkbCharacter_clearUnsupportedBits((uint64_t)(self), (uint64_t)(self + 0xd4), (uint8_t)(1));
  if (effectiveCapabilities != ((fields::hkbCharacter *)self)->m_effectiveCapabilities) {
    hkbCharacter_refreshOutput((uint64_t)(self));
  }
  return;
}
}   // namespace ns_hkbCharacter_optimizeCapabilities

// @f4 0x14187eda0  Havok/behavior/behavior/character/hkbCharacter.cpp:731
namespace ns_hkbCharacter_setAssetManager {
struct hkbCharacter;

class hkbProjectAssetManager;
struct hkbCharacter
{
    uint8_t pad0[0xc8];
    void* m_assetManager; // +0xc8
    void setAssetManager(hkbProjectAssetManager* apArg2);
};

void hkbProjectAssetManager_unloadCharacterInstanceInternal(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkbCharacter::setAssetManager(hkbProjectAssetManager* assetManager)
{
    if (m_assetManager != assetManager)
    {
        if (assetManager != 0)
        {
            HkAddReference(assetManager);
        }
        if (m_assetManager != 0)
        {
            hkbProjectAssetManager_unloadCharacterInstanceInternal(m_assetManager, this);
            HkRemoveReference(m_assetManager);
        }
        m_assetManager = assetManager;
    }
}
}   // namespace ns_hkbCharacter_setAssetManager

// @f4 0x14187ee50  Havok/behavior/behavior/character/hkbCharacter.cpp:641
namespace ns_hkbCharacter_accessAnimationBindingSet {
struct hkbRefCounted
{
    void** methods;
    union {
        volatile long count;
        struct { unsigned short refs, allocationFlags; };
    };

    __forceinline void Release()
    {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(hkbRefCounted*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkbAnimationBindingSet() {}
    virtual ~hkbAnimationBindingSet() {}

    hkArray<void*> m_bindings;
    hkArray<void*> m_assetBundles;
};

class hkbCharacterSetup
{
public:
    char m_pad[0x38];
    hkbAnimationBindingSet* m_animationBindingSet;
};

class hkbCharacter
{
public:
    hkbAnimationBindingSet* accessAnimationBindingSet();

    char m_pad0[0x78];
    hkbCharacterSetup* m_setup;
    char m_pad1[0x90 - 0x80];
    hkbAnimationBindingSet* m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ee50
hkbAnimationBindingSet* hkbCharacter::accessAnimationBindingSet()
{
    if (m_animationBindingSet != 0)
    {
        return m_animationBindingSet;
    }
    if (m_setup->m_animationBindingSet == 0)
    {
        hkbAnimationBindingSet* set = new hkbAnimationBindingSet();
        hkbCharacterSetup* setup = m_setup;
        hkbRefCounted* old = reinterpret_cast<hkbRefCounted*>(setup->m_animationBindingSet);
        if (old != 0 && old != reinterpret_cast<hkbRefCounted*>(set))
        {
            old->Release();
        }
        setup->m_animationBindingSet = set;
    }
    return m_setup->m_animationBindingSet;
}
}   // namespace ns_hkbCharacter_accessAnimationBindingSet

// @f4 0x14187ef50  Havok/behavior/behavior/character/hkbCharacter.cpp:655
namespace ns_hkbCharacter_setAnimationBindingSet {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbCharacter : public hkReferencedObject
{
public:
    void setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet);

    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk018;
    uint64_t m_userData;
    uint64_t unk028;
    uint64_t m_generatorOutput;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_ragdollDriver_m_pntr;
    uint64_t m_ragdollInterface_m_pntr;
    uint64_t m_characterControllerDriver_m_pntr;
    uint64_t m_footIkDriver_m_pntr;
    uint64_t m_handIkDriver_m_pntr;
    uint64_t m_dockingDriver_m_pntr;
    uint64_t m_aiControlDriver_m_pntr;
    uint64_t m_setup_m_pntr;
    uint64_t m_behaviorGraph_m_pntr;
    uint64_t m_projectData_m_pntr;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

// src: PC_PDB_2019 0x14187ef50
void hkbCharacter::setAnimationBindingSet(hkbAnimationBindingSet* animationBindingSet)
{
    m_animationBindingSet = animationBindingSet;
}
}   // namespace ns_hkbCharacter_setAnimationBindingSet

// @f4 0x14187efe0  Havok/behavior/behavior/character/hkbCharacter.cpp:721
namespace ns_hkbCharacter_setRagdollInterface {
struct hkbCharacter;

class hkbRagdollDriver;
struct hkbCharacter
{
    uint8_t pad0[0x40];
    hkbRagdollDriver* m_ragdollDriver; // +0x40
    void* m_ragdollInterface; // +0x48
    void setRagdollInterface(hkbRagdollInterface* apArg2);
};


void hkbRagdollDriver_setRagdollInterface(void*, void*);
void hkbCharacter_refreshOutput(void*);

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkbCharacter::setRagdollInterface(hkbRagdollInterface* ragdoll)
{
    if (ragdoll != 0)
    {
        HkAddReference(ragdoll);
    }
    if (m_ragdollInterface != 0)
    {
        HkRemoveReference(m_ragdollInterface);
    }
    (&m_ragdollInterface)[0] = ragdoll;
    if (m_ragdollDriver != 0)
    {
        hkbRagdollDriver_setRagdollInterface(m_ragdollDriver, ragdoll);
    }
    hkbCharacter_refreshOutput(this);
}
}   // namespace ns_hkbCharacter_setRagdollInterface

// @f4 0x14187f090  Havok/behavior/behavior/character/hkbCharacter.cpp:442
namespace ns_hkbCharacter_getLuaState {
struct hkbCharacter;

struct hkbCharacter
{
    uint8_t pad0[0xc0];
    void* m_characterLuaState; // +0xc0
    void* getLuaState();
};


void* hkbCharacter::getLuaState()
{
    return m_characterLuaState;
}
}   // namespace ns_hkbCharacter_getLuaState

// @f4 0x14187f0a0  Havok/behavior/behavior/character/hkbCharacter.cpp:171
namespace ns_hkbCharacter_clearUnsupportedBits {
extern void hkbCharacter_ensureDriversSupportCapabilities(uint64_t, uint64_t);

void hkbCharacter_clearUnsupportedBits(int64_t self,uint32_t *capabilities,bool ensureDriverSupport)
{
  int64_t value1;

  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_ragdollInterface_m_pntr == 0) {
    *capabilities = *capabilities & 0xffffffdf;
  }
  if ((*(int64_t *)&((fields::hkbCharacter *)self)->m_setup_m_pntr == 0) ||
     (value1 = *(int64_t *)(*(int64_t *)&((fields::hkbCharacter *)self)->m_setup_m_pntr + 0x40), value1 == 0)) {
    *capabilities = *capabilities & 0xffffffa5;
  }
  else {
    if (*(int64_t *)(value1 + 0x30) == 0) {
      *capabilities = *capabilities & 0xffffffef;
    }
    if (*(int64_t *)(value1 + 0x98) == 0) {
      *capabilities = *capabilities & 0xffffffbf;
    }
    if (*(int64_t *)(value1 + 0xa0) == 0) {
      *capabilities = *capabilities & 0xfffffff7;
    }
    if (*(int64_t *)(value1 + 0xb8) == 0) {
      *capabilities = *capabilities & 0xfffffffd;
    }
  }
  if (ensureDriverSupport != '\0') {
    hkbCharacter_ensureDriversSupportCapabilities((uint64_t)(self), (uint64_t)(*capabilities));
    return;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_ragdollDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xffffffdf;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_characterControllerDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xffffffef;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_footIkDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xffffffbf;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_handIkDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xfffffff7;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_dockingDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xfffffffb;
  }
  if (*(int64_t *)&((fields::hkbCharacter *)self)->m_aiControlDriver_m_pntr == 0) {
    *capabilities = *capabilities & 0xffffff7f;
  }
  return;
}
}   // namespace ns_hkbCharacter_clearUnsupportedBits

// @f4 0x14187f150  Havok/behavior/behavior/character/hkbCharacter.cpp:207
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbCharacter_ensureDriversSupportCapabilities {
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;

class hkbRagdollDriver : public hkReferencedObject {
public:
  hkbRagdollDriver(hkbCharacter *character, bool useRagdoll) throw();
  void setRagdollInterface(hkbRagdollInterface *ragdollInterface) throw();
  char m_pad[0xc0 - 0x10];
};
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
  hkbCharacterControllerDriver() throw();
  char m_pad[0x90 - 0x10];
};
class hkbFootIkDriver : public hkReferencedObject {
public:
  hkbFootIkDriver() throw();
  char m_pad[0x80 - 0x10];
};
class hkbHandIkDriver : public hkReferencedObject {
public:
  hkbHandIkDriver() throw();
  char m_pad[0x28 - 0x10];
};
class hkbDockingDriver : public hkReferencedObject {
public:
  hkbDockingDriver() throw() {
    m_first.setIdentity();
    m_second.setIdentity();
  }
  hkRefPtr<hkReferencedObject> m_object;
  char m_pad0[0x20 - 0x18];
  hkQsTransformf m_first;
  hkQsTransformf m_second;
  char m_pad1[0x120 - 0x80];
};

class hkbCharacter {
public:
  void ensureDriversSupportCapabilities(int capabilities) const;

private:
  char m_pad[0x40];
  mutable hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
  hkbRagdollInterface *m_ragdollInterface;
  mutable hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
  mutable hkRefPtr<hkbFootIkDriver> m_footIkDriver;
  mutable hkRefPtr<hkbHandIkDriver> m_handIkDriver;
  mutable hkRefPtr<hkbDockingDriver> m_dockingDriver;
};

// src: PC_PDB_2019 0x14187f150
void hkbCharacter::ensureDriversSupportCapabilities(int capabilities) const {
  if (!(capabilities & 0x20)) {
    m_ragdollDriver = 0;
  } else if (!m_ragdollDriver) {
    hkbRagdollDriver *driver = new hkbRagdollDriver(const_cast<hkbCharacter *>(this), true);
    m_ragdollDriver.setAndDontIncrementRefCount(driver);
    driver->setRagdollInterface(m_ragdollInterface);
  }
  if (!(capabilities & 0x10)) {
    m_characterControllerDriver = 0;
  } else if (!m_characterControllerDriver) {
    m_characterControllerDriver.setAndDontIncrementRefCount(new hkbCharacterControllerDriver());
  }
  if (!(capabilities & 0x40)) {
    m_footIkDriver = 0;
  } else if (!m_footIkDriver) {
    m_footIkDriver.setAndDontIncrementRefCount(new hkbFootIkDriver());
  }
  if (!(capabilities & 8)) {
    m_handIkDriver = 0;
  } else if (!m_handIkDriver) {
    m_handIkDriver.setAndDontIncrementRefCount(new hkbHandIkDriver());
  }
  if (!(capabilities & 4)) {
    m_dockingDriver = 0;
  } else if (!m_dockingDriver) {
    m_dockingDriver.setAndDontIncrementRefCount(new hkbDockingDriver());
  }
}
}   // namespace ns_hkbCharacter_ensureDriversSupportCapabilities
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187f5f0  Havok/behavior/behavior/character/hkbCharacter.cpp:272
namespace ns_hkbCharacter_getOutputSetupInternal {
class hkaBone;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacterControllerCinfo;
class hkbCharacterControllerDriver;
class hkbCharacterPropertyInfo;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbFootIkDriverInfo;
class hkbHandIkDriver;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbWorld;

// src: RTTI, with member names inferred from their use.
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI, with virtual names from the ragdoll implementations.
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
};

// src: reasoned layout from controller setup and character data usage.
struct hkbCharacterControllerSetup
{
    float m_capsuleHeight;
    float m_capsuleRadius;
    unsigned int m_collisionFilterInfo;
    hkRefPtr<hkbCharacterControllerCinfo> m_characterControllerCinfo;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerInfo;
    hkVector4 m_modelUpMS;
    hkVector4 m_modelForwardMS;
    hkVector4 m_modelRightMS;
    hkArray<hkbCharacterPropertyInfo> m_characterPropertyInfos;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkaBoneAttachment> m_boneAttachments;
    hkArray<hkRefPtr<hkReferencedObject> > m_characterPropertyObjects;
    float m_scale;
    int m_characterControllerFlags;
    int m_characterFlags;
    short m_numHands;
    short m_numFloatSlots;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeleton> m_ragdollSkeleton;
    hkRefPtr<const hkaSkeleton> m_unscaledSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: reasoned layout from the enabled track bit storage.
class hkBitField
{
    hkArray<unsigned int> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x14187f5f0
class hkbGeneratorOutput
{
public:
    struct OutputSetup
    {
        int m_numBones;
        int m_numRagdollBones;
        int m_numAttributes;
        int m_numHands;
        int m_numFloatSlots;
        int m_numTracks;
        hkBitField m_enabledTracks;
    };
};

// src: PC_PDB_2019 0x14187f5f0
class hkbCharacter : public hkReferencedObject
{
    // src: reasoned names from the output counts each capability enables.
    enum Capability
    {
        CAPABILITY_ANIMATION = 1,
        CAPABILITY_HAND_IK = 8,
        CAPABILITY_RAGDOLL = 0x20
    };

    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const;
    void computeOutputTracks(hkbGeneratorOutput::OutputSetup& setup) const;

    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

extern "C" int hkbBehaviorGraph_getNumAttributes(const hkbBehaviorGraph* behaviorGraph);

// src: PC_PDB_2019 0x14187f5f0
void hkbCharacter::getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const
{
    setup.m_numBones = 0;
    setup.m_numRagdollBones = 0;
    setup.m_numAttributes = 0;
    setup.m_numHands = 0;
    setup.m_numFloatSlots = 0;
    computeOutputTracks(setup);

    if (m_setup)
    {
        if (m_setup->m_animationSkeleton)
        {
            int numBones;
            if (m_currentLod != -1 && m_setup->m_data)
                numBones = m_setup->m_data->m_numBonesPerLod[m_currentLod];
            else
                numBones = m_setup->m_animationSkeleton->m_bones.getSize();

            setup.m_numBones = numBones;
            if (!(m_effectiveCapabilities & CAPABILITY_ANIMATION))
                setup.m_numBones = hkMath::min2(numBones, 1);
        }

        if (m_setup->m_data)
        {
            if (m_effectiveCapabilities & CAPABILITY_HAND_IK)
                setup.m_numHands = m_setup->m_data->m_numHands;

            setup.m_numFloatSlots = m_setup->m_data->m_numFloatSlots;
        }
    }

    if (m_ragdollInterface && (m_effectiveCapabilities & CAPABILITY_RAGDOLL))
        setup.m_numRagdollBones = static_cast<short>(m_ragdollInterface->getSkeleton()->m_bones.getSize());

    if (m_behaviorGraph)
        setup.m_numAttributes = hkbBehaviorGraph_getNumAttributes(m_behaviorGraph);
}
}   // namespace ns_hkbCharacter_getOutputSetupInternal

// @f4 0x14187f6e0  Havok/behavior/behavior/character/hkbCharacter.cpp:344
namespace ns_hkbCharacter_refreshOutput {
class hkbGeneratorOutput;
struct hkbCharacter {
    char pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;
    void refreshOutput();
};

void hkbCharacter_allocateOutput(hkbCharacter* object);

void hkbCharacter::refreshOutput()
{
    if (m_generatorOutput != 0)
        hkbCharacter_allocateOutput(this);
}
}   // namespace ns_hkbCharacter_refreshOutput

// @f4 0x14187f700  Havok/behavior/behavior/character/hkbCharacter.cpp:399
namespace ns_hkbCharacter_filterRigidBodyResults {
class hkbCharacter;

class hkbPhysLockBase {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void lock() throw();
    virtual void unlock() throw();
};

class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void createRagdollInterface();
    virtual void createCharacterController(); virtual void createRagdollController(); virtual void isRigidBodyInWorld(); virtual void isCollisionEnabled(); virtual void getGravity();
    virtual void step(); virtual void endFrame(); virtual void getRigidBodyCenterOfMassImpl(); virtual void setRigidBodyTransformImpl(); virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl(); virtual void getRigidBodyLocalFrameImpl(); virtual void setRigidBodyLinearVelocityImpl(); virtual void getRigidBodyLinearVelocityImpl(); virtual void setRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyAngularVelocityImpl(); virtual void getRigidBodyTypeImpl(); virtual void setRigidBodyTypeImpl(); virtual void getRigidBodyCollisionFilterInfoImpl(); virtual void setRigidBodyCollisionFilterInfoImpl();
    virtual void disableRigidBodyCollisionImpl();
    virtual void getCharacterFromRigidBody(hkbCharacter** out, void* rb, int flags) const;
    char m_pad[8];
    hkbPhysLockBase m_lock;
};

class hkbCharacter {
public:
    void filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187f700
void hkbCharacter::filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly)
{
    if ((excludeThisCharacter || inCharactersOnly) && physicsInterface)
    {
        physicsInterface->m_lock.lock();
        for (int i = rbsInOut.getSize() - 1; i >= 0; --i)
        {
            if (rbsInOut[i] == 0)
            {
                rbsInOut.removeAt(i);
            }
            else
            {
                hkbCharacter* pv;
                physicsInterface->getCharacterFromRigidBody(&pv, rbsInOut[i], 0x1400);
                if ((excludeThisCharacter && pv == this) || (inCharactersOnly && pv == 0))
                {
                    rbsInOut.removeAt(i);
                }
            }
        }
        physicsInterface->m_lock.unlock();
    }
}
}   // namespace ns_hkbCharacter_filterRigidBodyResults

// @f4 0x14187f800  Havok/behavior/behavior/character/hkbCharacter.cpp:447
namespace ns_hkbCharacter_computeOutputTracks {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct OutputSetup;
struct hkbCharacter;
struct Object3;
struct Object4;

struct OutputSetup
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct hkbCharacter
{
    void computeOutputTracks(OutputSetup* setup) const;
    uint8_t pad0[0xd4];
    unsigned char md4; // +0xd4
};

struct Object3
{
    Object4* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkBitFieldBase_setSizeAndFill(void*, int, int, int);
void* hkArrayUtil_reserve(void*, void*, Object3*, int, int);

// src: PC_PDB_2019 0x14187f800
void hkbCharacter::computeOutputTracks(OutputSetup* setup) const
{
    __int64 tmp;
    setup->m14 = 0;
    hkBitFieldBase_setSizeAndFill(&setup->m18, 0, 0 + 0x17, 0);
    Object3* value4 = (Object3*)&setup->m18;
    if ((this->md4 & 0x80) != 0)
    {
        Object3* sub = (Object3*)&setup->m18;
        Object4* value3 = sub->m0;
        setup->m14 = 0x17;
        value3->m0 |= 0x600000;
        value4 = sub;
    }
    if ((this->md4 & 0x40) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x15;
        }
        value4->m0->m0 |= 0x100000;
    }
    if ((this->md4 & 0x20) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x14;
        }
        value4->m0->m0 |= 0xfe000;
    }
    if ((this->md4 & 0x10) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xd;
        }
        value4->m0->m0 |= 0x1000;
    }
    if ((this->md4 & 8) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xc;
        }
        value4->m0->m0 |= 0xf00;
    }
    if ((this->md4 & 4) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 8;
        }
        value4->m0->m0 |= 0x80;
    }
    if (setup->m14 == 0)
    {
        setup->m14 = 7;
    }
    value4->m0->m0 |= 0x7f;
    int value11 = setup->m14 + 0x1f;
    value4->m10 = setup->m14;
    if (((int)(value4->mc & 0x3fffffff)) < (value11 >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, value4, ((value11 >> 5) < ((int)((value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff))) ? (value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff) : value11 >> 5), 4);
    }
    value4->m8 = value11 >> 5;
}
}   // namespace ns_hkbCharacter_computeOutputTracks

// @f4 0x14187f950  Havok/behavior/behavior/character/hkbCharacter.cpp:354
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbCharacter_allocateOutputInternal {
#define g_vectorfConstants g_vectorfConstants_2

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline void *operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbGeneratorOutput)); }
  __forceinline void operator delete(void *p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbGeneratorOutput)); }
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int numPoseLocal() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  hkQsTransformf *poseLocal() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
  }
  hkQsTransformf *worldFromModel() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

extern void hkbGeneratorOutputUtils_zeroTracks(hkbGeneratorOutput &output) throw();

struct hkaSkeletonX { char pad[0x30]; int m_numBones; char pad2[4]; hkQsTransformf *m_referencePose; };
struct hkbCharacterSetup { char pad[0x20]; hkaSkeletonX *m_skeleton; };

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetup *m_setup;
  void allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup);
};

// src: PC_PDB_2019 0x14187f950
void hkbCharacter::allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup)
{
  if (m_setup && m_setup->m_skeleton) {
    setup.m_numPoseLocal = m_setup->m_skeleton->m_numBones;
  }
  hkbGeneratorOutput *output = new hkbGeneratorOutput(setup);
  hkbGeneratorOutputUtils_zeroTracks(*output);
  if (m_generatorOutput == 0) {
    output->worldFromModel()->setIdentity();
  }
  if (m_generatorOutput == 0 || m_generatorOutput->numPoseLocal() == 0) {
    if (setup.m_numPoseLocal > 0) {
      hkString_memCpy(output->poseLocal(), m_setup->m_skeleton->m_referencePose, output->numPoseLocal() * 0x30);
    }
  }
  if (m_generatorOutput) {
    *output->worldFromModel() = *m_generatorOutput->worldFromModel();
    const int newCount = output->numPoseLocal();
    const int oldCount = m_generatorOutput->numPoseLocal();
    hkString_memCpy(output->poseLocal(), m_generatorOutput->poseLocal(), (oldCount < newCount ? oldCount : newCount) * 0x30);
    delete m_generatorOutput;
  }
  m_generatorOutput = output;
}
}   // namespace ns_hkbCharacter_allocateOutputInternal
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187fe90  Havok/animation/animation/rig/hkaBoneAttachment.h:37
namespace ns_hkaBoneAttachment_ctor_hkbCharacter {
void hkStringPtr_ctor_char(void* object, int flags);

extern const char hkaBoneAttachment_vftable;

struct hkaBoneAttachment {
    const void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint8_t unk0c[4];
    uint8_t unk10[0x50];
    uint64_t m_attachment;
    uint8_t unk68[8];
    int16_t m_boneIndex;
};

hkaBoneAttachment* hkaBoneAttachment_ctor(hkaBoneAttachment* object)
{
    const void* vtable = &hkaBoneAttachment_vftable;
    object->m_memSizeAndRefCount = 0xffff0001u;
    object->vtable = vtable;
    hkStringPtr_ctor_char(&object->unk10, 0);
    object->m_attachment = 0;
    hkStringPtr_ctor_char(&object->unk68, 0);
    object->m_boneIndex = -1;
    return object;
}
}   // namespace ns_hkaBoneAttachment_ctor_hkbCharacter

// @f4 0x14187ff40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14187ff40)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_dtor

// @f4 0x14187ffa0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14187ffa0
// hkArray<hkbCharacter*, hkContainerHeapAllocator>::~hkArray

class hkbCharacter;

// The allocator interface containers are released through; deallocate is the
// fifth virtual slot.
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytes);              // 0x00
    virtual void  BlockFree(void* p, int numBytes);      // 0x08
    virtual void* BufAlloc(int& reqNumBytesInOut);       // 0x10
    virtual void  BufFree(void* p, int numBytes);        // 0x18
    virtual void  Deallocate(void* p, int numBytes);     // 0x20
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    static hkContainerHeapAllocator& GetInstance();
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;   // the shared container heap

inline hkContainerHeapAllocator& hkContainerHeapAllocator::GetInstance()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Alloc>
class hkArray
{
public:
    enum
    {
        DontDeallocateFlag = (int)0x80000000,
        CapacityMask       = 0x3fffffff
    };

    ~hkArray()
    {
        int flags = m_capacityAndFlags;

        m_size = 0;

        if (flags >= 0)
        {
            // Owning array: hand the backing store back to the allocator.
            int numBytes = (flags & CapacityMask) * (int)sizeof(T);
            Alloc::GetInstance().Deallocate(m_data, numBytes);
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
        else
        {
            // Borrowed memory: nothing to hand back, just clear the array.
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
    }

private:
    T*   m_data;              // 0x00
    int  m_size;              // 0x08
    int  m_capacityAndFlags;  // 0x0c
};

void hkArray_hkbCharacter_hkContainerHeapAllocator_dtor(hkArray<hkbCharacter*, hkContainerHeapAllocator>* array)
{
    // hkArray's destructor is inline; it is invoked here.
    array->~hkArray();
}
}   // namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_dtor

// @f4 0x141880020  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterControllerDriver_dtor {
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
}   // namespace ns_hkRefPtr_hkbCharacterControllerDriver_dtor

// @f4 0x141880080  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterSetup_dtor {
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
}   // namespace ns_hkRefPtr_hkbCharacterSetup_dtor

// @f4 0x1418800e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbDockingDriver_dtor {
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
}   // namespace ns_hkRefPtr_hkbDockingDriver_dtor

// @f4 0x141880140  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbDockingTarget_dtor {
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
}   // namespace ns_hkRefPtr_hkbDockingTarget_dtor

// @f4 0x1418801a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbFootIkDriver_dtor {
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
}   // namespace ns_hkRefPtr_hkbFootIkDriver_dtor

// @f4 0x141880200  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbHandIkDriver_dtor {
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
}   // namespace ns_hkRefPtr_hkbHandIkDriver_dtor

// @f4 0x141880260  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbProjectData_dtor {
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
}   // namespace ns_hkRefPtr_hkbProjectData_dtor

// @f4 0x1418802c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbRagdollDriver_dtor {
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
}   // namespace ns_hkRefPtr_hkbRagdollDriver_dtor

// @f4 0x141880320  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbRagdollInterface_dtor {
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
}   // namespace ns_hkRefPtr_hkbRagdollInterface_dtor

// @f4 0x141880400
namespace ns_hkbDockingDriver_dtor {
struct hkbDockingDriver;

struct hkbDockingDriver
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkbDockingTarget* m_dockingTarget; // +0x10
};

extern unsigned char hkBaseObject_vftable[];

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

void* hkbDockingDriver_dtor(hkbDockingDriver* apArg1)
{
    if (apArg1->m_dockingTarget != 0)
    {
        HkRemoveReference(apArg1->m_dockingTarget);
    }
    apArg1->m_dockingTarget = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDockingDriver_dtor

// @f4 0x141880460  Havok/animation/animation/rig/hkaBoneAttachment.h:24
namespace ns_hkaBoneAttachment_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkaBoneAttachment_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaBoneAttachment_operator_new

// @f4 0x141880490  Havok/behavior/behavior/driver/charactercontroller/hkbCharacterControllerDriver.h:23
namespace ns_hkbCharacterControllerDriver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbCharacterControllerDriver_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCharacterControllerDriver_operator_new

// @f4 0x1418804c0  Havok/behavior/behavior/driver/docking/hkbDockingDriver.h:22
namespace ns_hkbDockingDriver_operator_new {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkbDockingTarget;


class hkbDockingDriver : public hkReferencedObject {
public:
    hkRefPtr<hkbDockingTarget> m_dockingTarget;
    hkQsTransformf m_worldFromNewReference;
    hkQsTransformf m_worldFromOldReference;
    hkQsTransformf m_lastTarget;
    hkQsTransformf m_firstTarget;
    hkQsTransformf m_lastDesiredTarget;
    float m_lastBlend;

    static void* operator new(unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x1418804c0
void* hkbDockingDriver::operator new(unsigned __int64 nbytes)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(router + 0x58);
    return heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbDockingDriver_operator_new

// @f4 0x1418804f0  Havok/behavior/behavior/event/hkbEventQueue.h:28
namespace ns_hkbEventQueue_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbEventQueue_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkbEventQueue_operator_new

// @f4 0x141880520  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.h:28
namespace ns_hkbFootIkDriver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbFootIkDriver_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbFootIkDriver_operator_new

// @f4 0x141880550  Havok/behavior/behavior/driver/handik/hkbHandIkDriver.h:32
namespace ns_hkbHandIkDriver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbHandIkDriver_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHandIkDriver_operator_new

// @f4 0x141880580  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.h:27
namespace ns_hkbRagdollDriver_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbRagdollDriver_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbRagdollDriver_operator_new

// @f4 0x1418805b0  Havok/animation/animation/rig/hkaBoneAttachment.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaBoneAttachment_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141880600  Havok/behavior/behavior/character/hkbCharacter.h:44
namespace ns_hkbCharacter_operator_delete {
// src: PC_PDB_2019 0x141880600
// hkbCharacter::operator delete

// The thread-local memory router of the Havok memory system.
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Memory interface of the Havok memory system: the third entry of the table
// frees a block of the given size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytesIn) = 0;
    virtual void BlockFree(void* p, int numBytesIn) = 0;
};


// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkLifoAllocator stack;                  // 0x00
    hkMemoryAllocator* temp;                // 0x50
    hkMemoryAllocator* heap;                // 0x58
    hkMemoryAllocator* debug;               // 0x60
    hkMemoryAllocator* solver;              // 0x68
    void* userData;                         // 0x70
    unsigned int refObjLocalStore;          // 0x78
};

// The block handed out for a character: its byte size sits at 0x0A, 0xFFFF
// marks a block too large to have been taken from the small-block pool.
struct hkbCharacterBlock
{
    unsigned __int64 header;    // 0x00
    unsigned short kind;        // 0x08
    unsigned short size;        // 0x0A
};

class hkbCharacter
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbCharacter::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkbCharacterBlock* block = static_cast<const hkbCharacterBlock*>(p);
    unsigned int size = static_cast<unsigned int>(nbytes);
    if (block->size != 0xFFFF)
        size = block->size;

    hkMemoryRouter::GetInstance()->heap->BlockFree(p, static_cast<int>(size));
}
}   // namespace ns_hkbCharacter_operator_delete

// @f4 0x141880650  Havok/behavior/behavior/driver/docking/hkbDockingDriver.h:22
namespace ns_hkbDockingDriver_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDockingDriver_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbDockingDriver_operator_delete

// @f4 0x1418806a0  Havok/behavior/behavior/event/hkbEventQueue.h:28
namespace ns_hkbEventQueue_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkbEventQueue_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbEventQueue_operator_delete

// @f4 0x1418806e0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbAnimationBindingSet_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418806e0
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
}   // namespace ns_hkRefPtr_hkbAnimationBindingSet_operator_assign

// @f4 0x141880770  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbCharacterControllerDriver_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880770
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
}   // namespace ns_hkRefPtr_hkbCharacterControllerDriver_operator_assign

// @f4 0x141880800  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbDockingDriver_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880800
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
}   // namespace ns_hkRefPtr_hkbDockingDriver_operator_assign

// @f4 0x141880890  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbFootIkDriver_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880890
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
}   // namespace ns_hkRefPtr_hkbFootIkDriver_operator_assign

// @f4 0x141880920  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbHandIkDriver_operator_assign {


class hkbHandIkDriver : public hkReferencedObject
{
public:
	char m_internalHandData[0x10];
	bool m_isSetUp;
};

template <class TYPE>
class hkRefPtr
{
public:
	void operator=(TYPE* e);
	TYPE* m_pntr;
};

// src: PC_PDB_2019 0x141880920
template <class TYPE>
void hkRefPtr<TYPE>::operator=(TYPE* e)
{
	if (e)
		e->addReference();
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = e;
}

template void hkRefPtr<hkbHandIkDriver>::operator=(hkbHandIkDriver* e);
}   // namespace ns_hkRefPtr_hkbHandIkDriver_operator_assign

// @f4 0x1418809b0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbRagdollDriver_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418809b0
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
}   // namespace ns_hkRefPtr_hkbRagdollDriver_operator_assign

// @f4 0x141880a40  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbRagdollInterface_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141880a40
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
}   // namespace ns_hkRefPtr_hkbRagdollInterface_operator_assign

// @f4 0x141880b50
namespace ns_hkaBoneAttachment_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaBoneAttachment_dtor(void* self);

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
    hkaBoneAttachment_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaBoneAttachment_scalar_deleting_dtor

// @f4 0x141880bb0
namespace ns_hkbCharacter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacter_dtor(void* self);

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
    hkbCharacter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacter_scalar_deleting_dtor

// @f4 0x141880c10
namespace ns_hkbDockingDriver_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141880c10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    hkMemoryAllocator* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj* m_nameReg;

    void* hkbDockingDriver_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 288 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkbDockingDriver_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkbDockingDriver_scalar_deleting_dtor

// @f4 0x141880cc0
namespace ns_hkbEventQueue_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkQueue_hkbEvent_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkbEventQueue_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkQueue_hkbEvent_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x18);
    }
    return p;
}
}   // namespace ns_hkbEventQueue_scalar_deleting_dtor

// @f4 0x141880d10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaBoneAttachment_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkaBoneAttachment_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkaBoneAttachment_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkaBoneAttachment_clearAndDeallocate

// @f4 0x141880d70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbCharacter_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbCharacter_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkbCharacter_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbCharacter_clearAndDeallocate

// @f4 0x141880dd0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaBoneAttachment_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkaBoneAttachment_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkaBoneAttachment_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkaBoneAttachment_pushBack

// @f4 0x141880e20  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbCharacter_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbCharacter_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbCharacter_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbCharacter_pushBack

// @f4 0x141880ea0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkaBoneAttachment_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkaBoneAttachment_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141880f00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbCharacter_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkbCharacter_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141880ff0  Havok/behavior/utilities/physics/interface/hkbPhysicsInterface.h:195
class Object {
public:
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26(void* result);
};

// src: reasoned; fills *result through vtable slot 26 and returns result. Name unknown.
void* hkbPhysicsInterface_getRigidBodyProperty(Object* object, void* result)
{
    object->Slot26(result);
    return result;
}

// @f4 0x141881040  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkaBoneAttachment_hkContainerHeapAllocator_pushBack

// @f4 0x1418810a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbCharacter_hkContainerHeapAllocator_pushBack

// @f4 0x141881130  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbCharacterControllerDriver_setAndDontIncrementRefCount {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class hkReferencedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void getClassType();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero when untracked
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// A holder of one reference-counted pointer at +0.  src: inferred from the
// store to [rcx] and the release of the previously held pointee.
class RefHolder {
public:
    hkReferencedObject* ptr;   // +0x00
};

// Drops the reference held by the old pointee, if any, and installs `value`
// in the holder.  src: reasoned name (RefHolder pointer assignment that releases the previous reference)
void AssignRefCountedPtr(RefHolder* self, hkReferencedObject* e)
{
    hkReferencedObject* old = self->ptr;
    if (old && old != e && old->refCount.memSizeAndFlags != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = old->refCount.value;
            newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
        } while (_InterlockedCompareExchange((long*)&old->refCount.value,
                                             (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            old->Destroy();
    }
    self->ptr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterControllerDriver_setAndDontIncrementRefCount

// @f4 0x1418811a0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbDockingDriver
{
public:
    virtual ~hkbDockingDriver();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount(hkbDockingDriver** slot, hkbDockingDriver* e)
{
    hkbDockingDriver* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkbDockingDriver_setAndDontIncrementRefCount

// @f4 0x141881210  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbFootIkDriver
{
public:
    virtual ~hkbFootIkDriver();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount(hkbFootIkDriver** slot, hkbFootIkDriver* e)
{
    hkbFootIkDriver* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriver_setAndDontIncrementRefCount

// @f4 0x141881280  Havok/common/base/types/hkrefptr.inl:139
// Object whose control word at +8 packs a 16-bit count and a 16-bit flag.
struct RefObject {
    void** vtable;
    uint16_t refCount;
    uint16_t flag;
};

struct SmartPointer {
    RefObject* ptr;
};

void hkRefPtr_hkbHandIkDriver_setAndDontIncrementRefCount(SmartPointer* self, RefObject* value) {
    RefObject* old = self->ptr;
    if (old != nullptr && old != value && old->flag != 0) {
        uint32_t expected, desired;
        for (;;) {
            expected = *(uint32_t*)&old->refCount;
            desired = expected ^ (((expected - 1) ^ expected) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&old->refCount,
                                            (long)desired, (long)expected) == (long)expected)
                break;
        }
        if ((uint16_t)desired == 0) {
            typedef void (__fastcall* ReleaseFn)(RefObject*);
            ((ReleaseFn)old->vtable[3])(old);
        }
    }
    self->ptr = value;
}

// @f4 0x1418812f0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbRagdollDriver
{
public:
    virtual ~hkbRagdollDriver();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount(hkbRagdollDriver** slot, hkbRagdollDriver* e)
{
    hkbRagdollDriver* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkbRagdollDriver_setAndDontIncrementRefCount

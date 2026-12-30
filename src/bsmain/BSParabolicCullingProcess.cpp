// Functions of bsmain/BSParabolicCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include "NiBound.h"
#include "types/NiCollisionObject.h"
#include "types/NiFrustumPlanes.h"
#include "types/NiCamera.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSPortalGraphEntry.h"
#include "types/NiAccumulator.h"
#include "types/BSParabolicCullingProcess.h"
#include "NiAVObject.h"

// @f4 0x1429771c0  bsmain/BSParabolicCullingProcess.cpp:39
namespace ns_BSParabolicCullingProcess_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class CullingProcessBase_BSCullingProcess_ctor {
public:
    CullingProcessBase_BSCullingProcess_ctor();
    virtual void Slot0();
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
};

struct NiPlane {
    NiPlane();
    uint64_t data[2];
};

struct NiBound {
    NiBound() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x;
    float y;
    float z;
};

struct ZeroPtr {
    ZeroPtr() : value(0) {}
    void* value;
};

struct ZeroPair {
    ZeroPair() : a(0), b(0) {}
    uint32_t a;
    uint32_t b;
};

class BSParabolicCullingProcess : public CullingProcessBase_BSCullingProcess_ctor {
public:
    BSParabolicCullingProcess();
    virtual void GetRTTI();
    ZeroPtr field1a8;
    NiPlane bounds;
    NiBound scale;
    ZeroPair zeroA;
    uint32_t field1d4;
    ZeroPair zeroB;
};

// src: BSParabolicCullingProcess, named by its vtable symbol
BSParabolicCullingProcess::BSParabolicCullingProcess()
{
}
}   // namespace ns_BSParabolicCullingProcess_ctor

// @f4 0x142977250  bsmain/BSParabolicCullingProcess.cpp:43
namespace ns_BSParabolicCullingProcess_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSParabolicCullingProcess@@6B@ at BSParabolicCullingProcess_vftable, the vtable this teardown installs).
extern const void* BSParabolicCullingProcess_vftable;

// A BSParabolicCullingProcess: the culling-process base part (torn down by BSCullingProcess_dtor) up to +0x1a8, then two
// reference-counted pointers of its own.
struct BSParabolicCullingProcess
{
	const void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100;  // 0C8-107
	uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;  // 108-147
	uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;  // 148-187
	uint64_t unk188, unk190, unk198, unk1A0;                                  // 188-1A7
	NiPointer<NiRefObject> m_object1A8;  // 1A8
	uint64_t unk1B0, unk1B8, unk1C0, unk1C8, unk1D0;  // 1B0-1D7
	NiPointer<NiRefObject> m_object1D8;  // 1D8

	void BSParabolicCullingProcess_dtor();
	void BSCullingProcess_dtor();
};

// The destructor written out: installs the class's vtable, releases the pointers at +0x1d8 and +0x1a8, then the
// base part's teardown.
void BSParabolicCullingProcess::BSParabolicCullingProcess_dtor()
{
	m_vtable = &BSParabolicCullingProcess_vftable;
	m_object1D8.Release();
	m_object1A8.Release();
	BSCullingProcess_dtor();
}
}   // namespace ns_BSParabolicCullingProcess_dtor

// @f4 0x1429772b0  bsmain/BSParabolicCullingProcess.cpp:89
namespace ns_BSParabolicCullingProcess_Process {
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  NiCollisionObject* m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
class NiVisibleArray;
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  NiVisibleArray* m_pkVisibleSet;
  const NiCamera* m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
extern void BSCompoundFrustum_GetActivePlaneState(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool BSCompoundFrustum_Process_NiAVObject(BSCompoundFrustum *, NiAVObject *);
extern void BSCompoundFrustum_SetActivePlaneState(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
protected:
  char kRoomSharedMap[48];
  BSPortalGraphEntry* pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;
  NiAccumulator* spAccumulator;
  bool bRecurseToGeometry;

public:
  virtual void Process(NiAVObject *);
};


class BSParabolicCullingProcess : public BSCullingProcess {
  float fCameraRadius;
  NiAccumulator* spBackAccumulator;
  float kCameraPlane[4];
  NiBound kCameraBound;
  unsigned uiAppendState;

public:
  virtual void Process(NiAVObject *);
};
extern unsigned BSParabolicCullingProcess_TestParabolicCulling(BSParabolicCullingProcess *, const NiBound &);
extern void BSParabolicCullingProcess_DoParabolicCulling(BSParabolicCullingProcess *, NiAVObject *);

// src: PC_PDB_2019 0x1429772b0
void BSParabolicCullingProcess::Process(NiAVObject *apObject) {
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      BSCompoundFrustum_GetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      BSCompoundFrustum *frustum = pCompoundFrustum;
      if (frustum->bSkipViewFrustum) {
        if (BSCompoundFrustum_Process_NiAVObject(frustum, apObject)) BSParabolicCullingProcess_DoParabolicCulling(this, apObject);
      } else {
        unsigned state = BSParabolicCullingProcess_TestParabolicCulling(this, apObject->m_kWorldBound);
        if (state && BSCompoundFrustum_Process_NiAVObject(frustum, apObject)) {
          uiAppendState = state;
          apObject->methods->OnVisible(apObject, this);
          if (bUpdateAccumulateFlag) apObject->accumulated(true);
        } else if (bUpdateAccumulateFlag) apObject->accumulated(false);
      }
      BSCompoundFrustum_SetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
    } else {
      uiAppendState = 3;
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag) apObject->accumulated(true);
    }
  } else if (apObject->flag(11)) {
    uiAppendState = 3;
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag) apObject->accumulated(true);
  } else BSParabolicCullingProcess_DoParabolicCulling(this, apObject);
}
}   // namespace ns_BSParabolicCullingProcess_Process

// @f4 0x142977510  bsmain/BSParabolicCullingProcess.cpp:194
struct Worker { char fields[0x160]; char view; };
struct Hook { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void Apply(Worker*); };
struct Context;
struct Handler { void NiAVObject_Cull(Context*); };
struct Context {
 void* p0; void* p8; void* temporary; Worker* worker;
 char fields20[0x7c]; unsigned count; char fieldsa0[0xf0]; Hook* hook;
 void NiCullingProcess_SetFrustum(void*);
 void BSParabolicCullingProcess_Process(Worker* current,Handler* handler,void* replacement);
};
// src: ordered context save/invoke/restore structure corroborated by NiCullingProcess reference.
void Context::BSParabolicCullingProcess_Process(Worker* current,Handler* handler,void* replacement) {
 if(current && handler) {
  worker=current;
  NiCullingProcess_SetFrustum(&current->view);
  void* previous=0;
  count=0;
  if(replacement) { previous=temporary; temporary=replacement; }
  if(!temporary && hook)hook->Apply(current);
  handler->NiAVObject_Cull(this);
  if(replacement)temporary=previous;
 }
}

// @f4 0x1429775c0  bsmain/BSParabolicCullingProcess.cpp:233
namespace ns_BSParabolicCullingProcess_SetCamera {
// src: PC_PDB_2019 0x1429775c0

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

class NiMatrix3
{
public:
    float m_pfEntries[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_kRotate;
    NiPoint3 m_kTranslate;
    float m_fScale;
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& akNormal, const NiPoint3& akPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiRefObject
{
public:
    virtual void Unused();

    long m_uiRefCount;
};

class NiObjectNET : public NiRefObject
{
public:
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiCamera : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
        }
        return *this;
    }

    T* m_pObject;
};

class BSParabolicCullingProcess
{
public:
    void SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera);

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    NiCamera* spCamera;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned int unk98;
    unsigned int m_kPlanes_m_uiActivePlanes;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned long long unkC8;
    unsigned long long unkD0;
    unsigned long long unkD8;
    unsigned long long unkE0;
    unsigned long long unkE8;
    unsigned long long unkF0;
    unsigned long long unkF8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    float fCameraRadius;
    unsigned long long spBackAccumulator;
    NiPlane kCameraPlane;
    NiBound kCameraBound;
    unsigned int uiAppendState;
    unsigned int unk1d4;
    NiPointer<NiCamera> spOwnedCamera;
};

void BSParabolicCullingProcess::SetCamera(NiCamera* apCamera, float afRadius, bool abOwnCamera)
{
    spCamera = apCamera;

    if (abOwnCamera && spOwnedCamera.m_pObject == 0)
        spOwnedCamera = apCamera;

    kCameraPlane = NiPlane(NiPoint3(apCamera->m_kWorld.m_kRotate.m_pfEntries[0][0],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][1],
                                    apCamera->m_kWorld.m_kRotate.m_pfEntries[0][2]),
                           apCamera->m_kWorld.m_kTranslate);
    kCameraBound.m_kCenter = apCamera->m_kWorld.m_kTranslate;
    (&kCameraBound.m_fRadius)[0] = afRadius;
    fCameraRadius = afRadius;
    m_kPlanes_m_uiActivePlanes = 0;
    (void)apCamera->m_kWorld.m_kRotate.m_pfEntries[0][3];
}
}   // namespace ns_BSParabolicCullingProcess_SetCamera

// @f4 0x1429776a0  bsmain/BSParabolicCullingProcess.cpp:46
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x1a8.  src: reasoned name
struct Holder {
    char unknown000[0x1a8];
    RefObject* object;

    void BSParabolicCullingProcess_SetBackAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSParabolicCullingProcess_SetBackAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}

// @f4 0x1429776e0  bsmain/BSParabolicCullingProcess.cpp:260
namespace ns_BSParabolicCullingProcess_AppendVirtual {
class NiAVObject;

// src: reasoned. One of the two hemisphere cullers; vtable slot 45 processes an object.
class NiAccumulator {
public:
    virtual ~NiAccumulator();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void Process(NiAVObject* object);
};

// src: RTTI (.?AVBSParabolicCullingProcess@@); fields from this function
class NiVisibleArray;
class NiCamera;
class BSPortalGraphEntry;
class BSCompoundFrustum;
class BSParabolicCullingProcess {
public:
    virtual ~BSParabolicCullingProcess();

    void* unk008;
    NiVisibleArray* m_pkVisibleSet;
    NiCamera* m_pkCamera;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* kRoomSharedMap_pTerminator;
    void* unk140;
    void* kRoomSharedMap_pTable;
    BSPortalGraphEntry* pPortalGraphEntry;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    BSCompoundFrustum* pCompoundFrustum;
    NiAccumulator* frontCuller;   // 190
    void* unk198;
    void* unk1A0;
    NiAccumulator* backCuller;    // 1A8
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    uint32_t hemispheres;                     // 1D0 (1 front, 2 back, 3 both)
};

// src: RTTI (slot 27 of BSParabolicCullingProcess's vtable) and a reasoned name. Hands the object to the front and/or
// back hemisphere culler, as the process is set up.
void Process(BSParabolicCullingProcess* process, NiAVObject* kVisible)
{
    if (process->hemispheres == 1 || process->hemispheres == 3) {
        if (process->frontCuller) {
            process->frontCuller->Process(kVisible);
        }
    }
    if (process->hemispheres == 2 || process->hemispheres == 3) {
        if (process->backCuller) {
            process->backCuller->Process(kVisible);
        }
    }
}
}   // namespace ns_BSParabolicCullingProcess_AppendVirtual

// @f4 0x142977750  bsmain/BSParabolicCullingProcess.cpp:289
namespace ns_BSParabolicCullingProcess_DoParabolicCulling {
extern "C" int BSParabolicCullingProcess_TestParabolicCulling(void* self, void* arg);



extern "C" void BSParabolicCullingProcess_DoParabolicCulling(BSParabolicCullingProcess* self, NiAVObject* apObject)
{
    int result = BSParabolicCullingProcess_TestParabolicCulling(self, reinterpret_cast<uint8_t*>(apObject) + 0xb0);
    self->uiAppendState = result;
    if (result != 0) {
        void** vtable = *reinterpret_cast<void***>(apObject);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[0x1c8 / 8]);
        fn(apObject, self);
        if (self->bUpdateAccumulateFlag != 0) {
            apObject->m_uFlags |= 0x40000000000ULL;
        }
    }
}
}   // namespace ns_BSParabolicCullingProcess_DoParabolicCulling

// @f4 0x142977870  bsmain/BSParabolicCullingProcess.cpp:343
namespace ns_BSParabolicCullingProcess_TestBaseVisibility_BSOcclusionPlane {
// The two-float extent pair stored at offset 0x60 of the input record.
struct Extents { float first, second; };

// Input record, reconstructed from the field offsets this function reads.
struct CullInput {
    char reserved0[0x10];
    float position[3];       // 0x10
    char reserved1[0x44];    // up to 0x60
    Extents extents;         // 0x60
};

// The bounding sphere handed to the next culling stage.
struct CullSphere {
    float x, y, z;
    float radius;
};

struct CullVtable {
    void* slots[31];
    void (*accept)(void*, const CullSphere&);
};

// BSParabolicCullingProcess.  src: RTTI (class key ??_R0?AVBSParabolicCullingProcess@@@8,
// vtable ??_7BSParabolicCullingProcess@@6B@); this is virtual slot 30.
struct BSParabolicCullingProcess {
    CullVtable* vtable;

    void Process(const CullInput* input);
};

// Take the larger of the two extents as the sphere radius.
static inline float largerExtent(Extents e) {
    return e.first > e.second ? e.first : e.second;
}

void BSParabolicCullingProcess::Process(const CullInput* aPlane) {
    float radius = largerExtent(aPlane->extents);

    CullSphere kbound;
    kbound.x = aPlane->position[0];
    kbound.y = aPlane->position[1];
    kbound.z = aPlane->position[2];
    kbound.radius = radius;

    vtable->accept(this, kbound);
}
}   // namespace ns_BSParabolicCullingProcess_TestBaseVisibility_BSOcclusionPlane

// @f4 0x1429778e0  bsmain/BSParabolicCullingProcess.cpp:357
namespace ns_BSParabolicCullingProcess_TestBaseVisibility_BSMultiBound {
// src: modding community (NiPoint3); the query block is a reasoned layout (a point and a zeroed word)
struct ParabolicPoint3 {
    float x;
    float y;
    float z;
};

struct ParabolicQuery {
    ParabolicPoint3 center;  // 00
    uint32_t unk0C;          // 0C (zeroed)
};

extern ParabolicPoint3 NiPoint3_ZERO;  // the point every query starts from

// src: modding community (NiAVObject: slot 46 fills the query block)
class BSMultiBoundShape {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Slot42();
    virtual void Slot43();
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual void GetNiBound(ParabolicQuery& query);  // slot 46
};

// src: reasoned layout from this function: the argument, its object at +0x18
struct BSMultiBound {
    uint8_t unk00[0x18];
    BSMultiBoundShape* spShape;  // 18
};

// src: RTTI (.?AVBSParabolicCullingProcess@@, a BSCullingProcess); slot 31 takes the query
class BSParabolicCullingProcess {
public:
    virtual void GetRTTI();
    virtual void Slot01();
    virtual void Slot02();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void AppendVirtual();
    virtual void AppendNonAccum();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31(ParabolicQuery& query);  // slot 31
};

// src: RTTI (slot 29 of BSParabolicCullingProcess's vtable); the function's name is not known. Builds the argument
// object's query block from the start point (slot 46) and hands it to the process's slot 31.
void BSParabolicCullingProcess_TestBaseVisibility_BSMultiBound(BSParabolicCullingProcess* process, BSMultiBound& aBound)
{
    ParabolicQuery kbound;
    kbound.unk0C = 0;
    kbound.center.x = NiPoint3_ZERO.x;
    kbound.center.y = NiPoint3_ZERO.y;
    kbound.center.z = NiPoint3_ZERO.z;
    aBound.spShape->GetNiBound(kbound);
    process->Slot31(kbound);
}
}   // namespace ns_BSParabolicCullingProcess_TestBaseVisibility_BSMultiBound

// @f4 0x142977a40
namespace ns_BSParabolicCullingProcess_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A reference-counted object released through its second virtual.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

inline void ReleaseReference(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }
}

struct BSParabolicCullingProcess;
void BSCullingProcess_dtor(BSParabolicCullingProcess* process);

extern const void* BSParabolicCullingProcess_vftable[];

// src: RTTI (class name from the vtable)
struct BSParabolicCullingProcess
{
    const void* const* vtable;  // 000

    // A held reference at a byte offset into the object (the members between are not modelled).
    NiRefObject*& GetMember(uint32_t offset) { return *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(this) + offset); }

    BSParabolicCullingProcess* BSParabolicCullingProcess_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: releases the two held references, runs the base destructor and frees the block on bit 0.
BSParabolicCullingProcess* BSParabolicCullingProcess::BSParabolicCullingProcess_scalar_deleting_dtor(uint32_t flags)
{
    vtable = BSParabolicCullingProcess_vftable;
    ReleaseReference(GetMember(0x1d8));
    ReleaseReference(GetMember(0x1a8));
    BSCullingProcess_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSParabolicCullingProcess_scalar_deleting_dtor

// @f4 0x142977ae0  bsmain/BSParabolicCullingProcess.h:44
namespace ns_BSParabolicCullingProcess_GetRTTI {
extern char BSParabolicCullingProcess_ms_RTTI;

char *BSParabolicCullingProcess_GetRTTI() { return &BSParabolicCullingProcess_ms_RTTI; }
}   // namespace ns_BSParabolicCullingProcess_GetRTTI

// @f4 0x142b51550  bsmain/BSParabolicCullingProcess.cpp:34
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSParabolicCullingProcess_ms_RTTI;
extern TypeInfo BSCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSParabolicCullingProcess type by name.  src: STRING "BSParabolicCullingProcess"
void init_BSParabolicCullingProcess_ms_RTTI()
{
    NiRTTI_ctor(&BSParabolicCullingProcess_ms_RTTI, "BSParabolicCullingProcess", &BSCullingProcess_ms_RTTI);
}

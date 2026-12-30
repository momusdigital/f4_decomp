// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"
#include "NiPointer.h"

// @f4 0x142826550  bsshader/shaders/BSLightingShaderMaterial.cpp:760
namespace ns_BSLightingShaderMaterialBase_LoadTextureSet {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};
struct BSNonReentrantSpinLock {
  long lLock;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
  }
};

class NiTexture : public NiRefObject {};
class BSTextureSet : public NiRefObject {};


namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase;
template <class T> class EntryDB;
template <class D, class DB> struct EntryDBTraits {
  struct CArgs;
};
struct EntryBase {
  unsigned int uiFile, uiExt, uiDir;
  unsigned int Ctrl;
  void *pStream;
};
template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
};
template <class E> class EntryQueue {
public:
  unsigned __int64 lock;
  E *head;
  E **tail;
  void Push(E *apEntry);
};
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
} // namespace BSResource
typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct TextureDBState {
  unsigned char precedingState[0x22700];
  struct {
    BSResource::EntryQueue<TextureEntry> Buckets[64];
    volatile unsigned int uiStep;
    void Push(TextureEntry *apEntry, unsigned int auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 63;
      Buckets[auiStepDelay].Push(apEntry);
    }
  } ReleaseQueueData;
};
extern TextureDBState *BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() {
    if (pEntry) {
      E *released = pEntry;
      TextureDBState *state = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
      if (EntryDBBaseUtil::ReleaseEntryAction(released))
        state->ReleaseQueueData.Push(released, 63);
    }
  }
};
} // namespace BSResource
typedef BSResource::RHandleType<TextureEntry,
                                BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

extern NiTexture *BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern bool bAllowTexturePrefetch;

class BSShaderMaterial {
public:
  virtual void v00();
  virtual void Create();
  virtual void CopyMembers();
  virtual void ComputeCRC32();
  virtual void GetDefault();
  virtual void GetFeature();
  virtual void GetType();
  virtual void ReceiveValuesFromRootMaterial();
  virtual void DoIsCopy();
  virtual void v09();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  unsigned char pad08[0x30];
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
  virtual void PrefetchTextures(TextureHandle *apHandles,
                                BSTextureSet *apTextureSet);
  virtual void LoadPrefetchedTextures(BSTextureSet *apTextureSet,
                                      TextureHandle *apHandles);
  virtual void OnLoadTextureSet(BSTextureSet *apTextureSet);
  float kSpecularColor[4];
  NiPointer<NiTexture> spDiffuseTexture;
  NiPointer<NiTexture> spNormalTexture;
  NiPointer<NiTexture> spRimSoftLightingTexture;
  NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
  NiPointer<NiTexture> spLookupTexture;
  int eTextureClampMode;
  NiPointer<BSTextureSet> spTextureSet;
  float fMaterialAlpha;
  float fRefractionPower;
  float fSmoothness;
  float fSpecularColorScale;
  float fFresnelPower;
  float fWetnessControl_SpecScale;
  float fWetnessControl_SpecPowerScale;
  float fWetnessControl_SpecMin;
  float fWetnessControl_EnvMapScale;
  float fWetnessControl_FresnelPower;
  float fWetnessControl_Metalness;
  float fSubSurfaceLightRolloff;
  float fRimLightPower;
  float fBackLightPower;
  float fLookupScale;
  BSNonReentrantSpinLock LoadTextureSetLock;
  void LoadTextureSet(const char *apcFilename, BSTextureSet *apTextureSet,
                      bool abDoXenonSpecularCheck);
};

// src: PC_PDB_2019 0x142826550
void BSLightingShaderMaterialBase::LoadTextureSet(const char *apcFilename,
                                                  BSTextureSet *apTextureSet,
                                                  bool abDoXenonSpecularCheck) {
  BSAutoLock<BSNonReentrantSpinLock> lock(LoadTextureSetLock);
  if (spDiffuseTexture == BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject || !spDiffuseTexture) {
    if (apTextureSet)
      spTextureSet = apTextureSet;
    BSTextureSet *pTextureSet = spTextureSet;
    if (pTextureSet) {
      if (bAllowTexturePrefetch) {
        TextureHandle hprefetchTextures[10];
        PrefetchTextures(hprefetchTextures, pTextureSet);
        LoadPrefetchedTextures(pTextureSet, hprefetchTextures);
      } else {
        OnLoadTextureSet(pTextureSet);
      }
    }
  }
}
}   // namespace ns_BSLightingShaderMaterialBase_LoadTextureSet

// @f4 0x1428272e0  bsshader/shaders/BSLightingShaderMaterial.cpp:956
namespace ns_BSLightingShaderMaterial_Create {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class ShaderMaterialBase_BSLightingShaderMaterialBase_ctor
{
public:
    ShaderMaterialBase_BSLightingShaderMaterialBase_ctor() throw();
    virtual void Dummy();
    char data[0xB8];
};

class BSLightingShaderMaterial : public ShaderMaterialBase_BSLightingShaderMaterialBase_ctor
{
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    BSLightingShaderMaterial() throw() {}
    virtual void Dummy() {}

    static BSLightingShaderMaterial* Create();
};

BSLightingShaderMaterial* BSLightingShaderMaterial::Create()
{
    ScopedMemoryContext context(0x1A);
    return new BSLightingShaderMaterial();
}
}   // namespace ns_BSLightingShaderMaterial_Create

// @f4 0x1428282d0  bsshader/shaders/BSLightingShaderMaterial.cpp:1678
namespace ns_BSLightingShaderMaterialGlowmap_Create {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialGlowmap@@6B@ at BSLightingShaderMaterialGlowmap_vftable, the vtable the inlined constructor installs).
extern void* BSLightingShaderMaterialGlowmap_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

// A BSLightingShaderMaterialGlowmap (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct GlowmapMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	GlowmapMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &BSLightingShaderMaterialGlowmap_vftable;
		m_objectC0.m_object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
		NiRefObject* object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
GlowmapMaterialNew* BSLightingShaderMaterialGlowmap_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(GlowmapMaterialNew), 0, false);
	return new (memory) GlowmapMaterialNew;
}
}   // namespace ns_BSLightingShaderMaterialGlowmap_Create

// @f4 0x142828650  bsshader/shaders/BSLightingShaderMaterial.cpp:1876
namespace ns_BSLightingShaderMaterialParallax_Create {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialParallax@@6B@ at BSLightingShaderMaterialParallax_vftable, the vtable the inlined constructor installs).
extern void* BSLightingShaderMaterialParallax_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultHeightMap_m_pObject;

// A BSLightingShaderMaterialParallax (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct ParallaxMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	ParallaxMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &BSLightingShaderMaterialParallax_vftable;
		m_objectC0.m_object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
		NiRefObject* object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
ParallaxMaterialNew* BSLightingShaderMaterialParallax_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(ParallaxMaterialNew), 0, false);
	return new (memory) ParallaxMaterialNew;
}
}   // namespace ns_BSLightingShaderMaterialParallax_Create

// @f4 0x142828f80  bsshader/shaders/BSLightingShaderMaterial.cpp:2377
namespace ns_BSLightingShaderMaterialDismemberment_Create {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialDismemberment@@6B@ at BSLightingShaderMaterialDismemberment_vftable, the vtable the inlined constructor installs).
extern void* BSLightingShaderMaterialDismemberment_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultHeightMap_m_pObject;

// A BSLightingShaderMaterialDismemberment (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct DismembermentMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	DismembermentMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &BSLightingShaderMaterialDismemberment_vftable;
		m_objectC0.m_object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
		NiRefObject* object = BSGraphics_gState_pDefaultHeightMap_m_pObject;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
DismembermentMaterialNew* BSLightingShaderMaterialDismemberment_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(DismembermentMaterialNew), 0, false);
	return new (memory) DismembermentMaterialNew;
}
}   // namespace ns_BSLightingShaderMaterialDismemberment_Create

// @f4 0x1428293a0  bsshader/shaders/BSLightingShaderMaterial.cpp:2600
namespace ns_BSLightingShaderMaterialFace_Create {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


// The base part (0xc0 bytes): its copy BSLightingShaderMaterialBase_CopyMembers copies the words at +0xc to +0x2c (through BSShaderMaterial_CopyMembers), the
// counted pointers at +0x48 to +0x68 and +0x78, and the words at +0x38 to +0x40, +0x70 and +0x80 to +0xb8.
struct CountedCopyBase
{
	void* m_unk00;  // 00
	int m_unk08;  // 08
	int m_unk0c;  // 0c
	int m_unk10;  // 10
	int m_unk14;  // 14
	int m_unk18;  // 18
	int m_unk1c;  // 1c
	int m_unk20;  // 20
	int m_unk24;  // 24
	int m_unk28;  // 28
	int m_unk2c;  // 2c
	void* m_unk30;  // 30
	int m_unk38;  // 38
	int m_unk3c;  // 3c
	int m_unk40;  // 40
	int m_unk44;  // 44
	NiPointer<NiRefObject> m_object48;  // 48
	NiPointer<NiRefObject> m_object50;  // 50
	NiPointer<NiRefObject> m_object58;  // 58
	NiPointer<NiRefObject> m_object60;  // 60
	NiPointer<NiRefObject> m_object68;  // 68
	int m_unk70;  // 70
	int m_unk74;  // 74
	NiPointer<NiRefObject> m_object78;  // 78
	int m_unk80;  // 80
	int m_unk84;  // 84
	int m_unk88;  // 88
	int m_unk8c;  // 8c
	int m_unk90;  // 90
	int m_unk94;  // 94
	int m_unk98;  // 98
	int m_unk9c;  // 9c
	int m_unka0;  // a0
	int m_unka4;  // a4
	int m_unka8;  // a8
	int m_unkac;  // ac
	int m_unkb0;  // b0
	int m_unkb4;  // b4
	int m_unkb8;  // b8
	int m_unkbc;  // bc

	void BSLightingShaderMaterialBase_CopyMembers(const CountedCopyBase& a_other);
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// src: RTTI (??_7BSLightingShaderMaterialFace@@6B@ at BSLightingShaderMaterialFace_vftable, the vtable the inlined constructor installs).
extern void* BSLightingShaderMaterialFace_vftable;

// The default texture (a counted object held in a global).
extern NiRefObject* BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;

// A BSLightingShaderMaterialFace (0xc8 bytes): the base material part (built by BSLightingShaderMaterialBase_ctor), then one counted
// texture pointer at +0xc0. The constructor is inline here (its out-of-line copy is a separate function).
struct FaceMaterialNew : CountedCopyBase
{
	NiPointer<NiRefObject> m_objectC0;  // c0

	void BSLightingShaderMaterialBase_ctor();

	FaceMaterialNew()
	{
		BSLightingShaderMaterialBase_ctor();
		m_unk00 = &BSLightingShaderMaterialFace_vftable;
		m_objectC0.m_object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
		NiRefObject* object = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_objectC0.m_object = object;
	}
};

// The class's Create: allocates the material from the memory manager (set up first if needed) and constructs it
// in place; null when the allocation fails.
FaceMaterialNew* BSLightingShaderMaterialFace_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(FaceMaterialNew), 0, false);
	return new (memory) FaceMaterialNew;
}
}   // namespace ns_BSLightingShaderMaterialFace_Create

// @f4 0x142b4b8a0  bsshader/shaders/BSLightingShaderMaterial.cpp:49
namespace ns_init_bDefaultLandscape_WetnessControl_UseScreenSpaceReflections {
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);
}   // namespace ns_init_bDefaultLandscape_WetnessControl_UseScreenSpaceReflections

// @f4 0x142c091d0
// src: PC_PDB_2019 0x142b4b8a0: bDefaultLandscape_WetnessControl_UseScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b4b8a0 and its atexit
// destructor 0x142c091d0.
SettingT<INISettingCollection> bDefaultLandscape_WetnessControl_UseScreenSpaceReflections("bDefaultLandscape_WetnessControl_UseScreenSpaceReflections", true);

// @f4 0x142c09210
// src: PC_PDB_2019 0x142b4b900: fDefaultLandscape_WetnessControl_EnvMapScale. One definition, two functions: its dynamic initializer 0x142b4b900 and its atexit
// destructor 0x142c09210.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);

// @f4 0x142c09250
// src: PC_PDB_2019 0x142b4b970: fDefaultLandscape_WetnessControl_FresnelPower. One definition, two functions: its dynamic initializer 0x142b4b970 and its atexit
// destructor 0x142c09250.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);

// @f4 0x142c09290
// src: PC_PDB_2019 0x142b4b9e0: fDefaultLandscape_WetnessControl_Metalness. One definition, two functions: its dynamic initializer 0x142b4b9e0 and its atexit
// destructor 0x142c09290.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);

// @f4 0x142c092d0
// src: PC_PDB_2019 0x142b4ba50: fDefaultLandscape_WetnessControl_SpecMin. One definition, two functions: its dynamic initializer 0x142b4ba50 and its atexit
// destructor 0x142c092d0.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);

// @f4 0x142c09310
// src: PC_PDB_2019 0x142b4bac0: fDefaultLandscape_WetnessControl_SpecPowerScale. One definition, two functions: its dynamic initializer 0x142b4bac0 and its atexit
// destructor 0x142c09310.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);

// @f4 0x142c09350
// src: PC_PDB_2019 0x142b4bb30: fDefaultLandscape_WetnessControl_SpecScale. One definition, two functions: its dynamic initializer 0x142b4bb30 and its atexit
// destructor 0x142c09350.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);

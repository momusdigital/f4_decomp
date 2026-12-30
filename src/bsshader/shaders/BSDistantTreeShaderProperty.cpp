// Functions of bsshader/shaders/BSDistantTreeShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"
#include "types/NiCloningProcess.h"
#include "types/BSRenderPass.h"

// @f4 0x142888ef0  bsshader/shaders/BSDistantTreeShaderProperty.cpp:79
namespace ns_BSDistantTreeShaderProperty_CreateClone {
// BSDistantTreeShaderProperty::CreateClone
// src: PC_PDB_2019 0x142888ef0



template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { // Q14:
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer<T>& operator=(T* pObject) throw() { // Q14:
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer<T>& operator=(const NiPointer<T>& ptr) throw() { // Q14:
        T* pOld = m_pObject;
        T* pNew = ptr.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

protected:
    T* m_pObject;
};

class NiObject {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* p) {
        MemoryManager::Instance().Deallocate(p, false);
    }

    virtual void _dtorSlot0();
    virtual void DeleteThis() throw(); // Q14:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void IncRefCount() throw() { // Q14:
        _InterlockedIncrement(&m_uiRefCount);
    }

    unsigned int DecRefCount() throw() { // Q14:
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (!uiCount) {
            DeleteThis();
        }
        return uiCount;
    }

    unsigned int m_uiRefCount;
    uint32_t pad_0c;
};

class NiSourceTexture : public NiObject {
};

class BSShaderProperty : public NiObject {
public:
    BSShaderProperty() throw(); // Q14:
    void CopyMembers(BSShaderProperty* pDest, NiCloningProcess& kCloning);

    uint8_t pad_10[0x60];
};

class BSDistantTreeShaderProperty : public BSShaderProperty {
public:
    BSDistantTreeShaderProperty() throw() { // Q14:
        m_uiType = 0x4b;
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = 0;
        }
        m_pRenderPass = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(BSDistantTreeShaderProperty* pDest, NiCloningProcess& kCloning) {
        BSShaderProperty::CopyMembers(pDest, kCloning);
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = pDest->m_spTextures[i];
        }
    }

    uint32_t m_uiType;
    NiPointer<NiSourceTexture> m_spTextures[1];
    BSRenderPass* m_pRenderPass;
};

NiObject* BSDistantTreeShaderProperty::CreateClone(NiCloningProcess& arCloneData) {
    BSDistantTreeShaderProperty* pClone = new BSDistantTreeShaderProperty();
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace ns_BSDistantTreeShaderProperty_CreateClone

// @f4 0x142888ff0  bsshader/shaders/BSDistantTreeShaderProperty.cpp:90
namespace ns_BSDistantTreeShaderProperty_CopyMembers {
// The engine's reference-counted base object.  src: modding community
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer to a reference-counted object.  src: modding community
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    T* object;
};

struct CopyBase;
void BSShaderProperty_CopyMembers(CopyBase* target, const CopyBase* source);

// A copyable object with a counted pointer at 0x78.
struct BSDistantTreeShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    NiPointer<NiRefObject> shared;
    void CopyMembers(const BSDistantTreeShaderProperty* source);
};

// Copies the base part, then shares other's counted object.
void BSDistantTreeShaderProperty::CopyMembers(const BSDistantTreeShaderProperty* pDest) {
    BSShaderProperty_CopyMembers(reinterpret_cast<CopyBase*>(this), reinterpret_cast<const CopyBase*>(pDest));
    shared = pDest->shared;
}
}   // namespace ns_BSDistantTreeShaderProperty_CopyMembers

// @f4 0x1428890b0  bsshader/shaders/BSDistantTreeShaderProperty.cpp:40
namespace ns_BSDistantTreeShaderProperty_dtor {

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

// src: RTTI (??_7BSDistantTreeShaderProperty@@6B@ at BSDistantTreeShaderProperty_vftable, the vtable this teardown installs).
extern const void* BSDistantTreeShaderProperty_vftable;

// A BSDistantTreeShaderProperty: the shader-property base part (torn down by BSShaderProperty_dtor) up to +0x78, then a
// reference-counted pointer of its own.
struct BSDistantTreeShaderProperty
{
	const void* m_vtable;  // 00
	uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;  // 08-3F
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;  // 40-77
	NiPointer<NiRefObject> m_object78;  // 78

	void* BSDistantTreeShaderProperty_dtor();
	void* BSShaderProperty_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x78 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSDistantTreeShaderProperty::BSDistantTreeShaderProperty_dtor()
{
	m_vtable = &BSDistantTreeShaderProperty_vftable;
	NiRefObject* old = m_object78.m_object;
	if (old) {
		m_object78.m_object = 0;
		old->DecRefCount();
	}
	m_object78.Release();
	return BSShaderProperty_dtor();
}
}   // namespace ns_BSDistantTreeShaderProperty_dtor

// @f4 0x142889120  bsshader/shaders/BSDistantTreeShaderProperty.cpp:50
namespace ns_BSDistantTreeShaderProperty_QShader {
class BSDistantTreeShaderProperty;

unsigned int BSDistantTreeShaderProperty_QShader(const BSDistantTreeShaderProperty*)
{
    return 2u;
}
}   // namespace ns_BSDistantTreeShaderProperty_QShader

// @f4 0x142889130  bsshader/shaders/BSDistantTreeShaderProperty.cpp:107
namespace ns_BSDistantTreeShaderProperty_SetupGeometry {
class BSDistantTreeShaderProperty;

bool BSDistantTreeShaderProperty_SetupGeometry(const BSDistantTreeShaderProperty*)
{
    return true;
}
}   // namespace ns_BSDistantTreeShaderProperty_SetupGeometry

// @f4 0x142889140  bsshader/shaders/BSDistantTreeShaderProperty.cpp:114
namespace ns_BSDistantTreeShaderProperty_GetRenderPasses {

struct RenderPassArray {
    BSRenderPass* pPassList;

    BSRenderPass* BSShaderProperty_RenderPassArray_Add(void* technique, void* property, void* geometry, uint32_t passEnum, bool flag,
                                void* lightA, void* lightB, void* lightC, void* lightD);
};

extern void* BSDistantTreeShader_pInstance;

struct BSDistantTreeShaderProperty {
    const void* const* vtable;
    uint8_t unk08[0x30];
    RenderPassArray renderPasses;  // 38

    RenderPassArray* BSShaderProperty_GetSilhouetteRenderPass(void* geometry);
    RenderPassArray* GetRenderPasses(void* geometry, uint32_t renderMode);
};

// Builds the render pass list for the given render mode.
RenderPassArray* BSDistantTreeShaderProperty::GetRenderPasses(void* apGeom, uint32_t auiRenderMode)
{
    if (auiRenderMode - 13 <= 4)
        return 0;
    if (auiRenderMode - 22 <= 1)
        return BSShaderProperty_GetSilhouetteRenderPass(apGeom);
    if (renderPasses.pPassList == 0)
        renderPasses.BSShaderProperty_RenderPassArray_Add(BSDistantTreeShader_pInstance, this, apGeom, 0, false, 0, 0, 0, 0)->eAccumulationHint = 8;
    return &renderPasses;
}
}   // namespace ns_BSDistantTreeShaderProperty_GetRenderPasses

// @f4 0x1428891c0  bsshader/shaders/BSDistantTreeShaderProperty.cpp:139
namespace ns_BSDistantTreeShaderProperty_GetRenderDepthPass {
class BSGeometry;
extern void* BSDistantTreeShader_pInstance;

extern void* BSRenderPass_operator_new(int size);
extern void* BSRenderPass_ctor_BSShader(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);

class NiExtraDataContainer;
class BSRenderPass;
class BSDistantTreeShaderProperty {
public:
    void* GetRenderDepthPass(BSGeometry* param);

    void* unk00; void* unk08; void* unk10; void* unk18;
    NiExtraDataContainer* pExtra; void* unk28; void* unk30; void* unk38;
    BSRenderPass* kDebugRenderPassList_pPassList; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* property;
};

void* BSDistantTreeShaderProperty::GetRenderDepthPass(BSGeometry* apGeom)
{
    if (property == nullptr)
    {
        void* object = BSRenderPass_operator_new(0x58);
        property = object ? BSRenderPass_ctor_BSShader(object, BSDistantTreeShader_pInstance, this, apGeom, 1, false, nullptr) : object;
    }
    return property;
}
}   // namespace ns_BSDistantTreeShaderProperty_GetRenderDepthPass

// @f4 0x142889250  bsshader/shaders/BSDistantTreeShaderProperty.cpp:154
namespace ns_BSDistantTreeShaderProperty_ForEachTexture {
struct TextureResource;

class ForEachVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct BSDistantTreeShaderProperty {
    char reserved[0x78];
    TextureResource* textures[1];
};

void BSDistantTreeShaderProperty_ForEachTexture(BSDistantTreeShaderProperty* property, ForEachVisitor* arVisitor) {
    for (int index = 0; index < 1; ++index) {
        if (arVisitor->Visit(property->textures[index]) <= 0) {
            break;
        }
    }
}
}   // namespace ns_BSDistantTreeShaderProperty_ForEachTexture

// @f4 0x1428892a0
namespace ns_BSDistantTreeShaderProperty_scalar_deleting_dtor {
extern const void* const BSDistantTreeShaderProperty_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);
void BSShaderProperty_dtor(void* object);

struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSDistantTreeShaderProperty
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    NiRefObject* spTexture;
};

void* BSDistantTreeShaderProperty_scalar_deleting_dtor(BSDistantTreeShaderProperty* object, uint32_t flags)
{
    object->vtable = BSDistantTreeShaderProperty_vftable;

    NiRefObject* first = object->spTexture;
    if (first)
    {
        object->spTexture = 0;
        long count0 = _InterlockedDecrement(&first->m_uiRefCount);
        if (count0 == 0)
            first->DeleteThis();
    }

    NiRefObject* second = object->spTexture;
    if (second && _InterlockedDecrement(&second->m_uiRefCount) == 0)
        second->DeleteThis();

    BSShaderProperty_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSDistantTreeShaderProperty_scalar_deleting_dtor

// @f4 0x142889340  bsshader/shaders/BSDistantTreeShaderProperty.h:49
namespace ns_BSDistantTreeShaderProperty_GetBaseTexture {
class NiTexture;
class BSDistantTreeShaderProperty;

void *BSDistantTreeShaderProperty_GetBaseTexture(const BSDistantTreeShaderProperty *property)
{
    return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(property) + 0x78);
}
}   // namespace ns_BSDistantTreeShaderProperty_GetBaseTexture

// @f4 0x142889350  bsshader/shaders/BSDistantTreeShaderProperty.h:29
class NiRTTI;
class BSDistantTreeShaderProperty;
extern const NiRTTI BSDistantTreeShaderProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSDistantTreeShaderProperty_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDistantTreeShaderProperty_GetRTTI(const BSDistantTreeShaderProperty*)
{
    return &BSDistantTreeShaderProperty_ms_RTTI;
}

// @f4 0x142889360  bsshader/shaders/BSDistantTreeShaderProperty.h:52
struct Object
{
    void* BSDistantTreeShaderProperty_GetTexture(uint32_t index) const;

    uint8_t unk00[0x78];
    void* items[1]; // 0x78
};

// Returns the item at the index.
void* Object::BSDistantTreeShaderProperty_GetTexture(uint32_t index) const
{
    return items[index];
}

// @f4 0x142889370  bsshader/BSShaderManager.h:644
// True for the values 22 and 23.
bool BSShaderManager_IsSilhouetteRenderMode(uint32_t value)
{
    return value - 22 <= 1;
}

// @f4 0x142b4e330  bsshader/shaders/BSDistantTreeShaderProperty.cpp:22
namespace ns_init_BSDistantTreeShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDistantTreeShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantTreeShaderProperty type by name.  src: STRING "BSDistantTreeShaderProperty"
void init_BSDistantTreeShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSDistantTreeShaderProperty_ms_RTTI, "BSDistantTreeShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSDistantTreeShaderProperty_ms_RTTI

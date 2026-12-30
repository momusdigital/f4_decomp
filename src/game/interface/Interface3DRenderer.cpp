// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include <functional>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <new>
#include "shared/CountedList.h"
#include "shared/NiColorA.h"
#include "shared/NiFrustum.h"
#include "shared/RefBase.h"
#include "shared/Texture.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "shared/NiTObjectArray.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/Vector3.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceManager.h"
#include "types/NiCamera.h"
#include "types/BSGeometry.h"
#include "types/ShadowSceneNode.h"
#include "types/OldScreenEffectControl.h"
#include "types/UI.h"
#include "types/NiAlphaProperty.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiTimeController.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "enums/BSGraphics.h"
#include "enums/BSVisit.h"
#include "types/NiPick.h"

// @f4 0x140ae5890  game/interface/Interface3DRenderer.cpp:225
namespace ns_Interface3D_Renderer_KillSDM {
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
namespace BSGraphics {
class RenderTargetManager {
public:
    void SetRenderTargetPersistency(int target, bool persistent);
};
}
namespace Interface3D {
class Renderer {
public:
    static void KillSDM();
    static void operator delete(void* ptr) { MemoryManager::GetSingleton().Deallocate(ptr, false); }
private:
    ~Renderer();
};
}
extern BSReadWriteLock Interface3D_RenderersRWLock;
extern int Interface3D_uiDebugModeTarget;
extern NiRefObject* Interface3D_spOffscreenMenuDebugModeGeom;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSTArrayHeapAllocator Interface3D_Renderers;
extern unsigned int Interface3D_Renderer_Create_data;

void Interface3D::Renderer::KillSDM() // src: PC_PDB_2019 0x140ae5890
{
    Interface3D_RenderersRWLock.LockForWrite();
    if (Interface3D_spOffscreenMenuDebugModeGeom) {
        BSGraphics_gRenderTargetManager.SetRenderTargetPersistency(Interface3D_uiDebugModeTarget, false);
        NiRefObject* object = Interface3D_spOffscreenMenuDebugModeGeom;
        if (object) {
            Interface3D_spOffscreenMenuDebugModeGeom = 0;
            object->DecRefCount();
        }
    }
    Interface3D_RenderersRWLock.LockForRead();
    for (unsigned int i = 0; i < Interface3D_Renderer_Create_data; ++i) {
        Renderer* renderer = static_cast<Renderer**>(Interface3D_Renderers.data)[i];
        delete renderer;
    }
    Interface3D_RenderersRWLock.UnlockRead();
    if (Interface3D_Renderers.data) {
        Interface3D_Renderers.Deallocate();
        Interface3D_Renderer_Create_data = 0;
    }
    Interface3D_RenderersRWLock.UnlockWrite();
}
}   // namespace ns_Interface3D_Renderer_KillSDM

// @f4 0x140ae59b0  game/interface/Interface3DRenderer.cpp:238
namespace ns_Interface3D_Renderer_Create {

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

struct Renderer {
    uint8_t unk00[0x74];
    uint32_t u74;
};

struct ArrAe59b0;
struct MsgAe59b0 {
    void* vt;
    ArrAe59b0* arr;
    MsgAe59b0(void* v, ArrAe59b0* a) : vt(v), arr(a) {}
};

extern int32_t BSTArrayBase_AddUninitialized(uint32_t* pCount, MsgAe59b0* msg, uint32_t cap, uint32_t stride);

struct ArrAe59b0 {
    Renderer** data;
    uint32_t cap;
    uint32_t unk;
    uint32_t count;
    uint32_t unk14;
};

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern ArrAe59b0 Interface3D_Renderers;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* mm, uint32_t* pId);
extern void* MemoryManager_Allocate(void* mm, size_t sz, uint32_t align, uint8_t flag);
extern Renderer* Interface3D_Renderer_GetByName(void* arg1);
extern Renderer* Interface3D_Renderer_ctor(void* mem, void* arg1, float fArg3, uint8_t bArg4);

// src: PC_PDB_2019 0x140ae59b0
Renderer* LocalFn(void* astrName, uint32_t aeDepth, float aFOV, uint8_t aAlwaysRenderWhenEnabled) {
    BSReadWriteLock_LockForWrite(&Interface3D_RenderersRWLock);
    Renderer* res = Interface3D_Renderer_GetByName(astrName);
    if (!res) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x248, 0, 0);
        res = mem ? Interface3D_Renderer_ctor(mem, astrName, aFOV, aAlwaysRenderWhenEnabled) : 0;
        MsgAe59b0 msg(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &Interface3D_Renderers);
        int32_t idx = BSTArrayBase_AddUninitialized(&Interface3D_Renderers.count, &msg, Interface3D_Renderers.cap, 8);
        if (idx != -1 && &Interface3D_Renderers.data[(uint32_t)idx]) {
            Interface3D_Renderers.data[(uint32_t)idx] = res;
        }
    }
    res->u74 = aeDepth;
    BSReadWriteLock_UnlockWrite(&Interface3D_RenderersRWLock);
    return res;
}
}   // namespace ns_Interface3D_Renderer_Create

// @f4 0x140ae5ad0  game/interface/Interface3DRenderer.cpp:294
namespace ns_Interface3D_Renderer_Release {

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;     // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned* pFence);
};

namespace Interface3D
{
    class Renderer
    {
    public:
        void Release();
        void operator delete(void* pMemory)
        {
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
        }
    private:
        ~Renderer();
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(unsigned index, unsigned count)
    {
        if (count == size)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator> Interface3D_Renderers;

// src: PC_PDB_2019 0x140ae5ad0
void Interface3D::Renderer::Release()
{
    Interface3D_RenderersRWLock.LockForWrite();
    unsigned found = UINT32_MAX;
    const unsigned count = Interface3D_Renderers.size;
    unsigned i = 0;
    if (count)
    {
        Renderer** current = static_cast<Renderer**>(Interface3D_Renderers.data);
        do
        {
            if (found != UINT32_MAX)
                break;
            if (*current == this)
                found = i;
            ++i;
            ++current;
        } while (i < count);
    }
    Interface3D_Renderers.Remove(found, 1);
    delete this;
    Interface3D_RenderersRWLock.UnlockWrite();
}
}   // namespace ns_Interface3D_Renderer_Release

// @f4 0x140ae5bb0  game/interface/Interface3DRenderer.cpp:303
// mov byte ptr [rip -> Interface3D_bSystemDisabled], cl. // src: reasoned name

extern "C" { extern unsigned char Interface3D_bSystemDisabled; }

void Interface3D_Renderer_DisableAll(char v)
{
    Interface3D_bSystemDisabled = v;
}

// @f4 0x140ae5bc0  game/interface/Interface3DRenderer.cpp:1464
// The sound start.  src: traced callee
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_4866592b(void* p, bool* flag);

// The sound object.  src: reasoned name
struct SoundObject {
    uint8_t m_pad000[0x4c];
    uint8_t m_ucField4c;   // +0x4c
    uint8_t m_pad04d[0x1f];
    int m_iField6c;        // +0x6c
    uint8_t m_pad070[8];
    void* m_pField78;      // +0x78
    void* m_pField80;      // +0x80
};

// Marks the object and starts the selected sound.  src: reasoned name
void Interface3D_Renderer_Enable(SoundObject* self, bool aUnhideGeometries)
{
    self->m_ucField4c = 1;
    if (!aUnhideGeometries)
        return;

    void* p = (self->m_iField6c == 1) ? self->m_pField78 : self->m_pField80;
    bool flag;
    memset(&flag, 0, sizeof(flag));
    BSVisit_TraverseScenegraphGeometries_lambda_4866592b(p, &flag);
}

// @f4 0x140ae5c10  game/interface/Interface3DRenderer.cpp:1477
namespace ns_Interface3D_Renderer_Disable {

struct NodeArray
{
    NiAVObject** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    NiAVObject** Edge(uint32_t index);
};

inline NiAVObject** NodeArray::Edge(uint32_t index)
{
    NiAVObject** result = 0;
    if (size)
        result = data + index;
    return result;
}

struct Renderer
{
    uint8_t pad00[0x4c];
    bool enabled;
    uint8_t pad4d;
    bool hasNodes;
    uint8_t pad4f[0x41];
    NodeArray nodes;
    void Disable();
};

void Interface3D_Renderer_DisableDisplays(Renderer* self);

void Renderer::Disable()
{
    enabled = false;
    if (hasNodes) {
        NiAVObject** it = nodes.Edge(0);
        NiAVObject** last = nodes.Edge(nodes.size);
        for (; it != last; ++it) {
            (*it)->SetAppCulled(true);
        }
    }
    Interface3D_Renderer_DisableDisplays(this);
}
}   // namespace ns_Interface3D_Renderer_Disable

// @f4 0x140ae5d80  game/interface/Interface3DRenderer.cpp:1661
namespace ns_Interface3D_Renderer_GetHasWorldAttached {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" uint8_t Interface3D_RenderersRWLock;
extern "C" void* Interface3D_Renderers;
extern "C" uint32_t Interface3D_Renderer_Create_data;

struct Cls {
    uint8_t unk00[0x4c];
    uint8_t unk4c;
    uint8_t unk4d[0x1f];
    uint32_t unk6c;
};

extern "C" uint8_t Interface3D_Renderer_GetHasWorldAttached()
{
    BSReadWriteLock_LockForRead(&Interface3D_RenderersRWLock);
    uint32_t r8d = Interface3D_Renderer_Create_data;
    uint8_t bl = 0;
    uint32_t edx = 0;
    if (r8d != 0) {
        Cls** rcx = static_cast<Cls**>(Interface3D_Renderers);
        do {
            if (bl != 0) {
                break;
            }
            Cls* rax = *rcx;
            if (rax->unk4c != 0 && rax->unk6c == 1) {
                bl = 1;
            } else {
                bl = 0;
            }
            ++edx;
            ++rcx;
        } while (edx < r8d);
    }
    BSReadWriteLock_UnlockRead(&Interface3D_RenderersRWLock);
    return bl;
}
}   // namespace ns_Interface3D_Renderer_GetHasWorldAttached

// @f4 0x140ae5e20  game/interface/Interface3DRenderer.cpp:1686
namespace ns_Interface3D_Renderer_GetHasOffscreen3D {
// Takes the engine's spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);

// Releases the engine's spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// The spin lock guarding the global table.  src: reasoned name
extern "C" char Interface3D_RenderersRWLock[];
// The table's element pointers.  src: reasoned name
extern "C" void** Interface3D_Renderers;
// The table's element count.  src: reasoned name
extern "C" uint32_t Interface3D_Renderer_Create_data;

// One table entry: two tags, two optional pointers and a flag.  src: reasoned name
struct ScanElement {
    char pad4c[0x4c];
    uint8_t tagA;   // +0x4c
    uint8_t tagB;   // +0x4d
    char pad4e[0x88 - 0x4e];
    void* first;    // +0x88
    char pad90[0xb0 - 0x90];
    void* second;   // +0xb0
    uint8_t flag;   // +0xb8
};

// True when the table holds an entry with both tags set and one of the payloads present.
bool Interface3D_Renderer_GetHasOffscreen3D()
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(Interface3D_RenderersRWLock);
    BSReadWriteLock_LockForRead(lock);

    uint32_t count = Interface3D_Renderer_Create_data;
    bool found = false;
    uint32_t index = 0;

    while (index < count) {
        if (found)
            break;

        ScanElement* element = reinterpret_cast<ScanElement**>(Interface3D_Renderers)[index];
        found = element->tagA != 0 && element->tagB != 0
                && (element->first != NULL || (element->second != NULL && element->flag != 0));
        ++index;
    }

    BSReadWriteLock_UnlockRead(lock);
    return found;
}
}   // namespace ns_Interface3D_Renderer_GetHasOffscreen3D

// @f4 0x140ae5eb0  game/interface/Interface3DRenderer.cpp:129
// src: reasoned name. An object with a uint32_t field at +0x5c.
struct FieldHolder_u32_5c {
    char unk00[0x5c];
    uint32_t field;  // 5c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void Interface3D_Renderer_MainScreen_SetBackgroundMode(FieldHolder_u32_5c* holder, uint32_t value)
{
    holder->field = value;
}

// @f4 0x140ae5ec0  game/interface/Interface3DRenderer.cpp:431
namespace ns_Interface3D_Renderer_MainScreen_SetScreenAttached3D {
struct Renderer;
struct NiRefObject;

struct Renderer
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
    uint8_t pad5a[0x26];
    NiRefObject* m80; // +0x80
    void MainScreen_SetScreenAttached3D(NiAVObject* apArg2);
};


struct NiRefObject
{
    virtual void unk0();
    virtual void unk8();
    int m_uiRefCount; // +0x8
};


struct Flag
{
    unsigned char value;
};

void BSVisit_TraverseScenegraphNodes_lambda_e1396b87(void*, void*);

void Renderer::MainScreen_SetScreenAttached3D(NiAVObject* apRoot3D)
{
    NiRefObject* value2 = m80;
    if (value2 != (void*)apRoot3D)
    {
        if (apRoot3D != 0)
            _InterlockedIncrement((long*)&apRoot3D->m_uiRefCount);
        m80 = (NiRefObject*)apRoot3D;
        if (value2 != 0 && _InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
            value2->unk8();
    }
    Flag tmp = Flag();
    BSVisit_TraverseScenegraphNodes_lambda_e1396b87(apRoot3D, &tmp);
    m59 = 1;
}
}   // namespace ns_Interface3D_Renderer_MainScreen_SetScreenAttached3D

// @f4 0x140ae5f30  game/interface/Interface3DRenderer.cpp:424
namespace ns_Interface3D_Renderer_MainScreen_SetWorldAttached3D {
// A reference-counted object that frees itself.  src: reasoned name
struct NiAVObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x78.  src: reasoned name
struct Renderer {
    char unknown000[0x78];
    NiAVObject* object;

    void Interface3D_Renderer_MainScreen_SetWorldAttached3D(NiAVObject* other);
};

// Takes a reference to the new object and releases the old one.
void Renderer::Interface3D_Renderer_MainScreen_SetWorldAttached3D(NiAVObject* apRoot3D)
{
    NiAVObject* old = object;
    if (old != apRoot3D) {
        if (apRoot3D)
            _InterlockedIncrement(&apRoot3D->refCount);
        object = apRoot3D;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_Interface3D_Renderer_MainScreen_SetWorldAttached3D

// @f4 0x140ae5f70  game/interface/Interface3DRenderer.cpp:442
// src: reasoned name. An object with a void* field at +0xa8.
struct FieldHolder_ptr_a8 {
    char unk00[0xa8];
    void* field;  // a8
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void Interface3D_Renderer_MainScreen_RegisterGeometryRequiringFullViewport(FieldHolder_ptr_a8* holder, void* value)
{
    holder->field = value;
}

// @f4 0x140ae5f80  game/interface/Interface3DRenderer.cpp:506
namespace ns_Interface3D_Renderer_MainScreen_AddPointLight {
struct NiColor
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
};

struct Object2
{
    uint8_t pad0[0x8];
    long refs;
    uint8_t padc[0x54];
    float x;
    float y;
    float z;
    uint8_t pad6c[0xc0];
    uint32_t red;
    uint32_t green;
    uint32_t blue;
    float radius;
    float linearAttenuation;
    float quadraticAttenuation;
    float dimmer;
};

struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct Object6
{
    virtual void Destroy();
    virtual void DeleteThis();

    long refs;
};

struct LightParams
{
    int type;
    uint8_t pad4[0x14];
    Object6* otherLight;
    NiRefObject* pointLight;
};

struct LightArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

Object2* NiPointLight_ctor(void*);
uint32_t BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(LightArray*, const LightParams&);

namespace Interface3D
{
class Renderer
{
public:
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
};
}

void Interface3D::Renderer::MainScreen_AddPointLight(
    NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal)
{
    LightParams params;
    void* memory = MemoryManager::Instance().Allocate(0x190, 0x10, true);
    Object2* light;
    if (memory)
        light = NiPointLight_ctor(memory);
    else
        light = 0;

    __m128 x = _mm_load_ss(&aTranslation.x);
    __m128 y = _mm_load_ss(&aTranslation.y);
    __m128 z = _mm_load_ss(&aTranslation.z);
    params.otherLight = 0;
    params.type = 2;
    _mm_store_ss(&light->x, x);
    _mm_store_ss(&light->y, y);
    _mm_store_ss(&light->z, z);

    uint32_t red = aDiffuse.r;
    __m128 zero = _mm_setzero_ps();
    light->red = red;
    light->green = aDiffuse.g;
    uint32_t blue = aDiffuse.b;
    light->radius = aRadius;
    _mm_store_ss(&light->linearAttenuation, zero);
    _mm_store_ss(&light->quadraticAttenuation, zero);
    light->blue = blue;
    _mm_store_ss(&light->dimmer, _mm_load_ss(&afDimmerVal));

    _InterlockedIncrement(&light->refs);
    params.pointLight = reinterpret_cast<NiRefObject*>(light);
    LightArray* lights = reinterpret_cast<LightArray*>((uint8_t*)this + 0x1c8);
    BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(lights, params);
    bool& NeedsLightSetup = *reinterpret_cast<bool*>((uint8_t*)this + 0x59);
    NeedsLightSetup = true;

    if (params.pointLight)
    {
        long count = _InterlockedDecrement(&params.pointLight->m_uiRefCount);
        if (count == 0)
            params.pointLight->DeleteThis();
    }
    if (params.otherLight)
    {
        long count = _InterlockedDecrement(&params.otherLight->refs);
        if (count == 0)
            params.otherLight->DeleteThis();
    }
}
}   // namespace ns_Interface3D_Renderer_MainScreen_AddPointLight

// @f4 0x140ae6290  game/interface/Interface3DRenderer.cpp:555
namespace ns_Interface3D_Renderer_MainScreen_ClearLights {
struct Renderer;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;

struct Renderer
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
    uint8_t pad5a[0x16e];
    Object2* MainLightsA_pBuffer; // +0x1c8
    uint8_t pad1d0[0x8];
    int m1d8; // +0x1d8
    int8_t pad1dc[0x5c];
    void* __restrict m238; // +0x238
    void MainScreen_ClearLights();
};

struct Object2
{
    char pad0[0x18];
    uint8_t m18; // +0x18
};

struct Object3
{
    Object5* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    uint32_t m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(void*);
void ShadowSceneNode_ProcessQueuedLights(void*, uint64_t);
void ShadowSceneNode_RemoveAllLights(void*);

void Renderer::MainScreen_ClearLights()
{
    Object3* value11;
    value11 = (Object3*)MainLightsA_pBuffer;
    if (MainLightsA_pBuffer)
    {
        Object3* value9 = (Object3*)MainLightsA_pBuffer;
        if (m1d8 != 0)
        {
            void* value;
            Object3* cur;
            value = &MainLightsA_pBuffer->m18;
            auto t2 = m1d8;
            unsigned __int64 cur2 = (unsigned int)(t2);
            cur = (Object3*)value;
            do
            {
                if (0 != cur->m8)
                {
                    NiRefObject* __restrict value5 = (&cur->m8)[0];
                    int count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (0 == count0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* __restrict value7;
                    value7 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value7->vf1();
                    }
                }
                cur2 = cur2 - 1;
                cur = (Object3*)((((uint8_t*)cur)) + 0x28);
            } while (0 != (cur2));
            value9 = cur;
            value11 = value9;
        }
        BSTArrayHeapAllocator_Deallocate(&MainLightsA_pBuffer);
        m1d8 = 0;
    }
    if (m238)
    {
        auto t3 = m238;
        ShadowSceneNode_RemoveAllLights(t3);
        ShadowSceneNode_ProcessQueuedLights((&m238)[0], 0);
    }
    m59 = 1;
}
}   // namespace ns_Interface3D_Renderer_MainScreen_ClearLights

// @f4 0x140ae6350  game/interface/Interface3DRenderer.cpp:1646
namespace ns_Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking {
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString& BSFixedString_operator_shl(const char* text);  // assigns from text

    void* data;
};

// src: reasoned name. An object with two names at +0x220 and +0x228.
class Renderer {
public:
    void Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(const char* first, const char* second);

    char unk000[0x220];
    BSFixedString first;   // 220
    BSFixedString second;  // 228
};

// Sets both names.
void Renderer::Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(const char* apMaskedGeomName, const char* apMaskedMaterialName)
{
    first.BSFixedString_operator_shl(apMaskedGeomName);
    second.BSFixedString_operator_shl(apMaskedMaterialName);
}
}   // namespace ns_Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking

// @f4 0x140ae6390  game/interface/Interface3DRenderer.cpp:1652
namespace ns_Interface3D_Renderer_SupportsScreenAttached3DMasking {

int BSFixedString_QLength(BSFixedString* a_entry);

struct Renderer
{
	void* unk000;
	void* unk008;
	void* unk010;
	void* unk018;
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
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	BSFixedString first;
	BSFixedString second;

	bool Interface3D_Renderer_SupportsScreenAttached3DMasking();
};

bool Renderer::Interface3D_Renderer_SupportsScreenAttached3DMasking()
{
	return BSFixedString_QLength(&first) || BSFixedString_QLength(&second);
}
}   // namespace ns_Interface3D_Renderer_SupportsScreenAttached3DMasking

// @f4 0x140ae63d0  game/interface/Interface3DRenderer.cpp:131
// src: reasoned name. An object with a uint32_t field at +0x68.
struct FieldHolder_u32_68 {
    char unk00[0x68];
    uint32_t field;  // 68
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void Interface3D_Renderer_Offscreen_SetRenderTargetSize(FieldHolder_u32_68* holder, uint32_t value)
{
    holder->field = value;
}

// @f4 0x140ae63e0  game/interface/Interface3DRenderer.cpp:133
namespace ns_Interface3D_Renderer_Offscreen_GetRenderTargetWidth {
// src: reasoned name. An object with a 32-bit selector at +0x68.
struct Renderer {
    char unk00[0x68];
    uint32_t selector;  // 68
    uint32_t Offscreen_GetRenderTargetWidth() const;
};

extern uint32_t BSGraphics_gState_uiScreenWidth;  // the value used when the selector is set
extern uint32_t uPipboyTargetWidth_uValue_str;  // the value used when it is clear

// src: reasoned name (one instance of a template). Picks one of two global values by the selector.
uint32_t Renderer::Offscreen_GetRenderTargetWidth() const
{
    return selector == 0 ? uPipboyTargetWidth_uValue_str : BSGraphics_gState_uiScreenWidth;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_GetRenderTargetWidth

// @f4 0x140ae6400  game/interface/Interface3DRenderer.cpp:135
namespace ns_Interface3D_Renderer_Offscreen_GetRenderTargetHeight {
// src: reasoned name. An object with a 32-bit selector at +0x68.
struct Renderer {
    char unk00[0x68];
    uint32_t selector;  // 68
    uint32_t Offscreen_GetRenderTargetHeight() const;
};

extern uint32_t BSGraphics_gState_uiScreenHeight;  // the value used when the selector is set
extern uint32_t uPipboyTargetHeight_uValue_str;  // the value used when it is clear

// src: reasoned name (one instance of a template). Picks one of two global values by the selector.
uint32_t Renderer::Offscreen_GetRenderTargetHeight() const
{
    return selector == 0 ? uPipboyTargetHeight_uValue_str : BSGraphics_gState_uiScreenHeight;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_GetRenderTargetHeight

// @f4 0x140ae6420  game/interface/Interface3DRenderer.cpp:137
namespace ns_Interface3D_Renderer_Offscreen_SetDisplayMode {
// src: reasoned name. An object with an id at +0x6c and two strings at +0x210 and +0x218.
struct Renderer {
    char unk000[0x6c];
    uint32_t id;       // 06C
    char unk070[0x1a0];
    void* first;       // 210
    void* second;      // 218
    void Offscreen_SetDisplayMode(uint32_t id, const void* first, const void* second);
};

void BSFixedString_operator_shl(void* string, const void* text);  // assigns the string

// src: reasoned name. Stores the id and assigns both strings.
void Renderer::Offscreen_SetDisplayMode(uint32_t aeMode, const void* apScreenGeomName, const void* apScreenMaterialName)
{
    this->id = aeMode;
    BSFixedString_operator_shl(&this->first, apScreenGeomName);
    BSFixedString_operator_shl(&this->second, apScreenMaterialName);
}
}   // namespace ns_Interface3D_Renderer_Offscreen_SetDisplayMode

// @f4 0x140ae6470  game/interface/Interface3DRenderer.cpp:142
// src: reasoned name. An object with a uint32_t field at +0x60.
struct FieldHolder_u32_60 {
    char unk00[0x60];
    uint32_t field;  // 60
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void Interface3D_Renderer_Offscreen_SetPostEffect(FieldHolder_u32_60* holder, uint32_t value)
{
    holder->field = value;
}

// @f4 0x140ae6480  game/interface/Interface3DRenderer.cpp:448
namespace ns_Interface3D_Renderer_Offscreen_Set3D {
// addr: 0x140ae6480
// src: PC_PDB_2019 0x140ae6480
// src: public symbol name, PC_PDB_2019 0x140ae6480
// Interface3D::Renderer::Offscreen_Set3D

// NiAVObject (reference counted)
struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

// Interface3D::Renderer
struct Renderer {
    uint8_t pad00[0x5a];
    uint8_t offscreen3DDirty;
    uint8_t pad5b[0x2d];
    NiAVObject* offscreen3D;
    void Offscreen_Set3D(NiAVObject* ap3D);
};

// one byte option block, value initialized by the caller
struct UpdateOptions {
    uint8_t value;
};

// VatsEffectControl::ClearTargets
void VatsEffectControl_ClearTargets();
void BSVisit_TraverseScenegraphNodes_lambda_e1396b87(NiAVObject* object, UpdateOptions* options);

void Renderer::Offscreen_Set3D(NiAVObject* ap3D)
{
    VatsEffectControl_ClearTargets();

    NiAVObject* previous = offscreen3D;
    if (previous != ap3D)
    {
        if (ap3D != 0)
            _InterlockedIncrement(&ap3D->m_uiRefCount);

        offscreen3D = ap3D;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->DeleteThis();
    }

    UpdateOptions options = UpdateOptions();
    BSVisit_TraverseScenegraphNodes_lambda_e1396b87(ap3D, &options);

    offscreen3DDirty = 1;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_Set3D

// @f4 0x140ae64f0  game/interface/Interface3DRenderer.cpp:456
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x88.
struct HolderAt88 {
    char unk00[0x88];
    CountedObject* object;  // 88
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x88 and releases it.
void Interface3D_Renderer_Offscreen_Clear3D(HolderAt88* holder)
{
    CountedObject* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}

// @f4 0x140ae6960  game/interface/Interface3DRenderer.cpp:544
namespace ns_Interface3D_Renderer_Offscreen_ClearLights {
struct Renderer;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;

struct Renderer
{
    uint8_t pad0[0x5a];
    bool m5a; // +0x5a
    uint8_t pad5b[0x185];
    Object2* m1e0; // +0x1e0
    uint8_t pad1e8[0x8];
    int m1f0; // +0x1f0
    int8_t pad1f4[0x4c];
    void* m240; // +0x240
    void Offscreen_ClearLights();
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    Object5* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(void*);
void ShadowSceneNode_ProcessQueuedLights(void*, int);
void ShadowSceneNode_RemoveAllLights(void*);

void Renderer::Offscreen_ClearLights()
{
    Object3* value11 = (Object3*)m1e0;
    if (m1e0 != 0)
    {
        Object3* value9 = (Object3*)m1e0;
        if (m1f0 != 0)
        {
            int value2 = m1f0;
            Object3* cur = (Object3*)(&m1e0->m18);
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m8 != 0)
                {
                    NiRefObject* value5 = cur->m8;
                    long count0 = _InterlockedDecrement((long*)&cur->m8->m8);
                    if (!count0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value7 = cur->m0;
                    if (0 == _InterlockedDecrement((long*)&cur->m0->m8))
                    {
                        value7->vf1();
                    }
                }
                cur2 = cur2 - 1;
                cur = (Object3*)(((uint8_t*)cur) + 0x28);
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&m1e0);
        m1f0 = 0;
        value11 = value9;
    }
    if (m240 != 0)
    {
        ShadowSceneNode_RemoveAllLights((&m240)[0]);
        ShadowSceneNode_ProcessQueuedLights(m240, 0);
    }
    m5a = 1;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_ClearLights

// @f4 0x140ae6a40  game/interface/Interface3DRenderer.cpp:144
// src: reasoned name. An owner with an embedded member at +0xbc.
struct MemberOwnerbc {
    char unk00[0xbc];
    char member[1];  // bc
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(MemberOwnerbc* owner)
{
    return owner->member;
}

// @f4 0x140ae6a50  game/interface/Interface3DRenderer.cpp:407
namespace ns_Interface3D_Renderer_Highlight_SetElement {
struct Renderer;
struct VatsEffectTarget;

struct Renderer
{
    uint8_t pad0[0x64];
    int highlightfx;
    uint8_t pad68[0x48];
    void* pHighlightedElement;
    bool bHighlightOffscreen;
    void Highlight_SetElement(NiAVObject* ap3D, bool abOffscreen);
};

struct VatsEffectTarget
{
    long refCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void VatsEffectControl_ClearTargets(void);
void* VatsEffectControl_Enable(int, int);
void VatsEffectControl_AddTarget(void**);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget*, void*);
void VatsEffectTarget_dtor(VatsEffectTarget*);

static __forceinline void Help_1(VatsEffectTarget*& old)
{
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            VatsEffectTarget_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, 0);
        }
    }
void Renderer::Highlight_SetElement(NiAVObject* ap3D, bool abOffscreen)
{
    void* highlightedElement = ap3D;
    (&pHighlightedElement)[0] = ap3D;
    (&bHighlightOffscreen)[0] = abOffscreen;
    if ((&highlightfx)[0] != 1 || !abOffscreen)
        return;

    VatsEffectControl_ClearTargets();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    VatsEffectTarget* target = (VatsEffectTarget*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, 0);
    if (nullptr != target)
        target = VatsEffectTarget_ctor(target, highlightedElement);

    {
      VatsEffectTarget* local = target;
      if (local != nullptr)
          _InterlockedIncrement(&local->refCount);

      VatsEffectControl_AddTarget((void **)(&local));

      {
        VatsEffectTarget* old = local;
        if (old != nullptr)
        {
            Help_1(old);
        }
      }
    }
    VatsEffectControl_Enable(0, 0);
}
}   // namespace ns_Interface3D_Renderer_Highlight_SetElement

// @f4 0x140ae6b50  game/interface/Interface3DRenderer.cpp:143
extern void* Interface3D_spOffscreenMenuDebugModeGeom;

bool Interface3D_Renderer_Offscreen_QDebugMode()
{
    return Interface3D_spOffscreenMenuDebugModeGeom != 0;
}

// @f4 0x140ae6b70  game/interface/Interface3DRenderer.cpp:1315
namespace ns_Interface3D_Renderer_Offscreen_SetDebugMode {


namespace BSGraphics
{
    struct RenderTargetProperties
    {
        unsigned int uiWidth;    // 0x00
        unsigned int uiHeight;   // 0x04
        uint64_t unk08;          // 0x08
        uint64_t unk10;          // 0x10
        uint64_t unk18;          // 0x18
    };

    class RenderTargetManager
    {
    public:
        void SetRenderTargetPersistency(int aiTarget, bool abPersistent);

        unsigned int GetWidth(int aiTarget) const { return pRenderTargetDataA[aiTarget].uiWidth; }
        unsigned int GetHeight(int aiTarget) const { return pRenderTargetDataA[aiTarget].uiHeight; }

        RenderTargetProperties pRenderTargetDataA[100];   // 0x000
    };
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern NiPointer<BSTriShape> Interface3D_spOffscreenMenuDebugModeGeom;
extern unsigned int Interface3D_uiDebugModeTarget;

namespace Interface3D
{
    class Renderer
    {
    public:
        static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    };

    // Shows a render target in a partial-screen debug quad (half size when small), or hides it again.
    // src: PC_PDB_2019 0x140ae6b70
    void Renderer::Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget)
    {
        int iTarget = auiTarget;
        if (abOn && auiTarget < 100)
        {
            BSGraphics::RenderTargetManager& rManager = BSGraphics_gRenderTargetManager;
            unsigned int uiWidth = rManager.GetWidth(iTarget);
            unsigned int uiHeight = rManager.GetHeight(iTarget);
            if (abSmall)
            {
                uiWidth >>= 1;
                uiHeight >>= 1;
            }
            Interface3D_spOffscreenMenuDebugModeGeom = ImageSpaceManager_pInstance->CreatePartialScreenGeometry(uiWidth, uiHeight);
            Interface3D_uiDebugModeTarget = auiTarget;
            rManager.SetRenderTargetPersistency(iTarget, true);
        }
        else if (Interface3D_spOffscreenMenuDebugModeGeom)
        {
            BSGraphics_gRenderTargetManager.SetRenderTargetPersistency(Interface3D_uiDebugModeTarget, false);
            Interface3D_spOffscreenMenuDebugModeGeom = 0;
        }
    }
}
}   // namespace ns_Interface3D_Renderer_Offscreen_SetDebugMode

// @f4 0x140ae6c60  game/interface/Interface3DRenderer.cpp:1430
namespace ns_Interface3D_Renderer_RenderPreAA {
struct UnkSwitchTarget;

void Interface3D_Renderer_RenderAll(UnkSwitchTarget* target, uint32_t mode);

// Hands the target on with the default mode.
void Interface3D_Renderer_RenderPreAA(UnkSwitchTarget* auiDestTarget)
{
    Interface3D_Renderer_RenderAll(auiDestTarget, 0);
}
}   // namespace ns_Interface3D_Renderer_RenderPreAA

// @f4 0x140ae6c70  game/interface/Interface3DRenderer.cpp:1437
extern void Interface3D_Renderer_RenderAll(void* context, bool flag);
void Interface3D_Renderer_RenderPostAA(void* context)
{
    Interface3D_Renderer_RenderAll(context, true);
}

// @f4 0x140ae6c80  game/interface/Interface3DRenderer.cpp:1500
namespace ns_Interface3D_Renderer_SetViewport {
struct TargetSize {
    uint32_t width;
    uint32_t height;
    uint8_t unk08[0x18];
};

extern TargetSize BSGraphics_gRenderTargetManager[];

struct ViewportDesc {
    uint32_t targetWidth;
    uint32_t targetHeight;
    int32_t left;
    int32_t top;
    int32_t width;
    int32_t height;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float scaleX;
    float scaleY;
};

class Movie {
public:
    virtual void Unk00();
    virtual void ProcessEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void SetViewport(ViewportDesc* desc);
};

struct ViewRect {
    float left;
    float right;
    float top;
    float bottom;
};

class RenderTarget;
int32_t Interface3D_Renderer_InitialOffscreenTarget(RenderTarget* target);

// Sets the context's viewport to rect, given as fractions of the target's size.
void Interface3D_Renderer_SetViewport(RenderTarget* target, Movie* arUI, const ViewRect* arRenderArea) {
    int32_t index = Interface3D_Renderer_InitialOffscreenTarget(target);
    uint32_t targetWidth = BSGraphics_gRenderTargetManager[index].width;
    uint32_t targetHeight = BSGraphics_gRenderTargetManager[index].height;
    ViewportDesc desc;
    desc.targetWidth = targetWidth;
    desc.targetHeight = targetHeight;
    desc.left = static_cast<int32_t>(arRenderArea->left * static_cast<float>(targetWidth));
    desc.top = static_cast<int32_t>(arRenderArea->top * static_cast<float>(targetHeight));
    desc.width = static_cast<int32_t>((arRenderArea->right - arRenderArea->left) * static_cast<float>(targetWidth));
    desc.height = static_cast<int32_t>((arRenderArea->bottom - arRenderArea->top) * static_cast<float>(targetHeight));
    desc.scaleY = 1.0f;
    desc.scaleX = 1.0f;
    desc.unk28 = 0;
    desc.unk24 = 0;
    desc.unk20 = 0;
    desc.unk1c = 0;
    desc.unk18 = 0;
    arUI->SetViewport(&desc);
}
}   // namespace ns_Interface3D_Renderer_SetViewport

// @f4 0x140ae6e60  game/interface/Interface3DRenderer.cpp:1583
namespace ns_Interface3D_Renderer_GetWorldPointFromScreenPoint {

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator*(float afScalar) const
    {
        return NiPoint3(x * afScalar, y * afScalar, z * afScalar);
    }
};

inline NiPoint3 operator*(float afScalar, const NiPoint3& arPt)
{
    return NiPoint3(afScalar * arPt.x, afScalar * arPt.y, afScalar * arPt.z);
}

class NiCamera
{
public:
    bool WindowPointToRay(long lWx, long lWy, NiPoint3& kOrigin, NiPoint3& kDir, float fWindowWidth, float fWindowHeight) const;
};

class BSShaderAccumulator;


extern uint32_t BSGraphics_gState_uiScreenWidth;
extern uint32_t BSGraphics_gState_uiScreenHeight;
extern uint32_t uPipboyTargetWidth_uValue_str;
extern uint32_t uPipboyTargetHeight_uValue_str;

struct RendererArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct OldScreenEffectControlStorage
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1c;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
    uint32_t field3c;
    uint32_t field40;
    uint32_t field44;
    uint32_t field48;
    uint32_t field4c;
    uint32_t field50;
    uint32_t field54;
    uint32_t field58;
    uint32_t field5c;
    uint32_t field60;
    uint32_t field64;
    uint32_t field68;
    uint32_t field6c;
};

namespace Interface3D
{
    enum BackgroundMode { BM_NONE = 0 };
    enum PostEffect { PE_NONE = 0 };
    enum HighlightEffect { HE_NONE = 0 };
    enum OffscreenMenuSize { OMS_FULLSCREEN = 0 };
    enum ScreenMode { SM_NONE = 0 };
    enum OffscreenMenuBlendMode { OMBM_NONE = 0 };

    class Renderer
    {
    public:
        void GetWorldPointFromScreenPoint(NiPoint3& arWorldPoint, NiPoint2& arScreenPoint, float afDistance, bool abAdjustForAspectRatio);

    private:
        unsigned int InitialOffscreenTarget();

    public:
        RendererArrayStorage ColorFXInfosA;
        RendererArrayStorage BackgroundFXInfosA;
        uint64_t CachedQuadsLock;
        float ClearColorR;
        float ClearColorG;
        float ClearColorB;
        float ClearColorA;
        float OpacityAlpha;
        bool bEnabled;
        bool _Offscreen3DEnabled;
        bool bHideScreenWhenDisabled;
        bool bUsePremultAlpha;
        bool bClearRenderTarget;
        bool bClearDepthStencilMainScreen;
        bool bClearDepthStencilOffscreen;
        bool bPostAA;
        bool bUseFullPremultAlpha;
        bool AlwaysRenderWhenEnabled;
        bool bDefRenderMainScreen;
        bool EnableAO;
        bool UseLongRangeCamera;
        bool NeedsLightSetup;
        bool NeedsLightSetupOffscreen;
        uint8_t pad5B;
        BackgroundMode bgmode;
        PostEffect postfx;
        HighlightEffect highlightfx;
        OffscreenMenuSize omsize;
        ScreenMode screenmode;
        OffscreenMenuBlendMode eMenuBlend;
        uint32_t eDepth;
        NiPointer<NiAVObject> spWorldAttachedElementRoot;
        NiPointer<NiAVObject> spScreenAttachedElementRoot;
        NiPointer<NiAVObject> spOffscreenElement;
        RendererArrayStorage spDisplayGeometryA;
        NiAVObject* pElementRequiringFullVieport;
        NiAVObject* pHighlightedElement;
        bool bHighlightOffscreen;
        uint8_t padB9;
        uint16_t padBA;
        OldScreenEffectControlStorage pipfx;
        OldScreenEffectControlStorage vatsfx;
        uint32_t pad19C;
        NiPointer<BSShaderAccumulator> spAccum;
        NiPointer<NiCamera> spCamera_PipboyAspect;
        NiPointer<NiCamera> spCamera_NativeAspect;
        NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    };

    // src: PC_PDB_2019 0x140ae6e60
    void Renderer::GetWorldPointFromScreenPoint(NiPoint3& arWorldPoint, NiPoint2& arScreenPoint, float afDistance, bool abAdjustForAspectRatio)
    {
        unsigned int uiTarget = InitialOffscreenTarget();
        NiCamera* pCamera;
        if (uiTarget == 60 || uiTarget == 61)
        {
            pCamera = spCamera_PipboyAspect;
        }
        else
        {
            pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
        }

        float fWidth = static_cast<float>(omsize == OMS_FULLSCREEN ? uPipboyTargetWidth_uValue_str : BSGraphics_gState_uiScreenWidth);
        float fHeight = static_cast<float>(omsize == OMS_FULLSCREEN ? uPipboyTargetHeight_uValue_str : BSGraphics_gState_uiScreenHeight);

        NiPoint3 arOrig;
        NiPoint3 arDir;
        pCamera->WindowPointToRay(static_cast<long>(arScreenPoint.x), static_cast<long>(arScreenPoint.y), arOrig, arDir, fWidth, fHeight);

        arWorldPoint = (abAdjustForAspectRatio ? fWidth / fHeight : 1.0f) * (arDir * afDistance);
    }
}
}   // namespace ns_Interface3D_Renderer_GetWorldPointFromScreenPoint

// @f4 0x140ae6fa0  game/interface/Interface3DRenderer.cpp:1605
namespace ns_Interface3D_Renderer_GetUVFromScreenPoint {
class NiRefObject
{
public:
    virtual void v00();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

template <class T>
struct NiPointer
{
    NiPointer& operator=(T* p)
    {
        T* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old)
            {
                long count = _InterlockedDecrement(&old->refCount);
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    T* object;
};


#pragma pack(push, 4)
struct Record
{
    char pad00[0x24];
    NiPoint2 m_texture;       // 0x24
};
#pragma pack(pop)

struct NiPick
{
    uint64_t mode;                                  // 0x00
    uint32_t m_eIntersectType;                            // 0x08
    uint32_t m_eCoordinateType;
    bool flags[2];                                  // 0x10
    char pad12[0x18 - 0x12];
    NiPointer<NiRefObject> root;    // 0x18
    char pad20[0x28 - 0x20];
    Record** m_pickResults_m_pBase;                 // 0x28
    char pad30[0x38 - 0x30];
    uint32_t m_pickResults_m_uiValidResults;                           // 0x38
    char pad3c[0x48 - 0x3c];
    bool options[3];                                // 0x48
    bool m_bReturnColor;                               // 0x4b
};


void NiPick_ctor(NiPick* pick, uint32_t a, uint32_t b);
void NiPick_dtor(NiPick* pick);
void NiPick_PickObjects(NiPick* pick, Vector3* origin, Vector3* direction, bool append);
void NiCamera_WindowPointToRay(NiCamera* camera, int x, int y, Vector3* origin, Vector3* direction,
                   float width, float height);

extern uint32_t BSGraphics_gState_uiScreenWidth;
extern uint32_t BSGraphics_gState_uiScreenHeight;
extern uint32_t uPipboyTargetWidth_uValue_str;
extern uint32_t uPipboyTargetHeight_uValue_str;

class Renderer
{
public:
    bool Interface3D_Renderer_GetUVFromScreenPoint(NiPoint2* hit, const float* screenPos, NiRefObject* root);
    int Interface3D_Renderer_InitialOffscreenTarget();

    char pad000[0x58];
    uint8_t useAltCamera;               // 0x58
    char pad059[0x68 - 0x59];
    uint32_t windowed;                  // 0x68
    char pad06c[0x80 - 0x6c];
    NiRefObject* scene;       // 0x80
    char pad088[0x1a8 - 0x88];
    NiCamera* menuCamera;     // 0x1a8
    NiCamera* camera;         // 0x1b0
    NiCamera* altCamera;      // 0x1b8
};

bool Renderer::Interface3D_Renderer_GetUVFromScreenPoint(NiPoint2* arOutUV, const float* arScreenPoint, NiRefObject* apHitOnly)
{
    bool found = false;
    NiPick arPick;
    NiPick_ctor(&arPick, 0, 8);
    arPick.mode = 1;
    arPick.m_eIntersectType = ::NiPick::TRIANGLE_INTERSECT;
    arPick.flags[0] = true;
    arPick.flags[1] = true;
    arPick.options[0] = true;
    arPick.options[1] = false;
    arPick.m_bReturnColor = false;
    if (!apHitOnly)
        apHitOnly = scene;
    arPick.root = apHitOnly;
    NiCamera* cam;
    int menuMode = Interface3D_Renderer_InitialOffscreenTarget();
    if (menuMode == 0x3c || menuMode == 0x3d)
        cam = menuCamera;
    else
        cam = *(useAltCamera ? &altCamera : &camera);
    float size[2];
    size[0] = (float)(!windowed ? uPipboyTargetWidth_uValue_str : BSGraphics_gState_uiScreenWidth);
    size[1] = (float)(!windowed ? uPipboyTargetHeight_uValue_str : BSGraphics_gState_uiScreenHeight);
    Vector3 korig;
    Vector3 kdir;
    NiCamera_WindowPointToRay(cam, (int)arScreenPoint[0], (int)arScreenPoint[1], &korig, &kdir, size[0], size[1]);
    NiPick_PickObjects(&arPick, &korig, &kdir, false);
    if (arPick.m_pickResults_m_uiValidResults)
    {
        found = true;
        *arOutUV = (*arPick.m_pickResults_m_pBase)->m_texture;
    }
    NiPick_dtor(&arPick);
    return found;
}
}   // namespace ns_Interface3D_Renderer_GetUVFromScreenPoint

// @f4 0x140ae7560  game/interface/Interface3DRenderer.cpp:145
// mov byte ptr [rip -> Interface3D_bPreAAEnabled], cl. // src: reasoned name

extern "C" { extern unsigned char Interface3D_bPreAAEnabled; }

void Interface3D_Renderer_Debug_EnablePreAA(char v)
{
    Interface3D_bPreAAEnabled = v;
}

// @f4 0x140ae7570  game/interface/Interface3DRenderer.cpp:146
// mov byte ptr [rip -> Interface3D_bPostAAEnabled], cl. // src: reasoned name

extern "C" { extern unsigned char Interface3D_bPostAAEnabled; }

void Interface3D_Renderer_Debug_EnablePostAA(char v)
{
    Interface3D_bPostAAEnabled = v;
}

// @f4 0x140ae7580  game/interface/Interface3DRenderer.cpp:147
namespace ns_Interface3D_Renderer_Debug_QEnablePreAA {
extern uint8_t Interface3D_bPreAAEnabled;

uint32_t Interface3D_Renderer_Debug_QEnablePreAA()
{
    return Interface3D_bPreAAEnabled;
}
}   // namespace ns_Interface3D_Renderer_Debug_QEnablePreAA

// @f4 0x140ae7590  game/interface/Interface3DRenderer.cpp:148
extern uint8_t Interface3D_bPostAAEnabled;

uint32_t Interface3D_Renderer_Debug_QEnablePostAA()
{
    return Interface3D_bPostAAEnabled;
}

// @f4 0x140ae7b70  game/interface/Interface3DRenderer.cpp:342
namespace ns_Interface3D_Renderer_dtor {
struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount;
};

struct Renderer
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    uint8_t pad20[0x8];
    int m28;
    uint8_t pad2c[0x4c];
    NiRefObject* spWorldAttachedElementRoot;
    NiRefObject* spScreenAttachedElementRoot;
    NiRefObject* spOffscreenElement;
    unsigned char spDisplayGeometryA;
    uint8_t pad91[0x10f];
    NiRefObject* spAccum;
    NiRefObject* spCamera_PipboyAspect;
    NiRefObject* spCamera_NativeAspect;
    NiRefObject* spCamera_NativeAspect_LongRange;
    uint8_t pad1c0[0x8];
    unsigned char m1c8;
    uint8_t pad1c9[0x17];
    unsigned char m1e0;
    uint8_t pad1e1[0x27];
    unsigned char m208;
    uint8_t pad209[0x7];
    unsigned char m210;
    uint8_t pad211[0x7];
    unsigned char m218;
    uint8_t pad219[0x7];
    unsigned char m220;
    uint8_t pad221[0x7];
    unsigned char m228;
    uint8_t pad229[0xf];
    NiRefObject* m238;
    NiRefObject* m240;
    void Interface3D_Renderer_dtor();
};

void* Interface3D_Renderer_Reset(void*);
void* BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor(void*);
void* BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
void* BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void* BSFixedString_dtor(void*);

static inline void DecRef(NiRefObject* p)
{
    if (p != 0)
    {
        long count = _InterlockedDecrement((long*)&p->m_uiRefCount);
        if (count == 0)
        {
            p->vf1();
        }
    }
}

void Renderer::Interface3D_Renderer_dtor()
{
    Interface3D_Renderer_Reset(this);
    DecRef(this->m240);
    DecRef(this->m238);
    BSFixedString_dtor(&this->m228);
    BSFixedString_dtor(&this->m220);
    BSFixedString_dtor(&this->m218);
    BSFixedString_dtor(&this->m210);
    BSFixedString_dtor(&this->m208);
    BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor(&this->m1e0);
    BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor(&this->m1c8);
    DecRef(this->spCamera_NativeAspect_LongRange);
    DecRef(this->spCamera_NativeAspect);
    DecRef(this->spCamera_PipboyAspect);
    DecRef(this->spAccum);
    BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor(&this->spDisplayGeometryA);
    DecRef(this->spOffscreenElement);
    DecRef(this->spScreenAttachedElementRoot);
    DecRef(this->spWorldAttachedElementRoot);
    if (this->m18 != 0)
    {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&this->m18);
        this->m28 = 0;
    }
    BSTArrayBase_dtor(&this->m28);
    BSTAlignedHeapArrayAllocatorBase_dtor(&this->m18);
    if (this->m0 != 0)
    {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
        this->m10 = 0;
    }
    BSTArrayBase_dtor(&this->m10);
    BSTAlignedHeapArrayAllocatorBase_dtor(this);
}
}   // namespace ns_Interface3D_Renderer_dtor

// @f4 0x140ae7d20  game/interface/Interface3DRenderer.cpp:348
namespace ns_Interface3D_Renderer_Reset {
struct Renderer;
struct NiAVObject;
struct NiRefObject;
struct Object4;
struct Object5;

struct Renderer
{
    uint8_t pad0[0x4c];
    unsigned char m4c;
    unsigned char m4d;
    unsigned char m4e;
    unsigned char m4f;
    unsigned char m50;
    unsigned char m51;
    unsigned char m52;
    unsigned char m53;
    unsigned char m54;
    unsigned char m55;
    unsigned char m56;
    unsigned char m57;
    unsigned char m58;
    unsigned char m59;
    unsigned char m5a;
    uint8_t pad5b[0x1];
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    uint8_t pad74[0x4];
    NiAVObject* m78;
    NiRefObject* m80;
    Object4* m88;
    uint8_t pad90[0x18];
    void* ma8;
    void* mb0;
    unsigned char mb8;
    uint8_t padb9[0x107];
    __int64 m1c0;
    uint8_t pad1c8[0x30];
    int m1f8;
    int m1fc;
    int m200;
    int m204;
    uint8_t pad208[0x8];
    unsigned char m210;
    uint8_t pad211[0x7];
    unsigned char m218;
    uint8_t pad219[0x7];
    unsigned char m220;
    uint8_t pad221[0x7];
    unsigned char m228;
    uint8_t pad229[0x7];
    void* m230;
    void Reset();
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern Object5* Interface3D_spOffscreenMenuDebugModeGeom;
extern int BSFixedString_QEmptyString_local_static_guard;
extern int Interface3D_uiDebugModeTarget;
extern unsigned char str_empty[];
extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char Interface3D_bPreAAEnabled;
extern unsigned char Interface3D_bPostAAEnabled;
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];

extern "C" void VatsEffectControl_Disable(unsigned char);
extern "C" void Interface3D_Renderer_MainScreen_ClearLights(Renderer*);
extern "C" void Interface3D_Renderer_Offscreen_ClearLights(Renderer*);
extern "C" void Interface3D_Renderer_DisableDisplays(Renderer*);
extern "C" void BSFixedString_ctor_char(void*, void*);
extern "C" void BSFixedString_operator_assign(void*, void*);
extern "C" void BSGraphics_RenderTargetManager_SetRenderTargetPersistency(void*, int, int);
extern "C" int atexit(void (*)());

void Renderer::Reset()
{
    Renderer* thisPtr = this;
    Interface3D_Renderer_DisableDisplays(thisPtr);
    if (thisPtr->m64 == 1)
        VatsEffectControl_Disable(1);
    else
    {
        switch ((uint32_t)thisPtr->m60)
        {
        case 4:
        case 5:
        case 6:
            VatsEffectControl_Disable(1);
            break;
        }
    }

    int guard1 = BSFixedString_QEmptyString_local_static_guard;
    if ((guard1 & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = guard1 | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit((void (*)())(void*)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&thisPtr->m210, BSFixedString_QEmptyString_empty);

    int guard2 = BSFixedString_QEmptyString_local_static_guard;
    if ((guard2 & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = guard2 | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit((void (*)())(void*)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&thisPtr->m218, BSFixedString_QEmptyString_empty);

    int guard3 = BSFixedString_QEmptyString_local_static_guard;
    if ((guard3 & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = guard3 | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit((void (*)())(void*)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&thisPtr->m220, BSFixedString_QEmptyString_empty);

    int guard4 = BSFixedString_QEmptyString_local_static_guard;
    if ((guard4 & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = guard4 | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit((void (*)())(void*)atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&thisPtr->m228, BSFixedString_QEmptyString_empty);

    if (thisPtr->m78 != 0)
    {
        NiAVObject* value15 = thisPtr->m78;
        (&thisPtr->m78)[0] = 0;
        long count15 = _InterlockedDecrement((long*)&value15->m_uiRefCount);
        if (count15 == 0)
        {
            value15->DeleteThis();
        }
    }
    if (thisPtr->m80 != 0)
    {
        NiRefObject* value17 = thisPtr->m80;
        (&thisPtr->m80)[0] = 0;
        long count17 = _InterlockedDecrement((long*)&value17->m_uiRefCount);
        if (count17 == 0)
        {
            value17->vf1();
        }
    }
    if (thisPtr->m88 != 0)
    {
        Object4* value19 = thisPtr->m88;
        (&thisPtr->m88)[0] = 0;
        long count19 = _InterlockedDecrement((long*)&value19->m8);
        if (count19 == 0)
        {
            value19->vf1();
        }
    }

    (&thisPtr->m4d)[0] = 1;
    (&thisPtr->ma8)[0] = 0;
    (&thisPtr->mb0)[0] = 0;

    if (Interface3D_spOffscreenMenuDebugModeGeom != 0)
    {
        BSGraphics_RenderTargetManager_SetRenderTargetPersistency(BSGraphics_gRenderTargetManager, Interface3D_uiDebugModeTarget, 0);
        if (Interface3D_spOffscreenMenuDebugModeGeom != 0)
        {
            Object5* value22 = Interface3D_spOffscreenMenuDebugModeGeom;
            (&Interface3D_spOffscreenMenuDebugModeGeom)[0] = 0;
            long count22 = _InterlockedDecrement((long*)&value22->m8);
            if (count22 == 0)
            {
                value22->vf1();
            }
        }
    }

    (&thisPtr->m68)[0] = 1;
    (&thisPtr->m6c)[0] = 0;
    (&thisPtr->m60)[0] = 0;
    (&thisPtr->m64)[0] = 0;
    (&thisPtr->m70)[0] = 0;
    Interface3D_Renderer_MainScreen_ClearLights(thisPtr);
    Interface3D_Renderer_Offscreen_ClearLights(thisPtr);

    (&thisPtr->m1f8)[0] = 0x3f800000;
    (&thisPtr->m1fc)[0] = 0x3f800000;
    (&thisPtr->m200)[0] = 0x3f800000;
    (&thisPtr->m204)[0] = 0x3f800000;
    (&thisPtr->mb8)[0] = 0;
    (&thisPtr->m4e)[0] = 0;
    (&thisPtr->m4f)[0] = 1;
    (&thisPtr->m50)[0] = 1;
    (&thisPtr->m51)[0] = 1;
    (&thisPtr->m52)[0] = 1;
    (&thisPtr->m53)[0] = 0;
    (&Interface3D_bPostAAEnabled)[0] = 1;
    (&Interface3D_bPreAAEnabled)[0] = 1;
    (&thisPtr->m54)[0] = 0;
    (&thisPtr->m56)[0] = 0;
    (&thisPtr->m57)[0] = 0;
    (&thisPtr->m58)[0] = 0;
    (&thisPtr->m59)[0] = 1;
    (&thisPtr->m1c0)[0] = -1;
    (&thisPtr->m230)[0] = 0;
    (&thisPtr->m5a)[0] = 1;
    Interface3D_Renderer_Offscreen_ClearLights(thisPtr);
    Interface3D_Renderer_MainScreen_ClearLights(thisPtr);
}
}   // namespace ns_Interface3D_Renderer_Reset

// @f4 0x140ae7fb0  game/interface/Interface3DRenderer.cpp:1389
namespace ns_Interface3D_Renderer_RenderAll {


namespace BSGraphics
{
    // Only the value this function passes is known; its name is a guess.
    enum SetRenderTargetMode
    {
        SRT_MODE_3 = 3
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    class Renderer
    {
    public:
        void Flush();
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator
{
public:
    void* data;
    uint32_t capacity;
};

struct UIShaderFXInfo;

namespace Interface3D
{
    class Renderer
    {
    private:
        static void RenderAll(unsigned int auiDestTarget, bool abPostAA);

        static void PresortRenderers();
        void RenderPrepassesAndMenus();
        void RenderMain(unsigned int auiDestTarget);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;       // +0x00
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;  // +0x18
        BSReadWriteLock CachedQuadsLock;                                                           // +0x30
        float ClearColor[4];                                                                       // +0x38 (NiColorA)
        float OpacityAlpha;                                                                        // +0x48
        bool bEnabled;                                                                             // +0x4C
        bool _Offscreen3DEnabled;                                                                  // +0x4D
        bool bHideScreenWhenDisabled;                                                              // +0x4E
        bool bUsePremultAlpha;                                                                     // +0x4F
        bool bClearRenderTarget;                                                                   // +0x50
        bool bClearDepthStencilMainScreen;                                                         // +0x51
        bool bClearDepthStencilOffscreen;                                                          // +0x52
        bool bPostAA;                                                                              // +0x53
    };
}

extern bool Interface3D_bPreAAEnabled;                 // renderers ready (name unknown)
extern bool Interface3D_bSystemDisabled;                 // rendering suppressed (name unknown)
extern BSReadWriteLock Interface3D_RenderersRWLock;      // lock of the renderer list
extern BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator> Interface3D_Renderers;  // renderer list
extern bool BSShaderManager_St_bMenuScreenPostAA;                 // last post-AA pass flag (name unknown)
extern uint32_t BSShaderManager_St_uiPipboyScreenTarget;             // meaning unknown
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;  // render target manager instance
extern BSGraphics::Renderer BSGraphics_gRenderer;             // BSGraphics::Renderer instance

// src: PC_PDB_2019 0x140ae7fb0
void Interface3D::Renderer::RenderAll(unsigned int auiDestTarget, bool abPostAA)
{
    BSShaderManager_St_bMenuScreenPostAA = abPostAA;
    if (!Interface3D_bSystemDisabled && Interface3D_bPreAAEnabled)
    {
        PresortRenderers();
        Interface3D_RenderersRWLock.LockForRead();
        for (uint32_t i = 0; i < Interface3D_Renderers.size; ++i)
        {
            Renderer* pRenderer = static_cast<Renderer**>(Interface3D_Renderers.data)[i];
            if (pRenderer->bEnabled && pRenderer->bPostAA == abPostAA)
            {
                // Re-read the entry from the list, then render it.
                Renderer* pCurrent = static_cast<Renderer**>(Interface3D_Renderers.data)[i];
                if (pCurrent->bEnabled)
                {
                    pCurrent->RenderPrepassesAndMenus();
                    pCurrent->RenderMain(auiDestTarget);
                }
                BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(pCurrent->CachedQuadsLock);
                pCurrent->ColorFXInfosA.clear();
                pCurrent->BackgroundFXInfosA.clear();
            }
        }
        Interface3D_RenderersRWLock.UnlockRead();
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, auiDestTarget, BSGraphics::SRT_MODE_3);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::SRT_MODE_3, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        BSGraphics_gRenderer.Flush();
    }
    BSShaderManager_St_uiPipboyScreenTarget = 60;
}
}   // namespace ns_Interface3D_Renderer_RenderAll

// @f4 0x140ae8780  game/interface/Interface3DRenderer.cpp:874
namespace ns_Interface3D_Renderer_RenderMain {
class NiDirectionalLight;
class BSShaderAccumulator;


namespace BSStringPool
{
    struct Entry;
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(Allocator::data) + size; }
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator
{
public:
    void* data;
    uint32_t capacity;
};

template <class T>
class NiRect
{
public:
    T fLeft;    // field names are guesses
    T fRight;
    T fTop;
    T fBottom;
};

struct UIShaderColors
{
    NiRect<float> kMaskRect;   // part of the quad, relative to it (guess)
    NiColorA kColor;           // name is a guess
    uint32_t uiUnknown20;      // meaning unknown
    uint32_t uiUnknown24;      // meaning unknown
    uint32_t uiUnknown28;      // meaning unknown
    uint32_t uiUnknown2C;      // meaning unknown
    uint32_t uiUnknown30;      // meaning unknown
    uint32_t uiFlags;          // bit 0 in use, bit 2 mirrored (guesses)
};

struct __declspec(align(16)) UIShaderFXInfo
{
    NiRect<float> kRect;       // name is a guess
    UIShaderColors kColors;    // name is a guess
};


namespace BSGraphics
{
    // Only the value this function passes is known; the names are guesses.
    enum SetRenderTargetMode
    {
        SRTM_DEFAULT = 3
    };

    enum ClearDepthStencilTarget
    {
        CLEAR_DEPTH_STENCIL_TARGET_ALL = 3
    };

    class RenderTargetManager
    {
    public:
        void AcquireDepthStencil(int aiTarget);
        void ReleaseDepthStencil(int aiTarget);
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    class Renderer
    {
    public:
        void Flush();
        void ClearColor();
        void ClearDepthStencil(ClearDepthStencilTarget aeTarget);
    };
}


namespace Interface3D
{
    // Only the values this function tests are known; the names are guesses.
    enum BackgroundMode
    {
        BGMODE_SOLID_COLOR = 2
    };

    enum PostEffect
    {
        POSTFX_FORWARD_A = 2,
        POSTFX_FORWARD_B = 3
    };

    enum HighlightEffect {};
    enum OffscreenMenuSize {};
    enum ScreenMode {};
    enum OffscreenMenuBlendMode {};
}

enum UI_DEPTH_PRIORITY {};

namespace Interface3D
{
    class Renderer
    {
    public:
        struct LightParams;

    private:
        void RenderMain(unsigned int auiDestTarget);
        void DrawModel(NiAVObject* apModel, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiDestTarget,
                       bool abClearRenderTarget, bool abClearDepthStencil, bool abNotPostAA);
        void DrawModelForward(NiAVObject* apModel, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiDestTarget);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;       // +0x00
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;  // +0x18
        BSReadWriteLock CachedQuadsLock;                     // +0x30
        NiColorA ClearColor;                                 // +0x38
        float OpacityAlpha;                                  // +0x48
        bool bEnabled;                                       // +0x4C
        bool _Offscreen3DEnabled;                            // +0x4D
        bool bHideScreenWhenDisabled;                        // +0x4E
        bool bUsePremultAlpha;                               // +0x4F
        bool bClearRenderTarget;                             // +0x50
        bool bClearDepthStencilMainScreen;                   // +0x51
        bool bClearDepthStencilOffscreen;                    // +0x52
        bool bPostAA;                                        // +0x53
        bool bUseFullPremultAlpha;                           // +0x54
        bool AlwaysRenderWhenEnabled;                        // +0x55
        bool bDefRenderMainScreen;                           // +0x56
        bool EnableAO;                                       // +0x57
        bool UseLongRangeCamera;                             // +0x58
        bool NeedsLightSetup;                                // +0x59
        bool NeedsLightSetupOffscreen;                       // +0x5A
        BackgroundMode bgmode;                               // +0x5C
        PostEffect postfx;                                   // +0x60
        HighlightEffect highlightfx;                         // +0x64
        OffscreenMenuSize omsize;                            // +0x68
        ScreenMode screenmode;                               // +0x6C
        OffscreenMenuBlendMode eMenuBlend;                   // +0x70
        UI_DEPTH_PRIORITY eDepth;                            // +0x74
        NiPointer<NiAVObject> spWorldAttachedElementRoot;    // +0x78
        NiPointer<NiAVObject> spScreenAttachedElementRoot;   // +0x80
        NiPointer<NiAVObject> spOffscreenElement;            // +0x88
        BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> spDisplayGeometryA;   // +0x90
        NiAVObject* pElementRequiringFullVieport;            // +0xA8
        NiAVObject* pHighlightedElement;                     // +0xB0
        bool bHighlightOffscreen;                            // +0xB8
        OldScreenEffectControl pipfx;                        // +0xBC
        OldScreenEffectControl vatsfx;                       // +0x12C
        NiPointer<BSShaderAccumulator> spAccum;              // +0x1A0
        NiPointer<NiCamera> spCamera_PipboyAspect;           // +0x1A8
        NiPointer<NiCamera> spCamera_NativeAspect;           // +0x1B0
        NiPointer<NiCamera> spCamera_NativeAspect_LongRange; // +0x1B8
        int iCustomRenderTarget;                             // +0x1C0
        int iCustomSwapTarget;                               // +0x1C4
        BSTArray<LightParams, BSTArrayHeapAllocator> MainLightsA;        // +0x1C8
        BSTArray<LightParams, BSTArrayHeapAllocator> OffscreenLightsA;   // +0x1E0
        float fMenuDiffuseIntensity;                         // +0x1F8
        float fMenuEmitIntensity;                            // +0x1FC
        float fMenuDiffuseIntensityWA;                       // +0x200
        float fMenuEmitIntensityWA;                          // +0x204
        BSFixedString strName;                               // +0x208
        BSFixedString strScreenGeomName;                     // +0x210
        BSFixedString strScreenMaterialName;                 // +0x218
        BSFixedString strMaskedGeomName;                     // +0x220
        BSFixedString strMaskedMaterialName;                 // +0x228
        NiDirectionalLight* pDirectionalLight;               // +0x230
        NiPointer<ShadowSceneNode> spScreenSSN;              // +0x238
        NiPointer<ShadowSceneNode> spOffscreenSSN;           // +0x240
    };
}

struct UIMaskQuad
{
    float fLeft;    // field names are guesses
    float fTop;
    float fRight;
    float fBottom;
};

// A global block of shader state; its real name and most of its fields are unknown.
struct ShaderStateGlobals
{
    ShadowSceneNode* pShadowSceneNode;   // +0x00 (guess, from other functions)
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    float fTimerValues[5];         // +0x28 filled by BSShaderManager::UpdateTimers
    float fAccumulatedTime;        // +0x3C UpdateTimers adds fTimerValues[1] (guess)
    int iTimerValue4;              // +0x40 (int)fTimerValues[4] (guess)
    float fLoadedRangeCenterX;     // +0x44 set by BSShaderManager::SetLoadedRange (guess)
    float fLoadedRangeCenterY;     // +0x48 (guess)
    float fLoadedRangeHalfWidth;   // +0x4C (guess)
    float fLoadedRangeHalfHeight;  // +0x50 (guess)
    bool bInterior;                // +0x54 set by BSShaderManager::SetInterior
    uint32_t uiUnknown58;  // meaning unknown
    uint32_t uiUnknown5C;  // meaning unknown
    uint32_t uiUnknown60;  // meaning unknown
    uint32_t uiUnknown64;  // meaning unknown
    uint32_t uiUnknown68;  // meaning unknown
    uint32_t uiUnknown6C;  // meaning unknown
    float fMenuEmitIntensity;      // +0x70 (guess)
    float fMenuDiffuseIntensity;   // +0x74 (guess)
    uint32_t uiUnknown78;  // meaning unknown
    uint32_t uiUnknown7C;  // meaning unknown
    uint32_t uiUnknown80;  // meaning unknown
    uint32_t uiUnknown84;  // meaning unknown
    uint32_t uiUnknown88;  // meaning unknown
    float fFadeStartDistance;      // +0x8C read by the lighting shader (guess)
    float fFadeEndDistance;        // +0x90 (guess)
    uint32_t uiUnknown94;  // meaning unknown
    uint32_t uiUnknown98;  // meaning unknown
    uint32_t uiUnknown9C;  // meaning unknown
    uint32_t uiUnknownA0;  // meaning unknown
    uint32_t uiUnknownA4;  // meaning unknown
    uint32_t uiUnknownA8;  // meaning unknown
    uint32_t uiUnknownAC;  // meaning unknown
    uint32_t uiUnknownB0;  // meaning unknown
    uint32_t uiUnknownB4;  // meaning unknown
    uint32_t uiUnknownB8;  // meaning unknown
    uint32_t uiUnknownBC;  // meaning unknown
    NiColorA kDirectionalAmbient[4];       // +0xC0 set by BSShaderManager::SetDirectionalAmbientColors (guess)
    NiColorA kLocalDirectionalAmbient[4];  // +0x100 set by BSShaderManager::SetLocalDirectionalAmbientColors (guess)
    NiColorA kAmbientColor140;     // +0x140 set with the ambient colors, meaning unknown
    bool bAmbientFlag;             // +0x150 set with the ambient colors, meaning unknown
    uint32_t uiUnknown154;  // meaning unknown
    uint32_t uiUnknown158;  // meaning unknown
    uint32_t uiUnknown15C;  // meaning unknown
    uint32_t uiUnknown160;  // meaning unknown
    uint32_t uiUnknown164;  // meaning unknown
    uint32_t uiUnknown168;  // meaning unknown
    uint32_t uiUnknown16C;  // meaning unknown
    uint32_t uiUnknown170;  // meaning unknown
    uint32_t uiUnknown174;  // meaning unknown
    uint32_t uiUnknown178;  // meaning unknown
    uint32_t uiUnknown17C;  // meaning unknown
    uint32_t uiUnknown180;  // meaning unknown
    uint32_t uiUnknown184;  // meaning unknown
    uint32_t uiUnknown188;  // meaning unknown
    float fAccumulatedTime2;       // +0x18C UpdateTimers adds fTimerValues[1] (guess)
    uint32_t uiUnknown190;  // meaning unknown
    uint32_t uiUnknown194;  // meaning unknown
    uint32_t uiUnknown198;  // meaning unknown
    uint32_t uiUnknown19C;  // meaning unknown
    uint32_t uiUnknown1A0;  // meaning unknown
    uint32_t uiUnknown1A4;  // meaning unknown
    uint32_t uiUnknown1A8;  // meaning unknown
    uint32_t uiUnknown1AC;  // meaning unknown
    uint32_t uiUnknown1B0;  // meaning unknown
    uint32_t uiUnknown1B4;  // meaning unknown
    uint32_t uiUnknown1B8;  // meaning unknown
    uint32_t uiUnknown1BC;  // meaning unknown
    float fUIMaskQuadCount;        // +0x1C0 (guess)
    float fUIMaskEdgeSharpness;    // +0x1C4 (guess)
    float fUIPostAA;               // +0x1C8 1 when the renderer draws after AA (guess)
    float fUIOpacityAlpha;         // +0x1CC (guess)
    UIMaskQuad kUIMaskQuads[16];   // +0x1D0 (guess)
    NiColorA kUIMaskColors[16];    // +0x2D0 (guess)
};

extern ShaderStateGlobals BSShaderManager_St;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;  // the render target manager instance
extern BSGraphics::Renderer BSGraphics_gRenderer;             // the BSGraphics::Renderer instance
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                              // UI::pinstanceS
extern SettingT<INISettingCollection> Interface3D_fUIMaskRectEdgeSharpness;   // the INI setting fUIMaskRectEdgeSharpness:Interface (unbound in the map)

bool UI_CustomRenderHasMenus(UI* apUI, const BSFixedString& arName);   // UI::CustomRenderHasMenus

// src: PC_PDB_2019 0x140ae8780
void Interface3D::Renderer::RenderMain(unsigned int auiDestTarget)
{
    if (spScreenAttachedElementRoot)
    {
        BSGraphics_gRenderTargetManager.AcquireDepthStencil(3);

        unsigned int uiQuadCount = 0;
        if (strMaskedGeomName.QLength() || strMaskedMaterialName.QLength())
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(CachedQuadsLock);
            for (UIShaderFXInfo* pInfo = BackgroundFXInfosA.begin(), *pEnd = BackgroundFXInfosA.end(); pInfo != pEnd; ++pInfo)
            {
                if (pInfo->kColors.uiFlags & 1)
                {
                    float fWidth = pInfo->kRect.fRight - pInfo->kRect.fLeft;
                    float fHeight = pInfo->kRect.fBottom - pInfo->kRect.fTop;
                    UIMaskQuad kQuad;
                    kQuad.fLeft = pInfo->kRect.fLeft + fWidth * pInfo->kColors.kMaskRect.fLeft;
                    kQuad.fTop = pInfo->kRect.fTop + fHeight * pInfo->kColors.kMaskRect.fTop;
                    kQuad.fRight = pInfo->kRect.fLeft + fWidth * pInfo->kColors.kMaskRect.fRight;
                    kQuad.fBottom = pInfo->kRect.fTop + fHeight * pInfo->kColors.kMaskRect.fBottom;
                    BSShaderManager_St.kUIMaskQuads[uiQuadCount] = kQuad;
                    BSShaderManager_St.kUIMaskColors[uiQuadCount] = pInfo->kColors.kColor;
                    if ((bool)((pInfo->kColors.uiFlags >> 2) & 1))
                        BSShaderManager_St.kUIMaskQuads[uiQuadCount].fLeft = -BSShaderManager_St.kUIMaskQuads[uiQuadCount].fLeft;
                    ++uiQuadCount;
                }
                if (uiQuadCount == 16)
                    break;
            }
        }

        BSShaderManager_St.fUIMaskQuadCount = (float)uiQuadCount;
        BSShaderManager_St.fUIMaskEdgeSharpness = Interface3D_fUIMaskRectEdgeSharpness.uValue.f;
        BSShaderManager_St.fUIPostAA = bPostAA ? 1.0f : 0.0f;
        BSShaderManager_St.fUIOpacityAlpha = OpacityAlpha;

        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, auiDestTarget, BSGraphics::SRTM_DEFAULT);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        switch (postfx)
        {
        case POSTFX_FORWARD_A:
        case POSTFX_FORWARD_B:
            BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_DEFAULT, 0, false);
            break;
        default:
            BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_DEFAULT, 0, false);
            if (bClearDepthStencilMainScreen)
                BSGraphics_gRenderer.ClearDepthStencil(BSGraphics::CLEAR_DEPTH_STENCIL_TARGET_ALL);
            break;
        }
        if (bgmode == BGMODE_SOLID_COLOR)
            BSGraphics_gRenderer.ClearColor();
        BSGraphics_gRenderer.Flush();

        BSShaderManager_St.fMenuDiffuseIntensity = fMenuDiffuseIntensity;
        BSShaderManager_St.fMenuEmitIntensity = fMenuEmitIntensity;

        switch (postfx)
        {
        case POSTFX_FORWARD_A:
        case POSTFX_FORWARD_B:
            if (!bDefRenderMainScreen)
            {
                if (AlwaysRenderWhenEnabled
                    || (_Offscreen3DEnabled && (spOffscreenElement || (pHighlightedElement && bHighlightOffscreen)))
                    || UI_CustomRenderHasMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, strName))
                {
                    NiCamera* pCamera;
                    if (auiDestTarget == 60 || auiDestTarget == 61)
                        pCamera = spCamera_PipboyAspect;
                    else
                        pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
                    DrawModelForward(spScreenAttachedElementRoot, spScreenSSN, pCamera, auiDestTarget);
                }
                break;
            }
            // the main screen pass falls back to the normal draw
        default:
            {
                NiCamera* pCamera;
                if (auiDestTarget == 60 || auiDestTarget == 61)
                    pCamera = spCamera_PipboyAspect;
                else
                    pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
                DrawModel(spScreenAttachedElementRoot, spScreenSSN, pCamera, auiDestTarget, !bDefRenderMainScreen,
                          bClearDepthStencilMainScreen, !bPostAA);
            }
            break;
        }

        BSGraphics_gRenderTargetManager.ReleaseDepthStencil(3);
    }
}
}   // namespace ns_Interface3D_Renderer_RenderMain

// @f4 0x140ae8b60  game/interface/Interface3DRenderer.cpp:1521
namespace ns_Interface3D_Renderer_PresortRenderers {

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern char Interface3D_Renderers;
extern unsigned int Interface3D_Renderer_Create_data;

extern "C" unsigned int ArrayPartitionRecursive_Interface3D(void* apArray, bool* apLess, unsigned int auiFirst, unsigned int auiLast);
extern "C" void ArrayQuickSortRecursive_Interface3D(void* apArray, bool* apLess, unsigned int auiFirst, unsigned int auiLast);

namespace Interface3D {
class Renderer {
public:
    static void PresortRenderers();
};
}

// src: PC_PDB_2019 0x140ae8b60
void Interface3D::Renderer::PresortRenderers()
{
    Interface3D_RenderersRWLock.LockForWrite();
    {
        bool bLess;
        memset(&bLess, 0, sizeof bLess);
        unsigned int uiCount = Interface3D_Renderer_Create_data;
        if (uiCount > 1) {
            unsigned int uiLast = uiCount - 1;
            if (uiLast != 0) {
                unsigned int uiPivot = ArrayPartitionRecursive_Interface3D(&Interface3D_Renderers, &bLess, 0, uiLast);
                if (uiPivot != 0) {
                    ArrayQuickSortRecursive_Interface3D(&Interface3D_Renderers, &bLess, 0, uiPivot - 1);
                }
                if (uiPivot < Interface3D_Renderer_Create_data - 1) {
                    ArrayQuickSortRecursive_Interface3D(&Interface3D_Renderers, &bLess, uiPivot + 1, uiLast);
                }
            }
        }
    }
    Interface3D_RenderersRWLock.UnlockWrite();
}
}   // namespace ns_Interface3D_Renderer_PresortRenderers

// @f4 0x140ae97e0  game/interface/Interface3DRenderer.cpp:959
namespace ns_Interface3D_Renderer_DrawModelForward {
class NiCamera;
class ShadowSceneNode;
class BSShaderAccumulator;
class NiAVObject;

struct NiPoint3Raw
{
    float x, y, z;
};

struct BSGeometryPassEntry
{
    void* pad00;
    void* pad08;
    void* pPass;
    void* pad18;
};

class BSRenderPassOwner
{
public:
    uint8_t pad000[0x168];
    struct PassArray
    {
        BSGeometryPassEntry* data;
        uint32_t capacity;
        uint32_t pad;
        uint32_t size;
        BSGeometryPassEntry* begin() { return !size ? 0 : data; }
        BSGeometryPassEntry* end() { return !size ? 0 : data + size; }
    } Passes;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual BSRenderPassOwner* IsGeometry();

    bool QAppCulledFlag() const { return (uint32_t)(m_uFlags >> 14) & 1; }

    uint8_t pad008[0x100];
    uint64_t m_uFlags;
};

class NiCamera
{
public:
    uint8_t pad000[0xa0];
    NiPoint3Raw m_kWorldTranslate;
};

class BSShaderAccumulator
{
public:
    uint8_t pad000[0x558];
    ShadowSceneNode* pActiveShadowSceneNode;
    uint32_t uiRenderMode;
    uint32_t pad564;
    uint8_t pad568[8];
    NiPoint3Raw kEyePosition;
};


extern float real_3f800000;
extern float BSShaderManager_St_MenuScreenBlendParams_r;
extern bool BSShaderManager_St_bMenuScreenPremultAlpha;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern uint8_t BSGraphics_gState;
extern uint8_t BSGraphics_gRenderTargetManager;
extern uint8_t BSGraphics_gRenderer;

void BSShaderManager_SetShadowSceneNode(int index, ShadowSceneNode* node);
void BSGraphics_State_SetCameraData(void* state, const NiCamera* camera, bool immediate, float nearPlane, float farPlane);
void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator* accumulator);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* manager, int target, int mode, int slice, bool clear);
void BSShaderUtil_ClearRenderPasses(NiAVObject* object);
void BSGraphics_Renderer_ResetState(void* context);

namespace Interface3D
{
    class Renderer;
}

struct DrawPassFunctor
{
    Interface3D::Renderer* pRenderer;
    bool operator()(void* pass) const;
};

__declspec(noalias) bool Interface3DRenderer_lambda_3f04edbc_operator_call(const DrawPassFunctor* functor, void* pass);

inline bool DrawPassFunctor::operator()(void* pass) const
{
    return Interface3DRenderer_lambda_3f04edbc_operator_call(this, pass);
}

namespace Interface3D
{
    class Renderer
    {
    public:
        void DrawModel(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget, bool a, bool b, bool c);
        void DrawModelForward(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget);

        uint8_t pad000[0x48];
        float OpacityAlpha;
        bool bEnabled;
        bool _Offscreen3DEnabled;
        bool bHideScreenWhenDisabled;
        bool bUsePremultAlpha;
        uint8_t pad050[0x18];
        uint32_t omsize;
        uint32_t screenmode;
        uint32_t eMenuBlend;
        uint8_t pad074[0x12c];
        NiPointer<BSShaderAccumulator> spAccum;
    };
}

// src: PC_PDB_2019 0x140ae97e0
void Interface3D::Renderer::DrawModelForward(NiAVObject* apRoot, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiTarget)
{
    BSShaderManager_SetShadowSceneNode(4, apSSN);

    BSRenderPassOwner* pGeom = 0;
    if (apRoot->QAppCulledFlag())
        pGeom = apRoot->IsGeometry();

    if (pGeom)
    {
        float fBlend = 0.0f;
        float fOne = real_3f800000;
        BSGraphics_State_SetCameraData(&BSGraphics_gState, apCamera, false, fBlend, fOne);
        if (eMenuBlend != 0)
            fBlend = fOne;
        BSShaderManager_St_MenuScreenBlendParams_r = fBlend;
        BSShaderManager_St_bMenuScreenPremultAlpha = bUsePremultAlpha;
        BSShaderManager_St_fMenuScreenAlpha = OpacityAlpha;

        BSShaderManager_SetCurrentAccumulator(spAccum);
        DrawPassFunctor functor = { this };
        spAccum->pActiveShadowSceneNode = apSSN;
        spAccum->kEyePosition = apCamera->m_kWorldTranslate;
        spAccum->uiRenderMode = 0;

        for (BSGeometryPassEntry& entry : pGeom->Passes) { if (!functor(entry.pPass)) break; }


        if (omsize == 0)
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 3, BSGraphics::SRTM_NO_CLEAR, 0, false);
        BSShaderUtil_ClearRenderPasses(apRoot);
        BSGraphics_Renderer_ResetState(&BSGraphics_gRenderer);
    }
    else
    {
        DrawModel(apRoot, apSSN, apCamera, auiTarget, true, true, false);
    }
}
}   // namespace ns_Interface3D_Renderer_DrawModelForward

// @f4 0x140ae9b20  game/interface/Interface3DRenderer.cpp:1333
namespace ns_Interface3D_Renderer_SetupCamera {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern const float DEG_TO_RAD_Interface3DRenderer;  // degrees to radians

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
template <class T> struct NiRect {
  T left, right, top, bottom;
  NiRect() {}
  NiRect(T fLeft, T fRight, T fTop, T fBottom) : left(fLeft), right(fRight), top(fTop), bottom(fBottom) {}
};
extern void NiFrustum_ctor(NiFrustum *self, bool bOrtho);

class NiUpdateData {
public:
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiAVObject {
public:
  virtual ~NiAVObject();
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 16, true);
  }
  char pad08[0x120 - 8];
};
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);

class NiCamera : public NiAVObject {
public:
  NiCamera() throw();
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
  float m_fMinNearPlaneDist;
  float m_fMaxFarNearRatio;
  NiRect<float> m_kPort;
  float m_fLODAdjust;
  void SetViewPort(const NiRect<float> &kPort) { m_kPort = kPort; }
  char pad198[0x1a0 - 0x198];
};
extern void NiCamera_SetViewFrustum(NiCamera *self, const NiFrustum &kFrustum);
extern bool NiCamera_LookAtWorldPoint(NiCamera *self, const NiPoint3 &kWorldPt, const NiPoint3 &kWorldUp);

namespace Interface3D {
class Renderer {
  NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
};

// src: PC_PDB_2019 0x140ae9b20
NiCamera *Renderer::SetupCamera(float afFOV, float afAspect, float aNear, float aFar) {
  NiCamera *pCamera = new NiCamera;
  pCamera->SetViewPort(NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
  NiFrustum fr;
  NiFrustum_ctor(&fr, false);
  fr.m_fNear = aNear;
  fr.m_fFar = aFar;
  pCamera->m_fMaxFarNearRatio = aFar / aNear;
  float u = tanf(DEG_TO_RAD_Interface3DRenderer * afFOV * 0.15f);
  fr.m_bOrtho = false;
  fr.m_fLeft = -(u * afAspect);
  fr.m_fRight = u * afAspect;
  fr.m_fBottom = -u;
  fr.m_fTop = u;
  NiCamera_SetViewFrustum(pCamera, fr);
  NiCamera_LookAtWorldPoint(pCamera, NiPoint3(0.0f, 1.0f, 0.0f), NiPoint3(0.0f, 0.0f, 1.0f));
  pCamera->m_fMinNearPlaneDist = 1.0f;
  NiUpdateData kData;
  NiAVObject_Update(pCamera, kData);
  pCamera->m_fLODAdjust = 0.0f;
  return pCamera;
}
}
}   // namespace ns_Interface3D_Renderer_SetupCamera

// @f4 0x140ae9cd0  game/interface/Interface3DRenderer.cpp:1367
namespace ns_Interface3D_Renderer_SetupObject {
class NiAVObject;
// An empty tag object.
struct Tag {
};
void BSVisit_TraverseScenegraphNodes_lambda_e1396b87(void* b, const Tag& tag);

void Interface3D_Renderer_SetupObject(void* unused, NiAVObject* apObj)
{
    BSVisit_TraverseScenegraphNodes_lambda_e1396b87(apObj, Tag());
}
}   // namespace ns_Interface3D_Renderer_SetupObject

// @f4 0x140ae9d00  game/interface/Interface3DRenderer.cpp:182
namespace ns_Interface3D_Renderer_InitialOffscreenTarget {
struct Renderer
{
    const void* const* vtable;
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
    uint32_t state;
    uint32_t unk64;
    uint32_t kind;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    void* target;
    bool targetActive;
    uint8_t unkB9;
    uint16_t unkBA;
    uint32_t unkBC;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint32_t secondaryID;
    uint32_t primaryID;

    uint32_t SelectID(uint32_t id, uint32_t idleDefault) const
    {
        uint32_t result = id;
        if (result == 0xFFFFFFFF)
        {
            if (state - 2 <= 1)
                result = 0x3f;
            else
            {
                switch (kind)
                {
                case 0:
                    result = idleDefault;
                    break;
                case 1:
                    result = 0x3f;
                    break;
                case 2:
                    result = 0x40;
                    break;
                }
            }
        }
        return result;
    }

    uint32_t Interface3D_Renderer_InitialOffscreenTarget() const;
};

uint32_t Renderer::Interface3D_Renderer_InitialOffscreenTarget() const
{
    uint32_t result = primaryID;
    if (state == 0 || (target && targetActive))
        result = SelectID(secondaryID, 0x3c);
    else if (result == 0xFFFFFFFF)
    {
        if (state - 2 <= 1)
            result = 0x3f;
        else
        {
            switch (kind)
            {
            case 0:
                result = 0x3d;
                break;
            case 1:
                result = 0x3f;
                break;
            case 2:
                result = 0x40;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_Interface3D_Renderer_InitialOffscreenTarget

// @f4 0x140ae9da0  game/interface/Interface3DRenderer.cpp:153
// src: reasoned name. An object with a mode at +0x60, a style at +0x68 and an override at +0x1c0 (-1 for none).
struct ModeStyleChoice {
    char unk000[0x60];
    int32_t mode;      // 60
    char unk064[4];
    int32_t style;     // 68
    char unk06C[0x154];
    int32_t override;  // 1C0
};

// src: reasoned name. The override when set; else 0x3f for modes 2 and 3, else by style (0x3c, 0x3f, 0x40, or -1).
int32_t Interface3D_Renderer_FinalOffscreenTarget(const ModeStyleChoice* choice)
{
    int32_t result = choice->override;
    if (result == -1) {
        switch (choice->mode) {
        case 2:
        case 3:
            result = 0x3f;
            break;
        default:
            switch (choice->style) {
            case 0:
                result = 0x3c;
                break;
            case 1:
                result = 0x3f;
                break;
            case 2:
                result = 0x40;
                break;
            }
        }
    }
    return result;
}

// @f4 0x140ae9de0  game/interface/Interface3DRenderer.cpp:1380
// src: reasoned name. An object with three candidates and a selector byte at +0x58.
struct ThreeWayChoice {
    char unk000[0x58];
    bool second;              // 58
    char unk059[0x14f];
    void* forSpecial;         // 1A8
    void* normal;             // 1B0
    void* alternate;          // 1B8
};

// src: reasoned name. The candidate for kinds 0x3c and 0x3d; otherwise the alternate when the selector is set, else
// the normal one.
void* Interface3D_Renderer_PickCamera(ThreeWayChoice* choice, int32_t kind)
{
    if ((uint32_t)(kind - 0x3c) > 1) {
        return *(choice->second ? &choice->alternate : &choice->normal);
    }
    return choice->forSpecial;
}

// @f4 0x140ae9e10  game/interface/Interface3DRenderer.cpp:1487
namespace ns_Interface3D_Renderer_DisableDisplays {
struct Renderer;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

struct Renderer
{
    uint8_t pad0[0x90];
    void* m90;
    uint8_t pad98[0x8];
    unsigned int ma0;
    void DisableDisplays();
};

struct Object2
{
    uint8_t pad0[0x138];
    void* m138;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object4
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount;
};

void BSTArrayHeapAllocator_Deallocate(Object3*);
void BSShaderProperty_SetFlag(void*, int, int);
void BSShaderProperty_ClearRenderPasses(void*);

void Renderer::DisableDisplays()
{
    unsigned int i = 0;
    while (i < ma0)
    {
        Object2* sub = (Object2*)((void**)m90)[i];
        void* value3 = sub->m138;
        BSShaderProperty_SetFlag(sub->m138, 0 + 0x3c, 0);
        BSShaderProperty_SetFlag(value3, 0 + 0x37, 0);
        BSShaderProperty_ClearRenderPasses(value3);
        i = i + 1;
    }
    Object3* sub2 = (Object3*)&m90;
    unsigned __int64 value13 = (unsigned __int64)this;
    Object4* value14 = (Object4*)sub2->m0;
    if (sub2->m0 != 0)
    {
        unsigned __int64 value11 = (unsigned __int64)this;
        Object4* value12 = (Object4*)sub2->m0;
        if (sub2->m10 != 0)
        {
            int value6 = sub2->m10;
            void* value7 = sub2->m0;
            Object4* cur2 = (Object4*)value7;
            unsigned __int64 cur3 = (unsigned int)value6;
            do
            {
                if (cur2->m0 != 0)
                {
                    NiRefObject* value10 = cur2->m0;
                    long count0 = _InterlockedDecrement((long*)&cur2->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value10->vf1();
                    }
                }
                cur2 = (Object4*)((uint8_t*)cur2 + 0x8);
                cur3 = cur3 - 1;
            } while ((cur3) != 0);
            value11 = cur3;
            value12 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(sub2);
        sub2->m10 = 0;
        value13 = value11;
        value14 = value12;
    }
}
}   // namespace ns_Interface3D_Renderer_DisableDisplays

// @f4 0x140ae9f00  game/interface/Interface3DRenderer.cpp:1457
namespace ns_Interface3D_Renderer_ClearFXInfoArrays {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Renderer
{
    void* data;
    void* unk08;
    uint32_t count;
    uint32_t unk14;
    void* other;
    void* unk20;
    uint32_t otherCount;
    uint32_t unk2c;
    void* unk30;
    void ClearFXInfoArrays();
};

void Renderer::ClearFXInfoArrays()
{
    ScopedLock lock((void*)&unk30);

    if (data != 0)
        count = 0;
    if (other != 0)
        otherCount = 0;
}
}   // namespace ns_Interface3D_Renderer_ClearFXInfoArrays

// @f4 0x140ae9f50  game/interface/Interface3DRenderer.cpp:1701
namespace ns_Interface3D_Renderer_CloseOffScreenDebugMode {
extern "C" void* Interface3D_spOffscreenMenuDebugModeGeom;
extern "C" uint32_t Interface3D_uiDebugModeTarget;
extern "C" char BSGraphics_gRenderTargetManager;
extern "C" void BSGraphics_RenderTargetManager_SetRenderTargetPersistency(void* self, uint32_t a, uint32_t b);

struct Cls {
    void** vtable;
    volatile long refCount;
};

extern "C" void Interface3D_Renderer_CloseOffScreenDebugMode()
{
    if (Interface3D_spOffscreenMenuDebugModeGeom == nullptr) {
        return;
    }
    BSGraphics_RenderTargetManager_SetRenderTargetPersistency(&BSGraphics_gRenderTargetManager, Interface3D_uiDebugModeTarget, 0);
    Cls* obj = static_cast<Cls*>(Interface3D_spOffscreenMenuDebugModeGeom);
    if (obj == nullptr) {
        return;
    }
    Interface3D_spOffscreenMenuDebugModeGeom = nullptr;
    if (_InterlockedDecrement(&obj->refCount) == 0) {
        void** vt = obj->vtable;
        typedef void (*Fn)(Cls*);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj);
    }
}
}   // namespace ns_Interface3D_Renderer_CloseOffScreenDebugMode

// @f4 0x140aea570  game/interface/Interface3DRenderer.cpp:126
namespace ns_Interface3D_EnumerateRenderers {
typedef std::function<void(void*&)> HandlerCallback;

int Interface3D_EnumerateRenderersT(HandlerCallback* callback, bool skipDisabled);

// Invokes every registered handler through the callback, then destroys the
// callback object; returns the number of handlers invoked.
int Interface3D_EnumerateRenderers(HandlerCallback* apFn, bool abEnabledOnly)
{
    int count = Interface3D_EnumerateRenderersT(apFn, abEnabledOnly);
    apFn->~function();
    return count;
}
}   // namespace ns_Interface3D_EnumerateRenderers

// @f4 0x140aea610  game/interface/Interface3DRenderer.cpp:232
namespace ns_Interface3DRenderer_lambda_b1e03932_operator_call {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void Interface3D_Renderer_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void Interface3DRenderer_lambda_b1e03932_operator_call(void* unused, void* pR)
{
    if (pR == nullptr)
        return;

    Interface3D_Renderer_dtor(pR);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pR, false);
}
}   // namespace ns_Interface3DRenderer_lambda_b1e03932_operator_call

// @f4 0x140aea660  game/interface/Interface3DRenderer.cpp:232
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void Interface3D_Renderer_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Interface3DRenderer_lambda_b1e03932_helper_func_cdecl(void* object)
{
    if (object != 0) {
        Interface3D_Renderer_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
}

// @f4 0x140aea6c0  game/interface/Interface3DRenderer.cpp:268
namespace ns_Interface3DRenderer_lambda_2487eac1_ctor {
class BSFixedString;

// BSFixedString::BSFixedString(const BSFixedString&): shares the pooled string and adds a reference.
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source);

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source) { BSFixedString_ctor_2(this, &source); }

    const void* data;  // 00 (string pool entry)
};


// src: reasoned name (an 8-byte key paired with a pooled string; owner type unknown)
struct KeyedFixedString
{
    KeyedFixedString(const void* key, const BSFixedString& name);

    const void* key;     // 00
    BSFixedString name;  // 08
};

KeyedFixedString::KeyedFixedString(const void* key, const BSFixedString& name) :
    key(key),
    name(name)
{
}
}   // namespace ns_Interface3DRenderer_lambda_2487eac1_ctor

// @f4 0x140aea720  game/interface/Interface3DRenderer.cpp:719
namespace ns_Interface3DRenderer_lambda_6c82a404_operator_call {
class HandledKeyA720;
void Interface3D_Renderer_SetUpDisplayAndMask(HandledKeyA720* key);  // handles the key

// src: reasoned name. Handles the held key with 0x140ae7310 and returns 0.
uint32_t Interface3DRenderer_lambda_6c82a404_operator_call(HandledKeyA720* const* holder)
{
    Interface3D_Renderer_SetUpDisplayAndMask(*holder);
    return BSVisit::Continue;
}
}   // namespace ns_Interface3DRenderer_lambda_6c82a404_operator_call

// @f4 0x140aea750  game/interface/Interface3DRenderer.cpp:986
namespace ns_Interface3DRenderer_lambda_3f04edbc_operator_call {
class BSShaderProperty;
class BSShaderAccumulator;

class BSInstanceGroupPass;
class BSRenderPass
{
public:
    BSRenderPass() throw();
    ~BSRenderPass() throw();

    char* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    void* ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

class BSBatchRenderer
{
public:
    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiTechnique, bool abAlphaTest) throw();
};

struct RenderPassList
{
    BSRenderPass* pHead;
};

class BSGeometry
{
public:
    char Pad000[0x108];
    unsigned int uiFlags;
    char Pad10C[0x24];
    NiAlphaProperty* pAlphaProperty;
    BSShaderProperty* pShaderProperty;
};

struct MaterialColor
{
    char Pad00[0x48];
    float fR;
    float fG;
    float fB;
    float fA;
    char Pad58[0x2c];
    float fScale;
};

class BSShaderProperty
{
public:
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual void Vfn05();
    virtual void Vfn06();
    virtual void Vfn07();
    virtual void Vfn08();
    virtual void Vfn09();
    virtual void Vfn10();
    virtual void Vfn11();
    virtual void Vfn12();
    virtual void Vfn13();
    virtual void Vfn14();
    virtual void Vfn15();
    virtual void Vfn16();
    virtual void Vfn17();
    virtual void Vfn18();
    virtual void Vfn19();
    virtual void Vfn20();
    virtual void Vfn21();
    virtual void Vfn22();
    virtual void Vfn23();
    virtual void Vfn24();
    virtual void Vfn25();
    virtual void Vfn26();
    virtual void Vfn27();
    virtual void Vfn28();
    virtual void Vfn29();
    virtual void Vfn30();
    virtual void Vfn31();
    virtual void Vfn32();
    virtual void Vfn33();
    virtual void Vfn34();
    virtual void Vfn35();
    virtual void Vfn36();
    virtual void Vfn37();
    virtual void Vfn38();
    virtual void Vfn39();
    virtual void Vfn40();
    virtual void Vfn41();
    virtual void Vfn42();
    virtual RenderPassList* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator) throw();

    char Pad08[0x50];
    MaterialColor* pMaterial;
};

class BSShader
{
public:
    virtual ~BSShader();
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlphaProperty, BSShaderProperty* apShaderProperty) throw();

    char Pad008[0x110];
};

struct NiColorA
{
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}

    float r;
    float g;
    float b;
    float a;
};

class BSImagespaceShaderHUDGlassCopy
{
public:
    virtual void Vfn00();
    virtual void SetTarget(void* apTarget, bool abFlag) throw();
};

class AlphaBlendShader : public BSShader, public BSImagespaceShaderHUDGlassCopy
{
public:
    char Pad120[0x120];
    NiColorA kColor;
};

struct TargetSet
{
    char Pad000[0xb4];
    unsigned int uiCurrent;
    void* pTargets[11];
    bool bEnabled;
};

struct ShaderSet
{
    char Pad000[0x218];
    TargetSet* pTargetSet;
    char Pad220[0x458];
    BSImagespaceShaderHUDGlassCopy* pAlphaBlendShader;
};

struct ShaderManager
{
    char Pad00[0x18];
    ShaderSet* pShaders;
};

extern ShaderManager* ImageSpaceManager_pInstance;


class Interface3DRenderer
{
public:
    char Pad000[0x1a0];
    NiPointer<BSShaderAccumulator> spAccumulator;
};

struct RenderGeometryFunctor
{
    Interface3DRenderer* pRenderer;
};

// operator() of a lambda in Interface3DRenderer.cpp
bool Interface3DRenderer_lambda_3f04edbc_operator_call(RenderGeometryFunctor* apFunctor, BSGeometry* pgeom) throw()
{
    if (!(pgeom->uiFlags & 1)) {
        BSShaderProperty* pShaderProperty = pgeom->pShaderProperty;
        RenderPassList* pPasses = pShaderProperty->GetRenderPasses(pgeom, 0, apFunctor->pRenderer->spAccumulator);
        if (pPasses) {
            BSRenderPass pass;
            BSRenderPass* pCurrent = pPasses->pHead;
            if (pCurrent->uiPassEnum & 0x100000) {
                ShaderSet* pShaders = ImageSpaceManager_pInstance->pShaders;
                BSImagespaceShaderHUDGlassCopy* pSource = pShaders->pAlphaBlendShader;
                TargetSet* pTargetSet = pShaders->pTargetSet;
                AlphaBlendShader* pShader = static_cast<AlphaBlendShader*>(pSource);
                pShader->SetupGeometryAlphaBlending(pgeom->pAlphaProperty, pShaderProperty);
                MaterialColor* pMaterial = pShaderProperty->pMaterial;
                float fScale = pMaterial->fScale;
                pShader->kColor = NiColorA(pMaterial->fR * fScale, pMaterial->fG * fScale, pMaterial->fB * fScale, pMaterial->fA);
                void* pTarget = 0;
                if (pTargetSet->bEnabled) {
                    pTarget = pTargetSet->pTargets[pTargetSet->uiCurrent];
                }
                pShader->SetTarget(pTarget, false);
            } else {
                do {
                    BSBatchRenderer::RenderPassImmediately(pCurrent, pCurrent->uiPassEnum, true);
                    pCurrent = pCurrent->pNext;
                } while (pCurrent);
            }
        }
    }
    return true;
}
}   // namespace ns_Interface3DRenderer_lambda_3f04edbc_operator_call

// @f4 0x140aea8e0  game/interface/Interface3DRenderer.cpp:1368
namespace ns_Interface3DRenderer_lambda_e1396b87_operator_call {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Object2* vf6(Object*);
    uint8_t pad8[0x100];
    unsigned __int64 m108;
};

struct Object2
{
    uint8_t pad0[0xbc];
    int mbc;
    uint8_t padc0[0x48];
    unsigned __int64 m108;
    uint8_t pad110[0x90];
    int m1a0;
};

int Interface3DRenderer_lambda_e1396b87_operator_call(void* apArg1, Object* apNode)
{
    unsigned __int64 mask = apNode->m108 >> 0xe;
    if (((uint8_t)mask & 1) != 0)
    {
        Object2* result = apNode->vf6(apNode);
        if (result != 0)
        {
            result->m1a0 = 0x3f800000;
            (&result->m108)[0] |= 0x800;
            result->mbc = 0x3f800000;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_Interface3DRenderer_lambda_e1396b87_operator_call

// @f4 0x140aea930  game/interface/Interface3DRenderer.cpp:1376
namespace ns_Interface3DRenderer_lambda_e1396b87_helper_func_cdecl {
class Target
{
public:
    char pad00[0xbc];
    float scaleA;               // 0xbc
    char pad0c0[0x108 - 0xc0];
    uint64_t flags;             // 0x108
    char pad110[0x1a0 - 0x110];
    float scaleB;               // 0x1a0
    void SetFlag(uint64_t m) { flags |= m; }
    void Fill() { scaleB = 1.0f; flags |= 0x800; scaleA = 1.0f; }
};

class NiNode
{
public:
    virtual void v0(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v3();
    virtual void v4(); virtual void IsSwitchNode();
    virtual Target* GetTarget();      // 0x30

    int Interface3DRenderer_lambda_e1396b87_helper_func_cdecl();
    bool IsX() const { return (m_uFlags >> 14) & 1; }

    char pad08[0x100];
    uint64_t m_uFlags;             // 0x108
};

int NiNode::Interface3DRenderer_lambda_e1396b87_helper_func_cdecl()
{
    if (IsX())
    {
        Target* t = GetTarget();
        if (t)
        {
            t->scaleB = 1.0f;
            uint64_t* f = &t->flags;
            *f |= 0x800;
            t->scaleA = 1.0f;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_Interface3DRenderer_lambda_e1396b87_helper_func_cdecl

// @f4 0x140aea9b0  game/interface/Interface3DRenderer.cpp:1396
namespace ns_Interface3DRenderer_lambda_a877013e_operator_call {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Arr {
    void* data;
    uint64_t cap;
    uint32_t size;
    uint32_t unk14;
};

struct Arg1 {
    uint32_t val00;
    uint8_t flag04;
};

struct Renderer {
    Arr arr00;
    Arr arr18;
    BSReadWriteLock lock30;
    uint8_t unk38[0x14];
    uint8_t flag4c;
    uint8_t unk4d[6];
    uint8_t flag53;
};

extern "C" {
void Interface3D_Renderer_RenderPrepassesAndMenus(Renderer* arg2);
void Interface3D_Renderer_RenderMain(Renderer* arg2, uint32_t val);
}

void Interface3DRenderer_lambda_a877013e_operator_call(Arg1* self, Renderer* apR) {
    if (apR->flag53 == self->flag04) {
        if (apR->flag4c) {
            Interface3D_Renderer_RenderPrepassesAndMenus(apR);
            Interface3D_Renderer_RenderMain(apR, self->val00);
        }
        AutoWriteLock guard(&apR->lock30);
        if (apR->arr00.data) {
            apR->arr00.size = 0;
        }
        if (apR->arr18.data) {
            apR->arr18.size = 0;
        }
    }
}
}   // namespace ns_Interface3DRenderer_lambda_a877013e_operator_call

// @f4 0x140aeaa20  game/interface/Interface3DRenderer.cpp:1469
// src: reasoned name. An object whose virtual at slot 0x2d (+0x168) is called with false.
class SlotObject45 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Toggle(bool enable);  // slot 0x2d
};

// src: reasoned name. A visitor that switches each object off and stops after the first.
struct DisableObjectVisitor {
    uint32_t Interface3DRenderer_lambda_4866592b_operator_call(SlotObject45* object) const;
};

// Calls the object's slot 0x2d virtual with false and stops the walk (0).
uint32_t DisableObjectVisitor::Interface3DRenderer_lambda_4866592b_operator_call(SlotObject45* object) const
{
    object->Toggle(false);
    return 0;
}

// @f4 0x140aeaa40  game/interface/Interface3DRenderer.cpp:1472
// src: reasoned name. The object asked (virtual slot 45).
class Slot45Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Call(uint32_t value);  // 2D (reasoned name)
};

// src: reasoned name. Calls virtual slot 45 with 0 and returns 0.
uint32_t Interface3DRenderer_lambda_4866592b_helper_func_cdecl(Slot45Target* target)
{
    target->Call(0);
    return 0;
}

// @f4 0x140aeaae0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_NiPointer_BSGeometry_BSTArrayHeapAllocator {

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

class Element;

// A BSTArray of NiPointer<Element>: data, capacity, then the array base holding the size.
class PointerArray
{
public:
	struct Allocator
	{
		NiPointer<Element>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(const NiPointer<Element>& a_object);
	unsigned int AddUnique_NiPointer_BSGeometry_BSTArrayHeapAllocator(const NiPointer<Element>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray::AddUnique_NiPointer_BSGeometry_BSTArrayHeapAllocator(const NiPointer<Element>& arValue)
{
	unsigned int index = Find(arValue);
	if (index == 0xFFFFFFFF) {
		index = BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(arValue);
	}
	return index;
}
}   // namespace ns_AddUnique_NiPointer_BSGeometry_BSTArrayHeapAllocator

// @f4 0x140aeab40  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_Interface3D {
// src: PC_PDB_2019 0x140aeab40

enum UI_DEPTH_PRIORITY {
	UI_DEPTH_PRIORITY_DEFAULT = 0
};

namespace Interface3D {
	class Renderer {
	public:
		void* unk00;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
		unsigned long long CachedQuadsLock;
		float fClearColorR;
		float fClearColorG;
		float fClearColorB;
		float fClearColorA;
		float OpacityAlpha;
		bool bEnabled;
		bool bOffscreen3DEnabled;
		bool bHideScreenWhenDisabled;
		bool bUsePremultAlpha;
		bool bClearRenderTarget;
		unsigned int unk54;
		unsigned int unk58;
		unsigned int unk5c;
		unsigned int unk60;
		unsigned int highlightfx;
		unsigned int omsize;
		unsigned int screenmode;
		unsigned int eMenuBlend;
		UI_DEPTH_PRIORITY eDepth;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct RendererDepthFunctor {
	int operator()(Interface3D::Renderer* apLeft, Interface3D::Renderer* apRight) const
	{
		if (apLeft->eDepth == apRight->eDepth)
			return 0;
		return apLeft->eDepth < apRight->eDepth ? -1 : 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<Interface3D::Renderer*, RendererDepthFunctor, BSTArrayHeapAllocator>(BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>&, const RendererDepthFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_Interface3D

// @f4 0x140aeac30  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_Interface3D {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive_Interface3D(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_Interface3D(SortedArray10* arArray, SortCompare10* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_Interface3D(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0) {
            ArrayQuickSortRecursive_Interface3D(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_Interface3D

// @f4 0x140aeae10  game/interface/Interface3DRenderer.cpp:110
namespace ns_Interface3D_EnumerateRenderersT_lambda_2487eac1 {
struct Renderer {
    uint8_t unk00[0x4c];
    uint8_t flag4c;
    uint8_t unk4d[0x208 - 0x4d];
    uint64_t key208;
};

struct Query {
    Renderer** out;
    uint64_t key;
};

extern uint8_t Interface3D_RenderersRWLock;
extern Renderer** Interface3D_Renderers;
extern uint32_t Interface3D_Renderer_Create_data;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

uint32_t Interface3D_EnumerateRenderersT_lambda_2487eac1(Query* arFn, uint8_t abEnabledOnly)
{
    BSReadWriteLock_LockForRead(&Interface3D_RenderersRWLock);

    uint32_t count = Interface3D_Renderer_Create_data;
    uint32_t matched = 0;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (abEnabledOnly)
        {
            Renderer* entry = Interface3D_Renderers[index];
            if (entry->flag4c == 0)
                continue;
        }

        Renderer* entry = Interface3D_Renderers[index];
        if (entry->key208 == arFn->key)
        {
            *arFn->out = entry;
            count = Interface3D_Renderer_Create_data;
        }
        ++matched;
    }

    BSReadWriteLock_UnlockRead(&Interface3D_RenderersRWLock);
    return matched;
}
}   // namespace ns_Interface3D_EnumerateRenderersT_lambda_2487eac1

// @f4 0x140aeafc0  game/interface/Interface3DRenderer.cpp:110
namespace ns_Interface3D_EnumerateRenderersT_lambda_b1e03932 {

class Interface3DEnumHelper;

class MemoryManager {
    friend class Interface3DEnumHelper;
public:
    void Deallocate(void* ptr, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

namespace Interface3D {
    class Renderer {
        friend class Interface3DEnumHelper;
    private:
        ~Renderer();
    public:
        char unk00[0x4c];
        unsigned char unk4c;
    };
}

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern Interface3D::Renderer** Interface3D_Renderers;
extern unsigned int Interface3D_Renderer_Create_data;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

class Interface3DEnumHelper {
public:
    static unsigned int Enumerate(void* unused, bool flag);
};

unsigned int Interface3DEnumHelper::Enumerate(void* arFn, bool abEnabledOnly) {
    Interface3D_RenderersRWLock.LockForRead();
    unsigned int count = 0;
    for (unsigned int i = 0; i < Interface3D_Renderer_Create_data; ++i) {
        if (!abEnabledOnly || Interface3D_Renderers[i]->unk4c != 0) {
            Interface3D::Renderer* r = Interface3D_Renderers[i];
            if (r) {
                r->~Renderer();
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(r, false);
            }
            ++count;
        }
    }
    Interface3D_RenderersRWLock.UnlockRead();
    return count;
}
}   // namespace ns_Interface3D_EnumerateRenderersT_lambda_b1e03932

// @f4 0x140aeb090  game/interface/Interface3DRenderer.cpp:110
namespace ns_Interface3D_EnumerateRenderersT {
struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
    uint64_t g;
    uint64_t h;
    uint64_t i;
    uint32_t j;
    uint8_t flag;
};

extern uint8_t Interface3D_RenderersRWLock;
extern Item** Interface3D_Renderers;
extern uint32_t Interface3D_Renderer_Create_data;

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

uint32_t Interface3D_EnumerateRenderersT(const std::function<void(Item*)>& arFn, bool abEnabledOnly)
{
    BSReadWriteLock_LockForRead(&Interface3D_RenderersRWLock);
    uint32_t count = 0;
    for (uint32_t i = 0; i < Interface3D_Renderer_Create_data; ++i) {
        if (!abEnabledOnly || Interface3D_Renderers[i]->flag) {
            arFn(Interface3D_Renderers[i]);
            ++count;
        }
    }
    BSReadWriteLock_UnlockRead(&Interface3D_RenderersRWLock);
    return count;
}
}   // namespace ns_Interface3D_EnumerateRenderersT

// @f4 0x140aeb150  bscore/bstarrayalg.h:197
namespace ns_Find_Interface3D {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Interface3D(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Interface3D

// @f4 0x140aeb1a0  bscore/bstarrayalg.h:220
namespace ns_Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer

// @f4 0x140aeb1f0  bscore/bstarrayalg.h:197
namespace ns_Find_NiPointer_BSGeometry {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSGeometry(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSGeometry

// @f4 0x140aeb240  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry

// @f4 0x140aeb290  bsshader/BSFadeNode.h:318
namespace ns_BSFadeNode_ForEachGeometry_lambda_3f04edbc {
struct Element
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x8];
};

struct BSFadeNode
{
    uint8_t unknown000[0x168];
    Element* kGeomArray_pBuffer;
    uint8_t unknown170[0x8];
    uint32_t kGeomArray_iSize;
};

struct Target;

bool Interface3DRenderer_lambda_3f04edbc_operator_call(Target* target, void* value);

void BSFadeNode_ForEachGeometry_lambda_3f04edbc(BSFadeNode* object, Target* aFunc)
{
    uint32_t count = object->kGeomArray_iSize;
    Element* end = 0;
    Element* begin = 0;
    if (count != 0)
    {
        begin = object->kGeomArray_pBuffer;
        end = begin + count;
    }
    for (Element* element = begin; element != end; ++element)
    {
        if (!Interface3DRenderer_lambda_3f04edbc_operator_call(aFunc, element->unknown010))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_3f04edbc

// @f4 0x140aeb300  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_Interface3D(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_Interface3D(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_Interface3D_Renderer_lambda_1fde8508_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_Interface3D(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_Interface3D(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_Interface3D(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x140aeb380  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4866592b {
class NiNode;

// src: RTTI / vtable layout (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool culled);
};


class NiNode : public NiAVObject
{
public:
    char pad08[0x118];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The geometry visitor this traversal was instantiated with: makes every geometry visible again.
    struct ShowGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->SetAppCulled(false);
            return kContinue;
        }

        void* context;
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor visitor)
    {
        BSVisitControl result = kContinue;
        if (apAVObject) {
            BSGeometry* geometry = apAVObject->IsGeometry();
            if (geometry) {
                result = visitor(geometry);
            } else {
                NiNode* node = apAVObject->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, visitor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<ShowGeometryFunctor>(NiAVObject* object, ShowGeometryFunctor functor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4866592b

// @f4 0x140aeb440  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_6c82a404 {
extern "C" void Interface3D_Renderer_SetUpDisplayAndMask(void* a, void* g);

struct NiNode;
struct BSGeom {

};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* target;
    uint32_t operator()(BSGeom* g) const {
        Interface3D_Renderer_SetUpDisplayAndMask(target, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x140aeb440
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_6c82a404

// @f4 0x140aeb4f0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e1396b87 {
class NiAVObject;
class NiNode;


class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
public:
    uint32_t uiUnknown140; // meaning unknown
    uint32_t uiUnknown144; // meaning unknown
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    // Range and fade member names inferred from SetRange and IsVisible.
    float nearDistance, farDistance, currentFade;
};

// Stands in for the lambda of the caller in Interface3DRenderer.cpp (its compiler-generated name).
struct lambda_e1396b870cd182d102e4ddd0acf253e1
{
    void operator()(NiNode* node) const
    {
        if (node->m_uFlags.Get(14)) {
            BSFadeNode* fade = node->IsFadeNode();
            if (fade) {
                fade->currentFade = 1.0f;
                fade->m_uFlags.Set(0x800);
                fade->m_kWorldBound.m_fRadius = 1.0f;
            }
        }
    }
};

namespace BSVisit
{
    enum BSVisitControl { Continue, Stop };

    // src: PC_PDB_2019 0x140aeb4f0
    template <class Visitor>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const Visitor& visitor)
    {
        BSVisitControl control = Continue;
        if (ap3D) {
            NiNode* node = ap3D->IsNode();
            if (node) {
                visitor(node);
                const unsigned int count = node->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < count && control != Stop; ++i) {
                    NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                    if (child)
                        control = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
        return control;
    }

    template BSVisitControl TraverseScenegraphNodes(NiAVObject*, const lambda_e1396b870cd182d102e4ddd0acf253e1&);
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e1396b87

// @f4 0x140aeb5f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb610  bscore/BSTArray.inl:43
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb630  bscore/BSTArray.inl:43
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x140aeb650  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb7b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor {
struct Interface3D_Renderer;  // Interface3D::Renderer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Interface3D_RendererPtrArray::BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor

// @f4 0x140aeb880  bscore/BSTArray.inl:155
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
struct Holder
{
    void* resource;
    uint8_t unknown008[0x8];
    uint32_t value;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(Holder* holder);
void BSTArrayBase_dtor(uint32_t* value);
void BSTAlignedHeapArrayAllocatorBase_dtor(Holder* holder);

void BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(Holder* holder)
{
    if (holder->resource != NULL)
    {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(holder);
        holder->value = 0;
    }
    BSTArrayBase_dtor(&holder->value);
    BSTAlignedHeapArrayAllocatorBase_dtor(holder);
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x140aeb8c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor

// @f4 0x140aeb970
namespace ns_Interface3D_Renderer_LightParams_dtor {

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
// Two reference-counted pointers at +0x18 and +0x20; Interface3D_Renderer_LightParams_dtor releases them last to first.
struct LightParams
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void Interface3D_Renderer_LightParams_dtor();
};

void LightParams::Interface3D_Renderer_LightParams_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_Interface3D_Renderer_LightParams_dtor

// @f4 0x140aeb9c0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_ShadowSceneNode_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_ShadowSceneNode_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_ShadowSceneNode_operator_assign

// @f4 0x140aebae0  VC/functional:515
namespace ns_std_Func_class_operator_call_Interface3D {
// std::_Func_class<void, Interface3D::Renderer *>::operator()
// src: PDB 1.10.155

namespace Interface3D
{
// src: PDB 1.10.155
class Renderer;
} // namespace Interface3D

// Type-erased target of a std::function<void(Interface3D::Renderer *)>.
// The virtual slots follow std::_Func_base of this toolset: _Copy, _Move, _Do_call, _Target_type, _Delete_this.
class RendererCallableBase
{
public:
	virtual RendererCallableBase* Copy(void* where) = 0;
	virtual RendererCallableBase* Move(void* where) = 0;
	virtual void DoCall(Interface3D::Renderer*& renderer) = 0;
	virtual const std::type_info& TargetType() const = 0;
	virtual void DeleteThis(bool deallocate) = 0;
};

// std::function<void(Interface3D::Renderer *)>: inline storage for a small target, then the target itself.
class RendererCallable
{
public:
	void operator()(Interface3D::Renderer* renderer) const;

	void* m_storage[3];
	RendererCallableBase* m_impl;
};

void RendererCallable::operator()(Interface3D::Renderer* renderer) const
{
	RendererCallableBase* const impl = m_impl;
	if (impl == nullptr)
		std::_Xbad_function_call();
	impl->DoCall(renderer);
}
}   // namespace ns_std_Func_class_operator_call_Interface3D

// @f4 0x140aebb10
namespace ns_Interface3D_Renderer_LightParams_scalar_deleting_dtor {
struct LightParams;
struct NiLight;
struct NiAVObject;

struct LightParams
{
    uint8_t pad0[0x18];
    NiAVObject* m18; // +0x18
    NiLight* m20; // +0x20
};

struct NiLight
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Interface3D_Renderer_LightParams_scalar_deleting_dtor(LightParams* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        NiLight* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        NiAVObject* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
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
}   // namespace ns_Interface3D_Renderer_LightParams_scalar_deleting_dtor

// @f4 0x140aebba0
namespace ns_Interface3D_Renderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Interface3D_Renderer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Interface3D_Renderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Interface3D_Renderer_dtor(apArg1, apArg2);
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
}   // namespace ns_Interface3D_Renderer_scalar_deleting_dtor

// @f4 0x140aebc10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add

// @f4 0x140aebc70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add {
struct Object;
struct LightParams;
struct Elem2_0;
struct NiAVObject;
struct NiLight;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct LightParams
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	NiAVObject* p18;
	NiLight* p20;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	NiAVObject* p18;
	NiLight* p20;
};

struct NiAVObject
{
	char pad00[0x8];
	volatile long u8;
};

struct NiLight
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(Object* apThis, LightParams* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x28);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aValue->u0;
	v2->u4 = aValue->u4;
	v2->u8 = aValue->u8;
	v2->uc = aValue->uc;
	v2->u10 = aValue->u10;
	v2->p18 = aValue->p18;
	NiAVObject* p182 = aValue->p18;
	if (p182)
	{
	_InterlockedIncrement(&p182->u8);
	}
	v2->p18 = p182;
	v2->p20 = aValue->p20;
	NiLight* p202 = aValue->p20;
	if (p202)
	{
	_InterlockedIncrement(&p202->u8);
	}
	v2->p20 = p202;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add

// @f4 0x140aebd30  bscore/BSTArray.inl:584
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 0x00
    uint32_t capacity;  // 0x08
};

struct UIShaderFXInfo
{
    __m128 row[5];
};

class AlignedArray : public BSTAlignedHeapArrayAllocator<16>
{
public:
    uint32_t BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add(const UIShaderFXInfo* element);

    BSTArrayBase base;  // 0x10
};

uint32_t AlignedArray::BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add(const UIShaderFXInfo* aValue)
{
    uint32_t cap = capacity;
    AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(UIShaderFXInfo));
    if (index != 0xffffffff)
        new ((UIShaderFXInfo*)data + index) UIShaderFXInfo(*aValue);
    return index;
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x140aebdb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.


// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add

// @f4 0x140aebe20  bscore/BSTArray.inl:731
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_AddUninitialized {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Interface3D_RendererPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Interface3D_Renderer*));
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140aebe60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Interface3D {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Interface3D(HeapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace ns_BSTArray_AddUninitialized_Interface3D

// @f4 0x140aebea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UIShaderFXInfo {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x50-byte item and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_UIShaderFXInfo(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x50);
}
}   // namespace ns_BSTArray_AddUninitialized_UIShaderFXInfo

// @f4 0x140aebee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSGeometry;  // NiPointer<BSGeometry>

// BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>
struct NiPointerBSGeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometry>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140aebf20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Clear {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Interface3D_RendererPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Clear

// @f4 0x140aebfe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {
struct ScratchBuffer
{
    void* data;
    size_t capacity;
    uint32_t used;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(ScratchBuffer* buffer);

void BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(ScratchBuffer* buffer, bool abFreeMemory)
{
    if (buffer->data)
    {
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(buffer);
        buffer->used = 0;
    }
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear

// @f4 0x140aec010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Clear

// @f4 0x140aec090  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140aec0a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Interface3D {

class NiLight : public NiAVObject {};

template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};

namespace Interface3D {
class Renderer {
public:
    struct LightParams {
        int type;
        float spotFOV;
        NiPoint3 lookAtPos;
        NiPointer<NiAVObject> lookAtObject;
        NiPointer<NiLight> light;
    };
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140aec0a0
void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef Interface3D::Renderer::LightParams Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_Interface3D

// @f4 0x140aec120  bscore/BSTArray.inl:1452
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_DestructItems(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}

// @f4 0x140aec1f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_MoveItems {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Interface3D_RendererPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(Interface3D_Renderer*));
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_MoveItems

// @f4 0x140aec350  bscore/BSTArray.inl:1040
void BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140aec4b0  bsgraphics/win32/BSGraphicsRenderer.inl:919
namespace ns_BSGraphics_Renderer_SetTexture_Interface3DRenderer {
// The renderer's cached pipeline state.  src: reasoned name
struct RendererState {
    char unknown000[0x14];
    uint32_t dirtyTextures;
    uint32_t dirtyAddressModes;
    char unknown01c[0x3c4];
    void* textures[16];
    uint32_t addressModes[16];
};

// src: reasoned name
struct RendererContext {
    char unknown000[0x1b70];
    RendererState state;
};

// The thread's renderer context, else the shared one.  src: reasoned name
extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name
struct Renderer {
    void SetTexture(uint32_t slot, Texture* texture);
};

// Binds a texture to a pixel-shader slot, marking the slot dirty when the resource or address mode changes.
void Renderer::SetTexture(uint32_t auiStage, Texture* apTexture)
{
    void* resource = apTexture ? apTexture->resource : nullptr;
    RendererContext* context = BSGraphics_pCurContext;
    RendererState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->textures[auiStage] != resource) {
        state->textures[auiStage] = resource;
        uint32_t bit = 1 << auiStage;
        state->dirtyTextures |= bit;
        if (apTexture) {
            uint32_t mode = apTexture->addressMode;
            if (state->addressModes[auiStage] != mode) {
                state->addressModes[auiStage] = mode;
                state->dirtyAddressModes |= bit;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTexture_Interface3DRenderer

// @f4 0x140aec530  bsgraphics/win32/bsgraphicsrenderer_win32.h:855
struct RendererShadowState
{
    void BSGraphics_RendererShadowState_SetTextureStateDirty(int bit);

    uint8_t  unk00[0x18];
    uint32_t uiPSTextureStateDirty; // 0x18
};

// Sets the flag bit.
void RendererShadowState::BSGraphics_RendererShadowState_SetTextureStateDirty(int bit)
{
    uiPSTextureStateDirty |= 1 << bit;
}

// @f4 0x140aec550  bsshader/ImageSpaceEffectHUDGlass.h:65
// src: reasoned name. An object with a void* field at +0x108.
struct FieldHolder_ptr_108 {
    char unk00[0x108];
    void* field;  // 108
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void ImageSpaceEffectHUDGlass_SetUIFXInfoArrays(FieldHolder_ptr_108* holder, void* value)
{
    holder->field = value;
}

// @f4 0x140aec560  gamebryo/corelibs/nimain/NiCamera.inl:90
// src: REASONED copies the observed fields in order.
void CopyDword0To184And4To188And8To18CAndCTo190(uint32_t* dest, const uint32_t* src) {
    dest[97] = src[0];
    dest[98] = src[1];
    dest[99] = src[2];
    dest[100] = src[3];
}

// @f4 0x140aec590  Scaleform/src/gfx/gfx_player.h:1968
namespace ns_Scaleform_GFx_Movie_SetViewport {
struct Localm48;
class Movie;

struct Localm48
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
};

class Movie
{

public:
	virtual void V0();
	virtual void ProcessEvent();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(void*);
};

void Scaleform_GFx_Movie_SetViewport(Movie* apThis, int bufw, int bufh, int left, int top, int w, int h, unsigned int flags)
{
	Localm48 desc;
	desc.u0 = (unsigned int)bufw;
	desc.uc = (unsigned int)top;
	desc.u4 = (unsigned int)bufh;
	desc.u10 = (unsigned int)w;
	desc.u8 = (unsigned int)left;
	desc.u14 = (unsigned int)h;
	desc.u30 = 0x3f800000;
	desc.u28 = (unsigned int)flags;
	desc.u2c = 0x3f800000;
	desc.u20 = 0;
	desc.u18 = 0;
	apThis->V12(&desc);
}
}   // namespace ns_Scaleform_GFx_Movie_SetViewport

// @f4 0x142a82000  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a82050  game/interface/Interface3DRenderer.cpp:91
extern unsigned char Interface3D_Renderers[];
extern unsigned char Interface3D_Renderer_Create_data[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Interface3D_Renderers();

void init_Interface3D_Renderers()
{
    BSTArrayHeapAllocator_ctor(Interface3D_Renderers);
    BSTArrayBase_ctor(Interface3D_Renderer_Create_data);
    atexit_atonexit(atexit_Interface3D_Renderers);
}

// @f4 0x142a82080  game/interface/Interface3DRenderer.cpp:89
namespace ns_init_Interface3D_RenderersRWLock {
extern unsigned char Interface3D_RenderersRWLock[];
void BSReadWriteLock_ctor(void*);

void init_Interface3D_RenderersRWLock()
{
    BSReadWriteLock_ctor(Interface3D_RenderersRWLock);
}
}   // namespace ns_init_Interface3D_RenderersRWLock

// @f4 0x142a822c0  game/interface/Interface3DRenderer.cpp:85
void atexit_atonexit(void (*)());
void atexit_Interface3D_spOffscreenMenuDebugModeGeom();

void init_Interface3D_spOffscreenMenuDebugModeGeom()
{
    atexit_atonexit(atexit_Interface3D_spOffscreenMenuDebugModeGeom);
}

// @f4 0x142bcb550
namespace ns_atexit_Interface3D_Renderers {
struct ArrayEntry;

struct ArrayStorage
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

extern ArrayStorage Interface3D_Renderers;
extern uint32_t Interface3D_Renderer_Create_data;

void BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_DestructItems(ArrayStorage* storage, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void atexit_Interface3D_Renderers()
{
    if (Interface3D_Renderers.entries) {
        BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_DestructItems(&Interface3D_Renderers, 0, Interface3D_Renderer_Create_data);
        BSTArrayHeapAllocator_Deallocate(&Interface3D_Renderers);
        Interface3D_Renderer_Create_data = 0;
    }
    BSTArrayBase_dtor(&Interface3D_Renderer_Create_data);
    BSTArrayHeapAllocator_dtor(&Interface3D_Renderers);
}
}   // namespace ns_atexit_Interface3D_Renderers

// @f4 0x142bcb6b0
namespace ns_atexit_Interface3D_fUIMaskRectEdgeSharpness {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fUIMaskRectEdgeSharpness:Interface".
extern SettingT<INISettingCollection> Interface3D_fUIMaskRectEdgeSharpness;

// Exit-time destructor of the INI setting "fUIMaskRectEdgeSharpness:Interface".  src: STRING "fUIMaskRectEdgeSharpness:Interface" (the setting's key)
void DestroyINISetting_fUIMaskRectEdgeSharpness_Interface()
{
    Interface3D_fUIMaskRectEdgeSharpness.~SettingT();
}
}   // namespace ns_atexit_Interface3D_fUIMaskRectEdgeSharpness

// @f4 0x142bcb6f0
namespace ns_atexit_Interface3D_spOffscreenMenuDebugModeGeom {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Interface3D_spOffscreenMenuDebugModeGeom;

void atexit_Interface3D_spOffscreenMenuDebugModeGeom()
{
    NiRefObject* object = Interface3D_spOffscreenMenuDebugModeGeom;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Interface3D_spOffscreenMenuDebugModeGeom

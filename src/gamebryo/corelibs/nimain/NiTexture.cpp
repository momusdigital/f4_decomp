// Functions of gamebryo/corelibs/nimain/NiTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include "types/IRendererResourceManager.h"

// @f4 0x141ba4af0  gamebryo/corelibs/nimain/NiTexture.cpp:182
namespace ns_NiTexture_dtor {
extern "C" void NiTexture_RemoveTextureFromList(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* NiTexture_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiTexture {
    void* vtable;
    uint8_t unk08[8];
    uint8_t unk10[0x20];
    void* spStream;
    void* pRendererTexture;
};

struct RefCounted_141ba4af0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void NiTexture_dtor(NiTexture* self)
{
    void* rdx = self->pRendererTexture;
    self->vtable = &NiTexture_vftable;
    if (rdx != nullptr) {
        void* rcx = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<IRendererResourceManager*>(rcx)->DecRefTexture(rdx);
        self->pRendererTexture = nullptr;
    }
    NiTexture_RemoveTextureFromList(self);
    void* rcx = self->spStream;
    if (rcx != nullptr) {
        RefCounted_141ba4af0* rc = reinterpret_cast<RefCounted_141ba4af0*>(rcx);
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            delete reinterpret_cast<IRendererResourceManager*>(rcx);
        }
    }
    BSFixedString_dtor(&self->unk10);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiTexture_dtor

// @f4 0x141ba5050  gamebryo/corelibs/nimain/NiTexture.cpp:145
namespace ns_NiTexture_CreateStreaming {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context
extern __declspec(thread) bool NiTextureThreadData_AllowDegrade;       // the thread allows texture degrading

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// sets the thread's memory context for its lifetime
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& arString) throw();

    const char* pString;
};

// src: PC_PDB_2019 (NiObject, 0x10 bytes)
class NiObject
{
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);

    virtual ~NiObject();

protected:
    NiObject() throw();

    uint32_t m_uiRefCount;   // 08
};

namespace BSResource { class Stream; }

// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream>, reduced)
class StreamPointer
{
public:
    StreamPointer() : pObject(0) {}
    BSResource::Stream* pObject;
};

namespace BSGraphics { class Texture; }

// src: PC_PDB_2019 (NiTexture, 0x48 bytes)
class NiTexture : public NiObject
{
public:
    NiTexture() : uiFlags(0x400)
    {
        m_bIsDDX = true;
        m_bIsSRGB = true;
        pRendererTexture = 0;
        DesiredDegradeLevel = 0;
        SavedDegradeLevel = 0;
        AddTextureToList();
    }
    virtual ~NiTexture();

    static NiTexture* CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw();

protected:
    void AddTextureToList() throw();

public:
    BSFixedString m_kName;                  // 10
    uint32_t uiFlags;                       // 18
    NiTexture* m_pkPrev;                    // 20
    NiTexture* m_pkNext;                    // 28
    StreamPointer spStream;                 // 30
    BSGraphics::Texture* pRendererTexture;  // 38
    uint8_t DesiredDegradeLevel;            // 40
    uint8_t SavedDegradeLevel;              // 41
    bool m_bIsDDX : 1;                      // 42
    bool m_bIsSRGB : 1;
};

// the renderer's texture creation interface (slot 27 creates the streamed texture)
class IRendererResourceManager
{
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03();
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void CreateStreamingTexture(NiTexture* apTexture, const void* apUserDataIn, void* apUserDataOut) throw();
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern const char str_ddx[];   // "ddx"

// src: PC_PDB_2019 0x141ba5050
NiTexture* NiTexture::CreateStreaming(const void* apUserDataIn, void* apUserDataOut, const char* apFileName, bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade) throw()
{
    MemoryContextScope kContext(42);
    NiTexture* pTexture = new NiTexture;
    pTexture->m_bIsSRGB = abIsSRGB;
    if (aAllowDegrade && NiTextureThreadData_AllowDegrade) {
        pTexture->uiFlags |= 0x40;
    } else {
        pTexture->uiFlags &= ~0x40;
    }
    if (apFileName) {
        BSFixedString kFileName(apFileName);
        const char* pExtension = 0;
        const char* p = apFileName;
        int c = *p;
        while (c) {
            ++p;
            if (c == '.') {
                pExtension = p;
            }
            c = *p;
        }
        pTexture->m_bIsDDX = pExtension && !_stricmp(pExtension, str_ddx);
        pTexture->m_kName = kFileName;
    } else if (abIsDDXHint) {
        pTexture->m_bIsDDX = abIsDDXHint;
    }
    IRendererResourceManager_pInstance->CreateStreamingTexture(pTexture, apUserDataIn, apUserDataOut);
    return pTexture;
}
}   // namespace ns_NiTexture_CreateStreaming

// @f4 0x141ba5220  gamebryo/corelibs/nimain/NiTexture.cpp:171
namespace ns_NiTexture_CreateEmpty {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t NiTexture_vftable[];

struct NiTexture {
    void* vptr;
    uint64_t unk08;
    uint64_t m_kName;
    uint32_t uiFlags;
    uint32_t unk1c;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream;
    uint64_t pRendererTexture;
    uint8_t DesiredDegradeLevel;
    uint8_t SavedDegradeLevel;
    uint8_t state;
};

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void NiObject_ctor(void* object);
void BSFixedString_ctor(void* subobject);
void BSFixedString_operator_assign(void* subobject, void* source);
void NiTexture_AddTextureToList(NiTexture* texture);

NiTexture* NiTexture_CreateEmpty(void* kFileName, uint8_t abIsSRGB)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiTexture* texture = (NiTexture*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x48, 0, false);

    if (texture) {
        NiObject_ctor(texture);
        texture->vptr = NiTexture_vftable;
        BSFixedString_ctor(&texture->m_kName);
        texture->uiFlags = 0x400;
        (&texture->spStream)[0] = 0;
        texture->state |= 3;
        texture->pRendererTexture = 0;
        texture->DesiredDegradeLevel = 0x0; texture->SavedDegradeLevel = 0x0;
        NiTexture_AddTextureToList(texture);
    } else {
        texture = 0;
    }

    BSFixedString_operator_assign(&texture->m_kName, kFileName);
    texture->state &= 0xfd;
    texture->state |= (uint8_t)((abIsSRGB & 1) << 1);
    texture->uiFlags &= 0xfffffbff;
    return texture;
}
}   // namespace ns_NiTexture_CreateEmpty

// @f4 0x141ba5300  gamebryo/corelibs/nimain/NiTexture.cpp:197
namespace ns_NiTexture_IsBSTextureArray {
class NiTexture;

int NiTexture_IsBSTextureArray(const NiTexture*)
{
    return 0;
}
}   // namespace ns_NiTexture_IsBSTextureArray

// @f4 0x141ba5310  gamebryo/corelibs/nimain/NiTexture.cpp:273
namespace ns_NiTexture_GetMemorySize {
extern char BSGraphics_gRenderer;

void* BSGraphics_Renderer_GetTextureDataSize(void* table, void* key);

struct NiTexture {
    char unk00[0x38];
    void* pRendererTexture;  // 38
    void* GetMemorySize() const;
};

// src: reasoned; BSGraphics_Renderer_GetTextureDataSize in the global table for the object key, or null without a key. Name unknown.
void* NiTexture::GetMemorySize() const
{
    void* key = pRendererTexture;
    if (key) {
        return BSGraphics_Renderer_GetTextureDataSize(&BSGraphics_gRenderer, key);
    }
    return 0;
}
}   // namespace ns_NiTexture_GetMemorySize

// @f4 0x141ba5330  gamebryo/corelibs/nimain/NiTexture.cpp:291
namespace ns_NiTexture_GetTotalSize {
extern char BSGraphics_gRenderer;

void* BSGraphics_Renderer_GetTextureTotalSize(void* table, void* key);

struct NiTexture {
    char unk00[0x38];
    void* pRendererTexture;  // 38
    void* GetTotalSize() const;
};

// src: reasoned; BSGraphics_Renderer_GetTextureTotalSize in the global table for the object key, or null without a key. Name unknown.
void* NiTexture::GetTotalSize() const
{
    void* key = pRendererTexture;
    if (key) {
        return BSGraphics_Renderer_GetTextureTotalSize(&BSGraphics_gRenderer, key);
    }
    return 0;
}
}   // namespace ns_NiTexture_GetTotalSize

// @f4 0x141ba5350  gamebryo/corelibs/nimain/NiTexture.cpp:202
struct Renderer {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual unsigned int GetFormat(const void* tex);
};

extern "C" {
    extern Renderer* IRendererResourceManager_pInstance;
    extern const char* ppixelFormatNamesA[];
}

// src: PC_PDB_2019 0x141ba5350
const char* LocalFn(const void* tex) {
    unsigned int fmt = IRendererResourceManager_pInstance->GetFormat(tex);
    unsigned int idx;
    switch (fmt) {
    case 28:
        idx = 6;
        break;
    case 71:
    case 72:
        idx = 1;
        break;
    case 74:
    case 75:
        idx = 2;
        break;
    case 77:
    case 78:
        idx = 3;
        break;
    case 83:
    case 84:
        idx = 4;
        break;
    case 87:
    case 91:
        idx = 5;
        break;
    default:
        idx = 0;
        break;
    }
    return ppixelFormatNamesA[idx];
}

// @f4 0x141ba54a0  gamebryo/corelibs/nimain/NiTexture.cpp:334
namespace ns_NiTexture_GetDimensions {
class NiTexture;
extern "C" void BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_2(void* self, void* a, void* b, void* c, void* d);
extern "C" void* BSGraphics_gRenderer;

extern "C" void NiTexture_GetDimensions(void* self, uint32_t* arWidth, uint32_t* arHeight, uint32_t* arMipCount)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x38);
    if (p != nullptr) {
        BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_2(&BSGraphics_gRenderer, p, arWidth, arHeight, arMipCount);
        return;
    }
    *arWidth = 0;
    *arHeight = 0;
    *arMipCount = 0;
}
}   // namespace ns_NiTexture_GetDimensions

// @f4 0x141ba54e0  gamebryo/corelibs/nimain/NiTexture.cpp:361
namespace ns_NiTexture_GetDimensions_2 {
struct RenderResource;
struct RenderDevice;

struct NiTexture
{
    uint8_t textureState[0x38];
    RenderResource* pRendererTexture;
    void GetDimensions(uint32_t* width, uint32_t* height, uint32_t* depth, uint32_t* mipLevels) const;
};

extern RenderDevice BSGraphics_gRenderer;

void BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_3(RenderDevice* device, RenderResource* resource,
                   uint32_t* width, uint32_t* height, uint32_t* depth, uint32_t* mipLevels);

void NiTexture::GetDimensions(uint32_t* arWidth, uint32_t* arHeight,
                   uint32_t* arMipCount, uint32_t* arArrayCount) const
{
    RenderResource* resource = pRendererTexture;
    if (resource)
        BSGraphics_Renderer_GetTextureDimensions_BSGraphicsRenderer_3(&BSGraphics_gRenderer, resource, arWidth, arHeight, arMipCount, arArrayCount);
    else
    {
        *arWidth = 0;
        *arHeight = 0;
        *arMipCount = 0;
        *arArrayCount = 0;
    }
}
}   // namespace ns_NiTexture_GetDimensions_2

// @f4 0x141ba5530  gamebryo/corelibs/nimain/NiTexture.cpp:387
namespace ns_NiTexture_GetMinLOD {
namespace BSGraphics { class Texture; }
class NiTexture
{
public:
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    BSGraphics::Texture* pRendererTexture;
    unsigned short GetMinLOD() const;
};
extern unsigned char BSGraphics_gRenderer[];
extern unsigned short BSGraphics_Renderer_GetTextureMinLOD(void* renderer, BSGraphics::Texture* texture);

// src: PC_PDB_2019 0x141ba5530
unsigned short NiTexture::GetMinLOD() const
{
    unsigned short result = 0;
    if (pRendererTexture)
        result = BSGraphics_Renderer_GetTextureMinLOD(BSGraphics_gRenderer, pRendererTexture);
    return result;
}
}   // namespace ns_NiTexture_GetMinLOD

// @f4 0x141ba5550  gamebryo/corelibs/nimain/NiTexture.cpp:244
namespace ns_NiTexture_SetLoadLevel {
extern __declspec(thread) unsigned int NiTextureThreadData_iLoadLevel;

// src: reasoned; stores the thread-local value. Name unknown.
void NiTexture_SetLoadLevel(unsigned int aiLoadLevel)
{
    NiTextureThreadData_iLoadLevel = aiLoadLevel;
}
}   // namespace ns_NiTexture_SetLoadLevel

// @f4 0x141ba5580  gamebryo/corelibs/nimain/NiTexture.cpp:248
extern __declspec(thread) unsigned int NiTextureThreadData_iLoadLevel;

// src: reasoned; the thread-local value. Name unknown.
unsigned int NiTexture_QLoadLevel()
{
    return NiTextureThreadData_iLoadLevel;
}

// @f4 0x141ba55b0  gamebryo/corelibs/nimain/NiTexture.cpp:253
namespace ns_NiTexture_SetAllowDegrade {
extern __declspec(thread) unsigned char NiTextureThreadData_AllowDegrade;

// src: reasoned; stores the thread-local byte. Name unknown.
void NiTexture_SetAllowDegrade(bool aAllowDegrade)
{
    NiTextureThreadData_AllowDegrade = aAllowDegrade;
}
}   // namespace ns_NiTexture_SetAllowDegrade

// @f4 0x141ba55e0  gamebryo/corelibs/nimain/NiTexture.cpp:56
namespace ns_IsNameDDX {
extern unsigned char str_ddx[];
extern int (*imp_stricmp)(const char*, const char*);

bool IsNameDDX(const char* apName)
{
    const char* extension = nullptr;
    int current = *apName;
    while (current != 0)
    {
        ++apName;
        if (current == '.')
            extension = apName;
        current = *apName;
    }
    if (extension != nullptr && imp_stricmp(extension, (const char*)str_ddx) == 0)
        return true;
    return false;
}
}   // namespace ns_IsNameDDX

// @f4 0x141ba5670  gamebryo/corelibs/nimain/NiTexture.inl:17
namespace ns_NiTexture_ctor {
// src: PC_PDB_2019 0x141ba5670
// NiTexture::NiTexture()

class NiObject {
public:
    virtual void UnknownVirtual();
protected:
    NiObject();
private:
    void* m_pvBaseData;   // offset 8 within the 16-byte base
};

class BSFixedString {
public:
    BSFixedString();
private:
    const char* m_pchString;
};

struct BSTSmartPointerStream {
    void* m_pObject;
};

class NiTexture : public NiObject {
public:
    NiTexture();
protected:
    void AddTextureToList();
private:
    BSFixedString m_kName;             // 0x10
    unsigned int uiFlags;              // 0x18
    NiTexture* m_pkPrev;               // 0x20
    NiTexture* m_pkNext;               // 0x28
    BSTSmartPointerStream spStream;    // 0x30
    void* pRendererTexture;            // 0x38
    unsigned char DesiredDegradeLevel; // 0x40
    unsigned char SavedDegradeLevel;   // 0x41
    bool m_bIsDDX : 1;                 // 0x42 bit 0
    bool m_bIsSRGB : 1;                // 0x42 bit 1
};

NiTexture::NiTexture()
    : m_kName(),
      uiFlags(0x400),
      spStream(),
      m_bIsDDX(true),
      m_bIsSRGB(true),
      pRendererTexture(nullptr),
      DesiredDegradeLevel(0),
      SavedDegradeLevel(0)
{
    AddTextureToList();
}
}   // namespace ns_NiTexture_ctor

// @f4 0x141ba56c0
namespace ns_NiTexture_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiTexture;

void NiTexture_dtor(NiTexture* object);  // NiTexture's destructor

// src: RTTI (slot 0 of NiTexture's vtable, .?AVNiTexture@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTexture* object, unsigned int flags)
{
    NiTexture_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTexture_scalar_deleting_dtor

// @f4 0x141ba5720  gamebryo/corelibs/nimain/NiTexture.inl:45
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern uint64_t NiTexture_ms_pkHead;
extern uint64_t NiTexture_ms_pkTail;

void NiTexture_AddTextureToList(uint64_t self)
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
    const uint64_t value221 = NiTexture_ms_pkHead;
    NiTexture_ms_pkHead = (value221 == 0) ? self : value221;
    const uint64_t value451 = NiTexture_ms_pkTail;
    if (!(value451 == 0)) {
        *reinterpret_cast<uint64_t*>(value451 + 0x28) = self;
        const uint64_t value611 = NiTexture_ms_pkTail;
        *reinterpret_cast<uint64_t*>(self + 0x20) = value611;
    } else {
        *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    }
    NiTexture_ms_pkTail = self;
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
}

// @f4 0x141ba5790  gamebryo/corelibs/nimain/NiTexture.h:90
namespace ns_NiTexture_GetRTTI {
class NiRTTI;
extern char NiTexture_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NiTexture_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NiTexture_GetRTTI() const
{
    return &NiTexture_ms_RTTI;
}
}   // namespace ns_NiTexture_GetRTTI

// @f4 0x141ba57a0  gamebryo/corelibs/nimain/NiTexture.inl:64
namespace ns_NiTexture_RemoveTextureFromList {
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern uint64_t NiTexture_ms_pkHead;
extern uint64_t NiTexture_ms_pkTail;

struct NiTexture {
    uint8_t unknown0[32];
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    void RemoveTextureFromList();
};

void NiTexture::RemoveTextureFromList()
{
    EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
    const uint64_t value221 = NiTexture_ms_pkHead;
    if (!(value221 != reinterpret_cast<uintptr_t>(this))) {
        const uint64_t value311 = m_pkNext;
        NiTexture_ms_pkHead = value311;
    }
    const uint64_t value421 = NiTexture_ms_pkTail;
    if (!(value421 != reinterpret_cast<uintptr_t>(this))) {
        const uint64_t value511 = m_pkPrev;
        NiTexture_ms_pkTail = value511;
    }
    const uint64_t value621 = m_pkPrev;
    if (!(value621 == 0)) {
        const uint64_t value711 = m_pkNext;
        *reinterpret_cast<uint64_t*>(value621 + 0x28) = value711;
    }
    const uint64_t value791 = m_pkNext;
    if (!(value791 == 0)) {
        const uint64_t value881 = m_pkPrev;
        *reinterpret_cast<uint64_t*>(value791 + 0x20) = value881;
    }
    LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<uintptr_t>(NiTexture_ms_kTextureListCriticalSection)));
}
}   // namespace ns_NiTexture_RemoveTextureFromList

// @f4 0x142aeecd0  gamebryo/corelibs/nimain/NiTexture.cpp:24
namespace ns_init_NiTexture_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTexture_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTexture type by name.  src: STRING "NiTexture"
void init_NiTexture_ms_RTTI()
{
    NiRTTI_ctor(&NiTexture_ms_RTTI, "NiTexture", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiTexture_ms_RTTI

// @f4 0x142aeecf0  gamebryo/corelibs/nimain/NiTexture.cpp:28
namespace ns_init_NiTexture_ms_kTextureListCriticalSection {
extern unsigned char NiTexture_ms_kTextureListCriticalSection[];
extern unsigned char atexit_NiTexture_ms_kTextureListCriticalSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_NiTexture_ms_kTextureListCriticalSection()
{
    InitializeCriticalSection(&NiTexture_ms_kTextureListCriticalSection);
    atexit_atonexit((void (*)())&atexit_NiTexture_ms_kTextureListCriticalSection);
}
}   // namespace ns_init_NiTexture_ms_kTextureListCriticalSection

// @f4 0x142bfe030
namespace ns_atexit_NiTexture_ms_kTextureListCriticalSection {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NiTexture_ms_kTextureListCriticalSection;

void atexit_NiTexture_ms_kTextureListCriticalSection()
{
    DeleteCriticalSection(&NiTexture_ms_kTextureListCriticalSection);
}
}   // namespace ns_atexit_NiTexture_ms_kTextureListCriticalSection

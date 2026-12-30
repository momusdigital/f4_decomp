// Functions of bsgraphics/BSGraphicsRenderTargetManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/SettingLifetime.h"
#include "shared/SourceStruct.h"
#include "shared/BSTListHeapAllocator.h"
#include "enums/BSContainer.h"
#include "enums/BSGraphics.h"

// @f4 0x141d30db0  bsgraphics/BSGraphicsRenderTargetManager.cpp:165
namespace ns_BSGraphics_RenderTargetManager_ctor {
struct RenderTargetManager;

struct RenderTargetManager
{
    uint8_t pad0[0xf88];
    int mf88; // +0xf88
    int mf8c; // +0xf8c
    int mf90; // +0xf90
    int mf94; // +0xf94
    int mf98; // +0xf98
    int mf9c; // +0xf9c
    int mfa0; // +0xfa0
    int mfa4; // +0xfa4
    unsigned char mfa8; // +0xfa8
    uint8_t padfa9[0x3];
    int mfac; // +0xfac
    uint8_t padfb0[0x4];
    int mfb4; // +0xfb4
    void* mfb8; // +0xfb8
};

void BSGraphics_RenderTargetManager_InitializeTargets(RenderTargetManager*);

RenderTargetManager* BSGraphics_RenderTargetManager_ctor(RenderTargetManager* apArg1)
{
    apArg1->mf88 = 0x3f800000;
    apArg1->mf8c = 0x3f800000;
    apArg1->mf90 = 0x3f555555;
    apArg1->mf94 = 0x3f800000;
    apArg1->mf98 = 0x3ceeeeef;
    apArg1->mf9c = 0x3d911111;
    apArg1->mfa0 = 0x3e4ccccd;
    apArg1->mfa4 = 0x1010001;
    apArg1->mfa8 = 0;
    apArg1->mfac = 0x1e;
    (&apArg1->mfb4)[0] = 0;
    apArg1->mfb8 = 0;
    BSGraphics_RenderTargetManager_InitializeTargets(apArg1);
    return apArg1;
}
}   // namespace ns_BSGraphics_RenderTargetManager_ctor

// @f4 0x141d30e50  bsgraphics/BSGraphicsRenderTargetManager.cpp:178
namespace ns_BSGraphics_RenderTargetManager_SetFrameBufferProperties {
struct Block
{
    uint32_t v[8];
};

void BSGraphics_RenderTargetManager_SetFrameBufferProperties(Block* dst, const Block* arProperties)
{
    dst->v[0] = arProperties->v[0];
    dst->v[1] = arProperties->v[1];
    dst->v[2] = arProperties->v[2];
    dst->v[3] = arProperties->v[3];
    dst->v[4] = arProperties->v[4];
    dst->v[5] = arProperties->v[5];
    dst->v[6] = arProperties->v[6];
    dst->v[7] = arProperties->v[7];
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetFrameBufferProperties

// @f4 0x141d30e90  bsgraphics/BSGraphicsRenderTargetManager.cpp:193
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGraphics_RenderTargetManager_CreateRenderTarget {
#define BSTARRAY_SPECIAL_MEMBERS

struct lambda_c100f46497076713d9a37b42411e493b;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Adds one item at the end and gives its index (inline here; the game keeps a copy at 0x141d345c0).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            ::new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        return uiIndex;
    }

    // ForEach<lambda> for CreateRenderTarget's search: the shared map has no decorated name for this instance, so it
    // is declared under its address.
    bool ForEach(lambda_c100f46497076713d9a37b42411e493b& arFunctor);

private:
    // Adds one uninitialised item at the end (the game keeps a copy at 0x141d347d0).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, this->capacity, sizeof(T));
    }
};

namespace BSGraphics
{
enum Format
{
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 0x20 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;                  // 0x00
    unsigned int uiHeight;                 // 0x04
    Format eFormat;                        // 0x08
    unsigned int uiMultiSample;            // 0x0C
    bool bCopyable;                        // 0x10
    bool bSupportUnorderedAccess;          // 0x11
    bool bAllowMipGeneration;              // 0x12
    bool bForceLinear;                     // 0x13
    int iMipLevel;                         // 0x14
    unsigned int uiTextureTarget;          // 0x18
    bool bEnableFastClear;                 // 0x1C
};

struct DepthStencilTargetProperties
{
    char cData[0x18];
};

struct CubeMapRenderTargetProperties
{
    char cData[0x24];
};

class RenderTargetManager;

class Renderer
{
protected:
    friend class RenderTargetManager;
    unsigned int CreateRenderTarget(int aIndex, const wchar_t* apName, const RenderTargetProperties& arProperties);
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager, 4032 bytes)
class RenderTargetManager
{
public:
    // The game passes it in a byte and switches on it signed.  src: PC_PDB_2019 (enumerator names reasoned)
    enum TARGET_PERSISTENCY : char
    {
        TARGET_PERSISTENCY_POOLED = 0,
        TARGET_PERSISTENCY_ALWAYS = 1,
        TARGET_PERSISTENCY_NONE = 2
    };

    // src: PC_PDB_2019 (struct name; field names reasoned from SetRenderTargetPersistency 0x141d31540)
    struct Persistency
    {
        TARGET_PERSISTENCY eType;
        bool bPersistent;
    };

    struct TargetHandle;

    // A pooled target's properties and its handles.  src: PC_PDB_2019 (template name; layout reasoned, 0x28 bytes)
    template <class T>
    struct TTargetHandles
    {
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
        static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

        TTargetHandles() : pHandles(0) {}

        T Properties;              // 0x00
        TargetHandle* pHandles;    // 0x20
    };

    void CreateRenderTarget(int aIndex, const RenderTargetProperties& arProperties, TARGET_PERSISTENCY aPersistent);

    RenderTargetProperties pRenderTargetDataA[100];                 // 0x000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];      // 0xC80
    CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];     // 0xDA0
    unsigned int RenderTargetIdA[100];                              // 0xDC4
    unsigned int DepthStencilTargetIdA[12];                         // 0xF54
    unsigned int CubeMapRenderTargetIdA[1];                         // 0xF84
};
}

// The pooled-target search lambda of CreateRenderTarget (the shared map names its type
// lambda_c100f46497076713d9a37b42411e493b): the wanted properties and the handles it finds.
struct lambda_c100f46497076713d9a37b42411e493b
{
    const BSGraphics::RenderTargetProperties& arProperties;
    BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*& rphandles;
};

// src: reasoned names (file statics at these addresses; not in the shared map)
extern bool bForceAllRenderTarget_uValue_str;                                    // forces every target to be created at once
extern const wchar_t str_Render_target[];                         // the name handed to the renderer
extern BSGraphics::Renderer BSGraphics_gRenderer;                    // the renderer
extern BSGraphics::RenderTargetManager::TargetHandle* RenderTargetReservationA[100];
extern BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>* RenderTargetA[100];
extern BSGraphics::RenderTargetManager::Persistency RenderTargetPersistencyA[100];
extern BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*> RenderTargetHandleA;

// src: PC_PDB_2019 0x141d30e90
void BSGraphics::RenderTargetManager::CreateRenderTarget(int aIndex, const RenderTargetProperties& arProperties,
                                                         TARGET_PERSISTENCY aPersistent)
{
    if (bForceAllRenderTarget_uValue_str)
        aPersistent = TARGET_PERSISTENCY_ALWAYS;

    pRenderTargetDataA[aIndex] = arProperties;
    if (arProperties.iMipLevel >= 0)
        pRenderTargetDataA[aIndex].uiTextureTarget = RenderTargetIdA[arProperties.uiTextureTarget];

    RenderTargetPersistencyA[aIndex].eType = aPersistent;
    switch (aPersistent)
    {
    case TARGET_PERSISTENCY_POOLED:
        {
            RenderTargetIdA[aIndex] = 0xFFFFFFFF;
            RenderTargetReservationA[aIndex] = 0;
            TTargetHandles<RenderTargetProperties>* phandles = 0;
            {
                // the search lambda lives only for the ForEach call (a temporary in the game's source)
                lambda_c100f46497076713d9a37b42411e493b kFind = { arProperties, phandles };
                RenderTargetHandleA.ForEach(kFind);
            }
            if (!phandles)
            {
                phandles = new TTargetHandles<RenderTargetProperties>;
                phandles->Properties = arProperties;
                RenderTargetHandleA.Add(phandles);
            }
            RenderTargetA[aIndex] = phandles;
        }
        break;
    case TARGET_PERSISTENCY_ALWAYS:
        RenderTargetIdA[aIndex] = BSGraphics_gRenderer.CreateRenderTarget(aIndex, str_Render_target, pRenderTargetDataA[aIndex]);
        RenderTargetReservationA[aIndex] = reinterpret_cast<TargetHandle*>(-1);
        break;
    case TARGET_PERSISTENCY_NONE:
        RenderTargetReservationA[aIndex] = 0;
        RenderTargetA[aIndex] = 0;
        break;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_CreateRenderTarget
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d310c0  bsgraphics/BSGraphicsRenderTargetManager.cpp:267
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGraphics_RenderTargetManager_CreateDepthStencilTarget {
#define BSTARRAY_SPECIAL_MEMBERS

extern bool bForceAllRenderTarget_uValue_str;
extern const wchar_t str_Depth_stencil_target[];

namespace BSGraphics
{
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiArraySize;
        unsigned int uiMultiSample;
        unsigned int uiFlags;
        unsigned int uiPad;
    };

    class Renderer
    {
    protected:
        unsigned int CreateDepthStencilTarget(int aiTarget, const wchar_t* apName, const DepthStencilTargetProperties& arProperties);
        friend class RenderTargetManager;
    };

    struct DepthStencilGroup
    {
        DepthStencilGroup() : pFirst(0) {}
        void* operator new(size_t aSize)
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        DepthStencilTargetProperties kProperties;
        void* pFirst;
    };

    struct DepthStencilPersistencyEntry
    {
        signed char ePersistency;
        signed char cPad;
    };

    template <class T>
    class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        void Add(const T& arItem)
        {
            const unsigned int idx = AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                capacity,
                sizeof(T));
            if (idx != static_cast<unsigned int>(-1)) {
                T* pSlot = static_cast<T*>(data) + idx;
                if (pSlot) {
                    new (pSlot) T(arItem);
                }
            }
        }
    };

    struct FindGroupFunctor
    {
        const DepthStencilTargetProperties* pProperties;
        DepthStencilGroup** ppOutGroup;
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::DepthStencilPersistencyEntry DepthStencilTargetPersistencyA[13];
extern unsigned long long DepthStencilTargetReservationA[13];
extern BSGraphics::DepthStencilGroup* DepthStencilTargetA[13];
extern BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*> DepthStencilTargetHandleA;

extern "C" void BSTArray_ForEach_DepthStencilTargetProperties(
    BSGraphics::BSTArray<BSGraphics::DepthStencilGroup*>* apArray,
    const BSGraphics::FindGroupFunctor& arFunctor);

namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        enum TARGET_PERSISTENCY : signed char
        {
            TARGET_PERSISTENCY_DYNAMIC = 0,
            TARGET_PERSISTENCY_PERSISTENT = 1,
            TARGET_PERSISTENCY_NONE = 2
        };

        void CreateDepthStencilTarget(int aiTarget, const DepthStencilTargetProperties& arProperties, TARGET_PERSISTENCY aePersistency);

        unsigned char pad00[0xc80];
        DepthStencilTargetProperties kDepthStencilTargetProperties[30];
        unsigned char padF50[0x4];
        unsigned int uiDepthStencilTargetIDs[13];
    };
}

// src: PC_PDB_2019 0x141d310c0
void BSGraphics::RenderTargetManager::CreateDepthStencilTarget(
    int aIndex,
    const DepthStencilTargetProperties& arProperties,
    TARGET_PERSISTENCY aPersistent)
{
    if (bForceAllRenderTarget_uValue_str) {
        aPersistent = TARGET_PERSISTENCY_PERSISTENT;
    }

    kDepthStencilTargetProperties[aIndex] = arProperties;
    DepthStencilTargetPersistencyA[aIndex].ePersistency = aPersistent;

    switch (aPersistent) {
    case TARGET_PERSISTENCY_DYNAMIC:
    {
        uiDepthStencilTargetIDs[aIndex] = static_cast<unsigned int>(-1);
        DepthStencilTargetReservationA[aIndex] = 0;

        DepthStencilGroup* phandles = 0;
        {
            FindGroupFunctor functor;
            functor.pProperties = &arProperties;
            functor.ppOutGroup = &phandles;
            BSTArray_ForEach_DepthStencilTargetProperties(&DepthStencilTargetHandleA, functor);
        }

        if (!phandles) {
            phandles = new DepthStencilGroup();
            phandles->kProperties = arProperties;
            DepthStencilTargetHandleA.Add(phandles);
        }
        DepthStencilTargetA[aIndex] = phandles;
        break;
    }
    case TARGET_PERSISTENCY_PERSISTENT:
        uiDepthStencilTargetIDs[aIndex] = BSGraphics_gRenderer.CreateDepthStencilTarget(
            aIndex, str_Depth_stencil_target, kDepthStencilTargetProperties[aIndex]);
        DepthStencilTargetReservationA[aIndex] = static_cast<unsigned long long>(-1);
        break;
    case TARGET_PERSISTENCY_NONE:
        DepthStencilTargetReservationA[aIndex] = 0;
        DepthStencilTargetA[aIndex] = 0;
        break;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_CreateDepthStencilTarget
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d312d0  bsgraphics/BSGraphicsRenderTargetManager.cpp:325
namespace ns_BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget {
extern bool bForceAllRenderTarget_uValue_str;
extern unsigned MemoryManager_Instance_uiinitFence;
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
class MemoryManager {
public:
  static void UpdateInitState(char *, unsigned *);
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
namespace BSGraphics {
struct CubeMapRenderTargetProperties {
  unsigned uiWidth, uiHeight, eFormat, uiMultiSample;
  bool bSampleable;
  int iAlias, i360Alias, i360Group, i360TileHeight;
  bool operator==(const CubeMapRenderTargetProperties &rhs) const {
    return uiWidth == rhs.uiWidth && uiHeight == rhs.uiHeight &&
           eFormat == rhs.eFormat && uiMultiSample == rhs.uiMultiSample &&
           bSampleable == rhs.bSampleable && iAlias == rhs.iAlias &&
           i360Alias == rhs.i360Alias && i360Group == rhs.i360Group &&
           i360TileHeight == rhs.i360TileHeight;
  }
};
class Renderer {
  friend class RenderTargetManager;

protected:
  unsigned CreateCubeMapRenderTarget(int, const wchar_t *,
                                     const CubeMapRenderTargetProperties &);
};
class RenderTargetManager {
  char targetData[3488];
  CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];
  unsigned RenderTargetIdA[100], DepthStencilTargetIdA[12],
      CubeMapRenderTargetIdA[1];

public:
  template <class Props> struct TTargetHandles {
    Props Properties;
    void *TargetHandleL;
    TTargetHandles() : TargetHandleL(0) {}
  };
  enum TARGET_PERSISTENCY : signed char { Temporary, Persistent, External };
  void CreateCubeMapRenderTarget(int, const CubeMapRenderTargetProperties &,
                                 TARGET_PERSISTENCY);
};
typedef RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties>
    CubeHandles;
struct HandleIterator {
  CubeHandles **current;
  bool operator!=(const HandleIterator &other) const {
    return current != other.current;
  }
  HandleIterator &operator++() {
    ++current;
    return *this;
  }
  CubeHandles *&operator*() const { return *current; }
  HandleIterator(const HandleIterator &other) : current(other.current) {}
};
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase {
  HandleIterator BSTArray_begin_CubeMapRenderTargetProperties();
  HandleIterator BSTArray_end_CubeMapRenderTargetProperties();
  struct AllocatorFunctor {
    const void **vtable;
    BSTArrayHeapAllocator *allocator;
    AllocatorFunctor(BSTArrayHeapAllocator *owner)
        : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(owner) {}
    ~AllocatorFunctor() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }
  };
  void append(CubeHandles *h) {
    unsigned i;
    {
      AllocatorFunctor alloc(this);
      i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(alloc),
                           capacity, sizeof(h));
    }
    if (i != ~0u)
      ::new (static_cast<CubeHandles **>(data) + i) CubeHandles *(h);
  }
};
} // namespace BSGraphics
extern BSGraphics::HandleArray CubeMapRenderTargetHandleA;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::CubeHandles *CubeMapRenderTargetA[];
extern void *CubeMapRenderTargetReservationA[];
struct TargetMode {
  signed char mode;
  bool active;
};
extern TargetMode CubeMapRenderTargetPersistencyA[];
namespace BSGraphics {
// src: PC_PDB_2019 0x141d312d0
void RenderTargetManager::CreateCubeMapRenderTarget(
    int aIndex, const CubeMapRenderTargetProperties &arProperties,
    TARGET_PERSISTENCY aPersistent) {
  if (bForceAllRenderTarget_uValue_str)
    aPersistent = Persistent;
  pCubeMapRenderTargetDataA[aIndex] = arProperties;
  CubeMapRenderTargetPersistencyA[aIndex].mode = aPersistent;
  switch (aPersistent) {
  case Persistent:
    CubeMapRenderTargetIdA[aIndex] = BSGraphics_gRenderer.CreateCubeMapRenderTarget(
        aIndex, L"Cubemap target", pCubeMapRenderTargetDataA[aIndex]);
    break;
  case External:
    CubeMapRenderTargetReservationA[aIndex] = 0;
    CubeMapRenderTargetA[aIndex] = 0;
    break;
  case Temporary: {
    CubeMapRenderTargetIdA[aIndex] = ~0u;
    CubeMapRenderTargetReservationA[aIndex] = 0;
    CubeHandles *handles = 0;
    HandleIterator it = CubeMapRenderTargetHandleA.BSTArray_begin_CubeMapRenderTargetProperties();
    HandleIterator end = CubeMapRenderTargetHandleA.BSTArray_end_CubeMapRenderTargetProperties();
    auto visit = [&](CubeHandles *entry) {
      if (entry->Properties == arProperties) {
        handles = entry;
        return true;
      }
      return false;
    };
    for (HandleIterator cursor(it), last(end); cursor != last; ++cursor) {
      if (visit(*cursor))
        break;
    }
    if (!handles) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer),
                                     &MemoryManager_Instance_uiinitFence);
      handles = ::new (MemoryManager_Instance_cbuffer.Allocate(sizeof(CubeHandles), 0, false))
          CubeHandles;
      handles->Properties = arProperties;
      CubeMapRenderTargetHandleA.append(handles);
    }
    CubeMapRenderTargetA[aIndex] = handles;
    break;
  }
  }
}
} // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget

// @f4 0x141d31540  bsgraphics/BSGraphicsRenderTargetManager.cpp:253
namespace ns_BSGraphics_RenderTargetManager_SetRenderTargetPersistency {
extern "C" {
    extern uint8_t lambda_1472f570_operator_call_helper[];
}

extern "C" void BSGraphics_RenderTargetManager_SetRenderTargetPersistency(void* unused_rcx, int32_t aIndex, bool aPersistent)
{
    uint8_t* base = lambda_1472f570_operator_call_helper;
    if (*reinterpret_cast<int64_t*>(&base[0x6542660 + (aIndex * 8)]) != -1)
    {
        base[0x65429e1 + (aIndex * 2)] = aPersistent;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetRenderTargetPersistency

// @f4 0x141d31570  bsgraphics/BSGraphicsRenderTargetManager.cpp:589
namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth {
// src: PC_PDB_2019 0x141d31570
// unsigned int BSGraphics::RenderTargetManager::QCurrentRenderTargetWidth() const
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): the width of the render target bound in the current context's
// shadow state, else of its depth-stencil target, else 0.

namespace BSGraphics {

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;     // 84
    int32_t iDepthStencil;     // 88
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 32 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSGraphics::DepthStencilTargetProperties, 24 bytes)
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x18 - 0x08];
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    unsigned int QCurrentRenderTargetWidth() const;

    RenderTargetProperties pRenderTargetDataA[100];               // 000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];    // c80
};

unsigned int RenderTargetManager::QCurrentRenderTargetWidth() const
{
    RendererShadowState* state = GetCurrentShadowState();
    if (state->iRenderTarget >= 0)
        return pRenderTargetDataA[state->iRenderTarget].uiWidth;
    if (state->iDepthStencil > 0)
        return pDepthStencilTargetDataA[state->iDepthStencil].uiWidth;
    return 0;
}

}   // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth

// @f4 0x141d315e0  bsgraphics/BSGraphicsRenderTargetManager.cpp:603
namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight {
// src: PC_PDB_2019 0x141d315e0
// unsigned int BSGraphics::RenderTargetManager::QCurrentRenderTargetHeight() const
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): the height of the render target bound in the current context's
// shadow state, else of its depth-stencil target, else 0.

namespace BSGraphics {

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;     // 84
    int32_t iDepthStencil;     // 88
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

// src: PC_PDB_2019 (BSGraphics::RenderTargetProperties, 32 bytes)
struct RenderTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSGraphics::DepthStencilTargetProperties, 24 bytes)
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;    // 00
    unsigned int uiHeight;   // 04
    char unk08[0x18 - 0x08];
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    unsigned int QCurrentRenderTargetHeight() const;

    RenderTargetProperties pRenderTargetDataA[100];               // 000
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];    // c80
};

unsigned int RenderTargetManager::QCurrentRenderTargetHeight() const
{
    RendererShadowState* state = GetCurrentShadowState();
    if (state->iRenderTarget >= 0)
        return pRenderTargetDataA[state->iRenderTarget].uiHeight;
    if (state->iDepthStencil > 0)
        return pDepthStencilTargetDataA[state->iDepthStencil].uiHeight;
    return 0;
}

}   // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight

// @f4 0x141d31650  bsgraphics/BSGraphicsRenderTargetManager.cpp:617
namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTarget {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint32_t BSGraphics_RenderTargetManager_QCurrentRenderTarget()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (!(value241 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(value241 + 0x1bf4);
        return value331;
    } else {
        const uint64_t value401 = BSGraphics_pDefaultContext;
        const uint32_t value471 = *reinterpret_cast<const uint32_t*>(value401 + 0x1bf4);
        return value471;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentRenderTarget

// @f4 0x141d31690  bsgraphics/BSGraphicsRenderTargetManager.cpp:627
namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformRenderTarget {
// src: reasoned
struct RenderThreadState {
    char pad[0x1bf4];
    int32_t currentTarget;
};

// src: PC_PDB_2019 0x141d31690
struct RenderTargetManager {
    char pad[3524];
    uint32_t RenderTargetIdA[100];
    int QCurrentPlatformRenderTarget() const;
};

extern "C" uint32_t _tls_index;
extern __declspec(thread) RenderThreadState* BSGraphics_pCurContext;
extern RenderThreadState* BSGraphics_pDefaultContext;

int RenderTargetManager::QCurrentPlatformRenderTarget() const
{
    RenderThreadState* state = BSGraphics_pCurContext;
    int index;
    if (state)
        index = state->currentTarget;
    else
        index = BSGraphics_pDefaultContext->currentTarget;
    return RenderTargetIdA[index];
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformRenderTarget

// @f4 0x141d316e0  bsgraphics/BSGraphicsRenderTargetManager.cpp:637
namespace ns_BSGraphics_RenderTargetManager_QCurrentDepthStencilTarget {
extern __declspec(thread) void *BSGraphics_pCurContext;
extern void *BSGraphics_pDefaultContext;

uint32_t BSGraphics_RenderTargetManager_QCurrentDepthStencilTarget() {
  char *entry = static_cast<char *>(BSGraphics_pCurContext);
  if (entry) {
    return *reinterpret_cast<uint32_t *>(entry + 0x1bf8);
  }
  return *reinterpret_cast<uint32_t *>(static_cast<char *>(BSGraphics_pDefaultContext) +
                                       0x1bf8);
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentDepthStencilTarget

// @f4 0x141d31720  bsgraphics/BSGraphicsRenderTargetManager.cpp:647
namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformDepthStencilTarget {
// src: reasoned
struct RenderThreadState {
    char pad[0x1bf8];
    int32_t currentDepthStencilTarget;
};

// src: PC_PDB_2019 0x141d31720
struct RenderTargetManager {
    char pad[3924];
    uint32_t DepthStencilTargetIdA[12];
    int QCurrentPlatformDepthStencilTarget() const;
};

extern "C" uint32_t _tls_index;
extern __declspec(thread) RenderThreadState* BSGraphics_pCurContext;
extern RenderThreadState* BSGraphics_pDefaultContext;

int RenderTargetManager::QCurrentPlatformDepthStencilTarget() const
{
    RenderThreadState* state = BSGraphics_pCurContext;
    int index;
    if (state)
        index = state->currentDepthStencilTarget;
    else
        index = BSGraphics_pDefaultContext->currentDepthStencilTarget;
    return DepthStencilTargetIdA[index];
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformDepthStencilTarget

// @f4 0x141d31770  bsgraphics/BSGraphicsRenderTargetManager.cpp:657
// Returns the fixed value 0x6; what the value means is not known yet.
int BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil()
{
    return 0x6;
}

// @f4 0x141d31780  bsgraphics/BSGraphicsRenderTargetManager.cpp:677
namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTargetWidth {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    uint32_t QCurrentCubeMapRenderTargetWidth() const;
};
}

// src: PC_PDB_2019 0x141d31780
uint32_t BSGraphics::RenderTargetManager::QCurrentCubeMapRenderTargetWidth() const
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    return cubeMapRenderTargetData[state->currentCubeMapRenderTarget].width;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTargetWidth

// @f4 0x141d317d0  bsgraphics/BSGraphicsRenderTargetManager.cpp:687
namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTargetHeight {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    uint32_t QCurrentCubeMapRenderTargetHeight() const;
};
}

// src: PC_PDB_2019 0x141d317d0
uint32_t BSGraphics::RenderTargetManager::QCurrentCubeMapRenderTargetHeight() const
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    return cubeMapRenderTargetData[state->currentCubeMapRenderTarget].height;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTargetHeight

// @f4 0x141d31820  bsgraphics/BSGraphicsRenderTargetManager.cpp:697
namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTarget {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint32_t BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTarget()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (!(value241 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(value241 + 0x1bfc);
        return value331;
    } else {
        const uint64_t value401 = BSGraphics_pDefaultContext;
        const uint32_t value471 = *reinterpret_cast<const uint32_t*>(value401 + 0x1bfc);
        return value471;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentCubeMapRenderTarget

// @f4 0x141d31860  bsgraphics/BSGraphicsRenderTargetManager.cpp:707
namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformCubeMapRenderTarget {
struct RendererState {
    uint8_t unk00;
};

extern __declspec(thread) RendererState* BSGraphics_pCurContext;
extern RendererState* BSGraphics_pDefaultContext;

// The renderer state block of the calling thread, or the default one when the thread has none.
inline uint8_t* GetShadowState()
{
    RendererState* state = BSGraphics_pCurContext;
    if (state)
        return reinterpret_cast<uint8_t*>(state) + 0x1b70;
    return reinterpret_cast<uint8_t*>(BSGraphics_pDefaultContext) + 0x1b70;
}

// Holds a table of values (at +0xF84) indexed by a renderer state index.
struct RenderTargetManager {
    const uint32_t* GetValues() const { return reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xf84); }

    uint32_t BSGraphics_RenderTargetManager_QCurrentPlatformCubeMapRenderTarget() const;
};

// The table entry selected by the index at +0x8C of the calling thread's renderer state block.
uint32_t RenderTargetManager::BSGraphics_RenderTargetManager_QCurrentPlatformCubeMapRenderTarget() const
{
    int32_t mode = *reinterpret_cast<const int32_t*>(GetShadowState() + 0x8c);
    return GetValues()[mode];
}
}   // namespace ns_BSGraphics_RenderTargetManager_QCurrentPlatformCubeMapRenderTarget

// @f4 0x141d318b0  bsgraphics/BSGraphicsRenderTargetManager.cpp:382
namespace ns_BSGraphics_RenderTargetManager_SetCurrentRenderTarget {
// src: PC_PDB_2019 0x141d318b0
// void BSGraphics::RenderTargetManager::SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode)
// (BSGraphics/BSGraphicsRenderTargetManager.cpp): records the render target in the current context's shadow state
// (slot 0 only; the cube-map target is cleared) and binds the target's id through the renderer.

namespace BSGraphics {

enum SetRenderTargetMode
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk00[0x84];
    int32_t iRenderTarget;          // 84
    int32_t iDepthStencil;          // 88
    int32_t iCubeMapRenderTarget;   // 8c
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

class RenderTargetManager;

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
    friend class RenderTargetManager;

protected:
    void SetRenderTarget(RendererShadowState& arState, unsigned int auiIndex, int aiTarget,
                         SetRenderTargetMode aMode);
};

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context
extern BSGraphics::Renderer BSGraphics_gRenderer;                       // the renderer

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::RenderTargetManager)
class RenderTargetManager
{
public:
    void SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode);

    char pRenderTargetDataA[0xdc4];       // 000 RenderTargetProperties[100], DepthStencil..., CubeMap...
    unsigned int RenderTargetIdA[100];    // dc4
};

void RenderTargetManager::SetCurrentRenderTarget(int aIndex, int aRenderTarget, SetRenderTargetMode aMode)
{
    RendererShadowState* state = GetCurrentShadowState();
    state->iCubeMapRenderTarget = -1;
    if (aIndex == 0)
        state->iRenderTarget = aRenderTarget;
    int id = -1;
    if (aRenderTarget != -1)
        id = RenderTargetIdA[aRenderTarget];
    BSGraphics_gRenderer.SetRenderTarget(*state, aIndex, id, aMode);
}

}   // namespace BSGraphics
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentRenderTarget

// @f4 0x141d31940  bsgraphics/BSGraphicsRenderTargetManager.cpp:556
namespace ns_BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool copy);
};
}

// src: PC_PDB_2019 0x141d31940
void BSGraphics::RenderTargetManager::SetCurrentDepthStencilTarget(int aDepthStencilTarget, SetRenderTargetMode aMode, int aSlice, bool abUseHTILE)
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    state->currentDepthStencilTarget = aDepthStencilTarget;
    int platformTarget = depthStencilIndex[aDepthStencilTarget];
    if (state->depthStencilTarget != platformTarget || state->depthStencilTargetMode != aMode || aMode != SRTM_RESTORE || state->depthStencilSlice != aSlice) {
        state->stateUpdateFlags |= 1;
        state->depthStencilTarget = platformTarget;
        state->depthStencilTargetMode = aMode;
        state->depthStencilSlice = aSlice;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget

// @f4 0x141d319c0  bsgraphics/BSGraphicsRenderTargetManager.cpp:574
namespace ns_BSGraphics_RenderTargetManager_SetCurrentCubeMapRenderTarget {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentCubeMapRenderTarget(int target, SetRenderTargetMode mode, int view);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d319c0
void BSGraphics::RenderTargetManager::SetCurrentCubeMapRenderTarget(int aRenderTarget, SetRenderTargetMode aMode, int aView)
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    state->currentCubeMapRenderTarget = aRenderTarget;
    int platformTarget = aRenderTarget == -1 ? -1 : cubeMapIndex[aRenderTarget];
    if (state->cubeMapRenderTarget != platformTarget || state->cubeMapRenderTargetMode != aMode || state->cubeMapRenderTargetView != aView) {
        state->stateUpdateFlags |= 1;
        state->cubeMapRenderTarget = platformTarget;
        state->cubeMapRenderTargetView = aView;
        state->cubeMapRenderTargetMode = aMode;
    }
    BSGraphics_gRenderer.UpdateViewPort(*state, 0, 0, false);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentCubeMapRenderTarget

// @f4 0x141d31a60  bsgraphics/BSGraphicsRenderTargetManager.cpp:400
namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportCustomDimensions {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentViewportCustomDimensions(uint32_t width, uint32_t height);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d31a60
void BSGraphics::RenderTargetManager::SetCurrentViewportCustomDimensions(uint32_t aiWidth, uint32_t aiHeight)
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    BSGraphics_gRenderer.UpdateViewPort(*state, aiWidth, aiHeight, false);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportCustomDimensions

// @f4 0x141d31ac0  bsgraphics/BSGraphicsRenderTargetManager.cpp:417
namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportDefault {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d0b020
    void UpdateViewPort(RendererShadowState& state, uint32_t width, uint32_t height, bool forceRenderTargetDimensions);
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCurrentViewportDefault();
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d31ac0
void BSGraphics::RenderTargetManager::SetCurrentViewportDefault()
{
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    BSGraphics_gRenderer.UpdateViewPort(*state, 0, 0, !useDynamicResolutionViewportAsDefaultViewport);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportDefault

// @f4 0x141d31b20  bsgraphics/BSGraphicsRenderTargetManager.cpp:426
namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions {
struct RenderState {
    char pad[0x1b70];
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern char BSGraphics_gRenderer[];

void BSGraphics_Renderer_UpdateViewPort(void* a, void* state, uint64_t b, uint64_t c, bool flag);

void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions()
{
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    BSGraphics_Renderer_UpdateViewPort(BSGraphics_gRenderer, &s, 0, 0, true);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions

// @f4 0x141d31b80  bsgraphics/BSGraphicsRenderTargetManager.cpp:409
namespace ns_BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport {
struct RenderTargetManager {
    char m_pad[0xfa7];
    unsigned char m_value;
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool v);
};

void RenderTargetManager::SetUseDynamicResolutionViewportAsDefaultViewport(bool aUseDynamicResolutionViewport) { m_value = aUseDynamicResolutionViewport; }
}   // namespace ns_BSGraphics_RenderTargetManager_SetUseDynamicResolutionViewportAsDefaultViewport

// @f4 0x141d31e20  bsgraphics/BSGraphicsRenderTargetManager.cpp:432
namespace ns_BSGraphics_RenderTargetManager_SetEnableDynamicResolution {
// name: interlocked count at +0xfb4

// src: reasoned name (reference-count adjust on a field at 0xfb4: increment when not releasing,

void AdjustUsageCount(void* object, bool abEnableDynamicResolution)
{
    uint32_t* refCount = (uint32_t*)((char*)object + 0xfb4);
    if (!abEnableDynamicResolution) {
        _InterlockedIncrement((long*)refCount);
    } else if (*refCount > 0) {
        _InterlockedDecrement((long*)refCount);
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetEnableDynamicResolution

// @f4 0x141d31e50  bsgraphics/BSGraphicsRenderTargetManager.cpp:717
namespace ns_BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d35160
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureRenderTarget(uint32_t slot, int target, bool copy);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d31e50
void BSGraphics::RenderTargetManager::SetTextureRenderTarget(uint32_t slot, int target, bool copy)
{
    BSGraphics_gRenderer.SetTextureRenderTarget(slot, renderTargetIndex[target], copy);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager

// @f4 0x141d31f00  bsgraphics/BSGraphicsRenderTargetManager.cpp:728
namespace ns_BSGraphics_RenderTargetManager_SetTextureRenderTarget_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d35160
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }

    // src: reasoned name
    void SetTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy)
    {
        SetTextureRenderTarget(slot, target, copy);
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTextureAddressMode[slot] != addressMode) {
            state->psTextureAddressMode[slot] = addressMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d31f00
void BSGraphics::RenderTargetManager::SetTextureRenderTarget(uint32_t slot, int target, BSGraphics::TextureAddressMode addressMode, bool copy)
{
    BSGraphics_gRenderer.SetTextureRenderTarget(slot, renderTargetIndex[target], addressMode, copy);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureRenderTarget_TextureAddressMode

// @f4 0x141d31ff0  bsgraphics/BSGraphicsRenderTargetManager.cpp:737
namespace ns_BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager {
// One entry of the resource table (0x98 bytes); the resource pointer is the first field.  src: reasoned name
struct ResourceEntry {
    void* resource;
    char unknown008[0x90];
};

// The renderer's pending state.  src: reasoned name
struct PendingState {
    uint32_t dirty;
    char unknown004[0x10];
    uint32_t changedSlots;
    uint32_t clearedSlots;
    char unknown01c[0xc];
    bool changed;
    char unknown029[0x3b7];
    void* slots[16];
    uint32_t slotState[16];
};

// A per-thread renderer context.  src: reasoned name
struct RenderContext {
    char unknown000[0x1b70];
    PendingState state;
};

// An object mapping indices to resource-table rows at +0xf54.  src: reasoned name
struct RenderTargetManager {
    char unknown000[0xf54];
    int32_t rows[1];

    void BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(uint32_t slot, int32_t index);
};

extern ResourceEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[];
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// Binds the indexed resource to a slot of the pending renderer state, marking the slot changed.
void RenderTargetManager::BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager(uint32_t aStage, int32_t aDepthTarget)
{
    void* resource = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[rows[aDepthTarget]].resource;
    RenderContext* context = BSGraphics_pCurContext;
    PendingState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->slots[aStage] != resource) {
        state->slots[aStage] = resource;
        state->dirty |= 1;
        state->changed = true;
        uint32_t bit = 1 << aStage;
        state->changedSlots |= bit;
        if (state->slotState[aStage] != 0) {
            state->slotState[aStage] = 0;
            state->clearedSlots |= bit;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureDepth_BSGraphicsRenderTargetManager

// @f4 0x141d32090  bsgraphics/BSGraphicsRenderTargetManager.cpp:747
namespace ns_BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode {
struct SlotEntry
{
    void* slot;
    char pad[0x98 - 8];
};

struct ShaderState
{
    uint32_t dirtyFlags;                // 0x00
    char pad04[0x10];
    uint32_t slotMask;                  // 0x14
    uint32_t constMask;                 // 0x18
    char pad1c[0xc];
    uint8_t slotsDirty;                 // 0x28
    char pad29[0x360 - 0x29];
    uint32_t constants[32];             // 0x360
    void* slots[16];                    // 0x3e0
    uint32_t slotConstants[16];         // 0x460

    void SetSlot(uint32_t index, void* value)
    {
        if (slots[index] != value)
        {
            slots[index] = value;
            dirtyFlags |= 1;
            slotsDirty = 1;
            slotMask |= 1u << index;
            if (slotConstants[index] != 0)
            {
                slotConstants[index] = 0;
                constMask |= 1u << index;
            }
        }
    }

    void SetConstant(uint32_t index, uint32_t value)
    {
        if (constants[index] != value)
        {
            constants[index] = value;
            constMask |= 1u << index;
        }
    }
};

struct ShaderRenderContext
{
    char unknown[0x1b70];
    ShaderState state;
};

extern __declspec(thread) ShaderRenderContext* BSGraphics_pCurContext;
extern ShaderRenderContext* BSGraphics_pDefaultContext;
extern SlotEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[];

struct RenderTargetManager
{
    char pad[0xf54];
    int32_t slotMap[32];

    void BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(uint32_t index, int32_t which, uint32_t value);
};

void RenderTargetManager::BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(uint32_t aStage, int32_t aDepthTarget, uint32_t aMode)
{
    void* slot = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[slotMap[aDepthTarget]].slot;
    ShaderRenderContext* a = BSGraphics_pCurContext;
    ShaderState& s1 = a ? a->state : BSGraphics_pDefaultContext->state;
    s1.SetSlot(aStage, slot);
    ShaderRenderContext* b = BSGraphics_pCurContext;
    ShaderState& s2 = b ? b->state : BSGraphics_pDefaultContext->state;
    s2.SetConstant(aStage, aMode);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode

// @f4 0x141d32170  bsgraphics/BSGraphicsRenderTargetManager.cpp:756
namespace ns_BSGraphics_RenderTargetManager_SetTextureStencil_BSGraphicsRenderTargetManager {
// One entry of the resource table (0x98 bytes).  src: reasoned name
struct ResourceEntry {
    void* resource;
    char unknown008[0x90];
};

// The renderer's pending state.  src: reasoned name
struct PendingState {
    uint32_t dirty;
    char unknown004[0x10];
    uint32_t changedSlots;
    uint32_t clearedSlots;
    char unknown01c[0xd];
    bool changed;
    char unknown02a[0x3b6];
    void* slots[16];
    uint32_t slotState[16];
};

// A per-thread renderer context.  src: reasoned name
struct RenderContext {
    char unknown000[0x1b70];
    PendingState state;
};

// An object mapping indices to resource-table rows at +0xf54.  src: reasoned name
struct RenderTargetManager {
    char unknown000[0xf54];
    int32_t rows[1];

    void BSGraphics_RenderTargetManager_SetTextureStencil(uint32_t slot, int32_t index);
};

extern ResourceEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewStencil[];
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// Binds the indexed resource to a slot of the pending renderer state, marking the slot changed.
void RenderTargetManager::BSGraphics_RenderTargetManager_SetTextureStencil(uint32_t aStage, int32_t aStencilTarget)
{
    void* resource = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewStencil[rows[aStencilTarget]].resource;
    RenderContext* context = BSGraphics_pCurContext;
    PendingState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->slots[aStage] != resource) {
        state->slots[aStage] = resource;
        state->dirty |= 1;
        state->changed = true;
        uint32_t bit = 1 << aStage;
        state->changedSlots |= bit;
        if (state->slotState[aStage] != 0) {
            state->slotState[aStage] = 0;
            state->clearedSlots |= bit;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureStencil_BSGraphicsRenderTargetManager

// @f4 0x141d32210  bsgraphics/BSGraphicsRenderTargetManager.cpp:766
namespace ns_BSGraphics_RenderTargetManager_SetTextureStencil_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d35200
    void SetTextureStencil(uint32_t slot, int target)
    {
        void* view = depthStencilTargets[target].stencilResourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->stateUpdateFlags |= 1;
            state->stencilTextureBound = true;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }

    // src: PC_PDB_2019 0x141d35290
    void SetTextureStencil(uint32_t slot, int target, TextureAddressMode addressMode)
    {
        SetTextureStencil(slot, target);
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTextureAddressMode[slot] != addressMode) {
            state->psTextureAddressMode[slot] = addressMode;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureStencil(uint32_t slot, int target, TextureAddressMode addressMode);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d32210
void BSGraphics::RenderTargetManager::SetTextureStencil(uint32_t slot, int target, BSGraphics::TextureAddressMode addressMode)
{
    BSGraphics_gRenderer.SetTextureStencil(slot, depthStencilIndex[target], addressMode);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureStencil_TextureAddressMode

// @f4 0x141d322f0  bsgraphics/BSGraphicsRenderTargetManager.cpp:775
namespace ns_BSGraphics_RenderTargetManager_SetTextureCubeMap {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: reasoned name
    void SetTextureCubeMap(uint32_t slot, int target)
    {
        void* view = cubeMapRenderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->psTexture[slot] != view) {
            state->psTexture[slot] = view;
            state->psResourceModifiedBits |= 1 << slot;
            if (state->psTextureMinLodMode[slot] != 0) {
                state->psTextureMinLodMode[slot] = 0;
                state->psSamplerModifiedBits |= 1 << slot;
            }
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetTextureCubeMap(uint32_t slot, int target);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d322f0
void BSGraphics::RenderTargetManager::SetTextureCubeMap(uint32_t slot, int target)
{
    BSGraphics_gRenderer.SetTextureCubeMap(slot, cubeMapIndex[target]);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetTextureCubeMap

// @f4 0x141d32380  bsgraphics/BSGraphicsRenderTargetManager.cpp:878
namespace ns_BSGraphics_RenderTargetManager_SetVSTextureRenderTarget_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;          // 000
    uint32_t vsResourceModifiedBits;    // 004
    uint32_t vsSamplerModifiedBits;     // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;    // 014
    uint32_t psSamplerModifiedBits;     // 018
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t vsTextureAddressMode[16];  // 0DC
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    void* vsTexture[16];                // 160
    uint32_t vsTextureMinLodMode[16];   // 1E0
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t psTextureAddressMode[16];  // 360
    uint32_t psTextureFilterMode[16];   // 3A0
    void* psTexture[16];                // 3E0
    uint32_t psTextureMinLodMode[16];   // 460
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;      // 00
    void* copyResourceView;  // 08
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class Renderer
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    RenderTargetData renderTargets[103];  // A80

    // src: PC_PDB_2019 0x141d354f0
    void SetVSTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->vsTexture[slot] != view) {
            state->vsTexture[slot] = view;
            state->vsResourceModifiedBits |= 1 << slot;
            if (state->vsTextureMinLodMode[slot] != 0) {
                state->vsTextureMinLodMode[slot] = 0;
                state->vsSamplerModifiedBits |= 1 << slot;
            }
        }
    }

    // src: PC_PDB_2019 0x141d35480
    void SetVSTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy)
    {
        SetVSTextureRenderTarget(slot, target, copy);
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->vsTextureAddressMode[slot] != addressMode) {
            state->vsTextureAddressMode[slot] = addressMode;
            state->vsSamplerModifiedBits |= 1 << slot;
        }
    }
};


class RenderTargetManager
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint32_t unkDC0;
    int renderTargetIndex[100];  // DC4

    void SetVSTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d32380
void BSGraphics::RenderTargetManager::SetVSTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy)
{
    BSGraphics_gRenderer.SetVSTextureRenderTarget(slot, renderTargetIndex[target], addressMode, copy);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetVSTextureRenderTarget_TextureAddressMode

// @f4 0x141d32470  bsgraphics/BSGraphicsRenderTargetManager.cpp:893
namespace ns_BSGraphics_RenderTargetManager_SetVSTextureDepthStencil_TextureAddressMode {
// src: PC_PDB_2019 0x141d32470

namespace BSGraphics {

enum TextureAddressMode : int {};

typedef struct
{
    void* pTarget;              // +0x00
    uint8_t pad[0x98 - 8];
} TargetEntry;

typedef struct
{
    uint32_t m_flags0;          // +0x00
    uint32_t m_flagsStage;      // +0x04
    uint32_t m_flags2;          // +0x08
    uint8_t pad0[0x28 - 0x0c];
    uint8_t m_byte28;           // +0x28
    uint8_t pad1[0xdc - 0x29];
    uint32_t m_dwordDC[16];     // +0xdc
    uint8_t padDC[0x160 - 0xdc - 0x40];
    void* m_pStencil[16];       // +0x160, stride 8
    uint32_t m_dword1e0[16];    // +0x1e0, stride 4
} RenderState;

typedef class
{
public:
    void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode);
private:
    uint8_t pad0[0xf54];
    int m_targetId[4];          // +0xf54
} RenderTargetManager;

} // namespace BSGraphics

extern "C" __declspec(thread) char* BSGraphics_pCurContext;
extern "C" char* BSGraphics_pDefaultContext;
extern "C" BSGraphics::TargetEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[];

void BSGraphics::RenderTargetManager::SetVSTextureDepthStencil(
    unsigned int aStage, int aDepthStencilTarget, TextureAddressMode aeMode)
{
    uint32_t mode = (uint32_t)aeMode;
    void* pTarget = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[m_targetId[aDepthStencilTarget]].pTarget;

    void* pFinal;
    if (BSGraphics_pCurContext)
        pFinal = BSGraphics_pCurContext + 0x1b70;
    else
        pFinal = BSGraphics_pDefaultContext + 0x1b70;
    RenderState* pState = (RenderState*)pFinal;

    if (pState->m_pStencil[aStage] != pTarget)
    {
        pState->m_pStencil[aStage] = pTarget;
        pState->m_flags0 |= 1u;
        uint32_t mask = 1u << aStage;
        pState->m_byte28 = 1;
        pState->m_flagsStage |= mask;
        if (pState->m_dword1e0[aStage] != 0)
        {
            pState->m_dword1e0[aStage] = 0;
            pState->m_flags2 |= mask;
        }
    }

    void* pFinal2;
    if (BSGraphics_pCurContext)
        pFinal2 = BSGraphics_pCurContext + 0x1b70;
    else
        pFinal2 = BSGraphics_pDefaultContext + 0x1b70;
    RenderState* pState2 = (RenderState*)pFinal2;

    if (pState2->m_dwordDC[aStage] != mode)
    {
        pState2->m_dwordDC[aStage] = mode;
        uint32_t mask2 = 1u << aStage;
        pState2->m_flags2 |= mask2;
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetVSTextureDepthStencil_TextureAddressMode

// @f4 0x141d32550  bsgraphics/BSGraphicsRenderTargetManager.cpp:909
namespace ns_BSGraphics_RenderTargetManager_SetVSTextureRenderTarget_BSGraphicsRenderTargetManager {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: PC_PDB_2019 0x141d354f0
    void SetVSTextureRenderTarget(uint32_t slot, int target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->vsTexture[slot] != view) {
            state->vsTexture[slot] = view;
            state->vsResourceModifiedBits |= 1 << slot;
            if (state->vsTextureMinLodMode[slot] != 0) {
                state->vsTextureMinLodMode[slot] = 0;
                state->vsSamplerModifiedBits |= 1 << slot;
            }
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetVSTextureRenderTarget(uint32_t slot, int target, bool copy);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d32550
void BSGraphics::RenderTargetManager::SetVSTextureRenderTarget(uint32_t slot, int target, bool copy)
{
    BSGraphics_gRenderer.SetVSTextureRenderTarget(slot, renderTargetIndex[target], copy);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetVSTextureRenderTarget_BSGraphicsRenderTargetManager

// @f4 0x141d32600  bsgraphics/BSGraphicsRenderTargetManager.cpp:923
namespace ns_BSGraphics_RenderTargetManager_SetVSTextureDepthStencil_BSGraphicsRenderTargetManager {
// One entry of the resource table (0x98 bytes).  src: reasoned name
struct ResourceEntry {
    void* resource;
    char unknown008[0x90];
};

// The renderer's pending state.  src: reasoned name
struct PendingState {
    uint32_t dirty;
    uint32_t changedSlots;
    uint32_t clearedSlots;
    char unknown00c[0x1c];
    bool changed;
    char unknown029[0x137];
    void* slots[16];
    uint32_t slotState[16];
};

// A per-thread renderer context.  src: reasoned name
struct RenderContext {
    char unknown000[0x1b70];
    PendingState state;
};

// An object mapping indices to resource-table rows at +0xf54.  src: reasoned name
struct RenderTargetManager {
    char unknown000[0xf54];
    int32_t rows[1];

    void BSGraphics_RenderTargetManager_SetVSTextureDepthStencil(uint32_t slot, int32_t index);
};

extern ResourceEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[];
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// Binds the indexed resource to a slot of the pending renderer state, marking the slot changed.
void RenderTargetManager::BSGraphics_RenderTargetManager_SetVSTextureDepthStencil(uint32_t aStage, int32_t aDepthStencilTarget)
{
    void* resource = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[rows[aDepthStencilTarget]].resource;
    RenderContext* context = BSGraphics_pCurContext;
    PendingState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->slots[aStage] != resource) {
        state->slots[aStage] = resource;
        state->dirty |= 1;
        state->changed = true;
        uint32_t bit = 1 << aStage;
        state->changedSlots |= bit;
        if (state->slotState[aStage] != 0) {
            state->slotState[aStage] = 0;
            state->clearedSlots |= bit;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetVSTextureDepthStencil_BSGraphicsRenderTargetManager

// @f4 0x141d326a0  bsgraphics/BSGraphicsRenderTargetManager.cpp:938
namespace ns_BSGraphics_RenderTargetManager_SetCSTextureRenderTarget {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

    // src: reasoned name
    void SetCSTextureRenderTarget(uint32_t slot, uint32_t target, bool copy)
    {
        void* view = copy ? renderTargets[target].copyResourceView : renderTargets[target].resourceView;
        RenderThreadContext* context = BSGraphics_pCurContext;
        RendererShadowState* state;
        if (context) {
            state = &context->shadowState;
        } else {
            state = &BSGraphics_pDefaultContext->shadowState;
        }
        if (state->csTexture[slot] != view) {
            state->csTexture[slot] = view;
            state->csResourceModifiedBits |= 1 << slot;
            if (state->csTextureMinLodMode[slot] != 0) {
                state->csTextureMinLodMode[slot] = 0;
                state->csSamplerModifiedBits |= 1 << slot;
            }
        }
    }
};

struct CubeMapRenderTargetProperties
{
    uint32_t width;     // 00
    uint32_t height;    // 04
    uint32_t unk008, unk00C, unk010, unk014, unk018, unk01C, unk020;
};

class RenderTargetManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98;
    CubeMapRenderTargetProperties cubeMapRenderTargetData[1];   // DA0
    int renderTargetIndex[100];    // DC4
    int depthStencilIndex[12];     // F54
    int cubeMapIndex[1];           // F84
    uint32_t unkF88, unkF8C, unkF90, unkF94, unkF98, unkF9C, unkFA0;
    uint8_t unkFA4;
    uint8_t unkFA5;
    uint8_t unkFA6;
    bool useDynamicResolutionViewportAsDefaultViewport;   // FA7

    void SetCSTextureRenderTarget(uint32_t slot, int target, bool copy);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019 0x141d326a0
void BSGraphics::RenderTargetManager::SetCSTextureRenderTarget(uint32_t slot, int target, bool copy)
{
    BSGraphics_gRenderer.SetCSTextureRenderTarget(slot, renderTargetIndex[target], copy);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCSTextureRenderTarget

// @f4 0x141d32750  bsgraphics/BSGraphicsRenderTargetManager.cpp:952
namespace ns_BSGraphics_RenderTargetManager_SetCSTextureDepthStencil {
// One entry of the resource table (0x98 bytes).  src: reasoned name
struct ResourceEntry {
    void* resource;
    char unknown008[0x90];
};

// The renderer's pending state.  src: reasoned name
struct PendingState {
    uint32_t dirty;
    char unknown004[0x18];
    uint32_t changedSlots;
    uint32_t clearedSlots;
    char unknown024[0x4];
    bool changed;
    char unknown029[0x4f7];
    void* slots[16];
    uint32_t slotState[16];
};

// A per-thread renderer context.  src: reasoned name
struct RenderContext {
    char unknown000[0x1b70];
    PendingState state;
};

// An object mapping indices to resource-table rows at +0xf54.  src: reasoned name
struct RenderTargetManager {
    char unknown000[0xf54];
    int32_t rows[1];

    void BSGraphics_RenderTargetManager_SetCSTextureDepthStencil(uint32_t slot, int32_t index);
};

extern ResourceEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[];
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

// Binds the indexed resource to a slot of the pending renderer state, marking the slot changed.
void RenderTargetManager::BSGraphics_RenderTargetManager_SetCSTextureDepthStencil(uint32_t aStage, int32_t aDepthStencilTarget)
{
    void* resource = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pSRViewDepth[rows[aDepthStencilTarget]].resource;
    RenderContext* context = BSGraphics_pCurContext;
    PendingState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->slots[aStage] != resource) {
        state->slots[aStage] = resource;
        state->dirty |= 1;
        state->changed = true;
        uint32_t bit = 1 << aStage;
        state->changedSlots |= bit;
        if (state->slotState[aStage] != 0) {
            state->slotState[aStage] = 0;
            state->clearedSlots |= bit;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCSTextureDepthStencil

// @f4 0x141d327f0  bsgraphics/BSGraphicsRenderTargetManager.cpp:982
namespace ns_BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget {
// One render target's views, 48 bytes; the unordered access view comes first.
struct TargetData {
    void* uav;
    void* views[5];
};

// The renderer's pending state: dirty bits and the bound compute UAVs.
struct State {
    uint8_t unk00[0x24];
    uint32_t csUAVDirtyBits;
    uint8_t unk28[0x5e0 - 0x28];
    void* csUAV[8];
};

// A thread's renderer context, holding the pending state.
struct Context {
    uint8_t unk0000[0x1b70];
    State state;
};

extern TargetData BSGraphics_gRenderer_Data_pRenderTargetsA_0_pUAView[];
extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;

namespace BSGraphics {

void CheckCurrentThread();

// src: PC_PDB_2019 BSGraphics::RenderTargetManager
class RenderTargetManager {
public:
    void SetCSUnorderedAccessTarget(unsigned int aIndex, int aTarget);

    uint8_t unk000[0xdc4];
    unsigned int RenderTargetIdA[100];
};

// src: PC_PDB_2019 0x141d327f0
void RenderTargetManager::SetCSUnorderedAccessTarget(unsigned int aIndex, int aTarget)
{
    int id = aTarget;
    if (aTarget >= 0) {
        id = RenderTargetIdA[aTarget];
    }
    CheckCurrentThread();
    void* uav = 0;
    if (id != -1) {
        uav = BSGraphics_gRenderer_Data_pRenderTargetsA_0_pUAView[id].uav;
    }
    Context* context = BSGraphics_pCurContext;
    State* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->csUAV[aIndex] != uav) {
        state->csUAV[aIndex] = uav;
        state->csUAVDirtyBits |= 1 << aIndex;
    }
}

}
}   // namespace ns_BSGraphics_RenderTargetManager_SetCSUnorderedAccessTarget

// @f4 0x141d328c0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1007
// Does nothing (an empty override or callback).
void BSGraphics_RenderTargetManager_DecompressDepthStencilTarget()
{
}

// @f4 0x141d328d0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1018
// Does nothing (an empty override or callback).
void BSGraphics_RenderTargetManager_ResummarizeHTileDepthStencilTarget()
{
}

// @f4 0x141d328e0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1032
namespace ns_BSGraphics_RenderTargetManager_SaveRenderTargetToFile {
struct Renderer { char pad[0x10]; };
extern Renderer BSGraphics_gRenderer;
void BSGraphics_Renderer_SaveRenderTargetToFile(Renderer*, unsigned int, void*, void*, bool);
struct RenderTargetManager {
    char pad[0xdc4]; unsigned int ids[8];
    void BSGraphics_RenderTargetManager_SaveRenderTargetToFile(int index, void* a, void* b, bool c);
};
void RenderTargetManager::BSGraphics_RenderTargetManager_SaveRenderTargetToFile(int aTarget, void* apFilename, void* eFormat, bool aSaveAlphaChannel) {
    BSGraphics_Renderer_SaveRenderTargetToFile(&BSGraphics_gRenderer, ids[aTarget], apFilename, eFormat, aSaveAlphaChannel);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SaveRenderTargetToFile

// @f4 0x141d32910  bsgraphics/BSGraphicsRenderTargetManager.cpp:1047
namespace ns_BSGraphics_RenderTargetManager_SaveRenderTargetToTexture {
namespace BSGraphics {
class Renderer;
}
class BSRenderData;

extern BSGraphics::Renderer BSGraphics_gRenderer;

BSRenderData* BSGraphics_Renderer_SaveRenderTargetToTexture(BSGraphics::Renderer* renderer, uint32_t target, uint64_t unk1, uint64_t unk2, uint32_t unk3);

// The render target manager: the target behind each texture type, from 0xdc4.  src: modding community (F4SE BSRenderTargetManager)
class BSRenderTargetManager {
public:
    BSRenderData* GetRenderData(int type, uint64_t unk1, uint64_t unk2, uint32_t unk3);

    char unk00[0xdc4];
    uint32_t textureTargets[1];
};

// The render data of a texture type's target (callers pass 0, 1, 0).  src: modding community (F4SE 0.6.23)
BSRenderData* BSRenderTargetManager::GetRenderData(int aTarget, uint64_t aForceSRGB, uint64_t aMipMaps, uint32_t aeUsage)
{
    return BSGraphics_Renderer_SaveRenderTargetToTexture(&BSGraphics_gRenderer, textureTargets[aTarget], aForceSRGB, aMipMaps, aeUsage);
}
}   // namespace ns_BSGraphics_RenderTargetManager_SaveRenderTargetToTexture

// @f4 0x141d32930  bsgraphics/BSGraphicsRenderTargetManager.cpp:1059
namespace ns_BSGraphics_RenderTargetManager_AliasRenderTarget {
extern "C" {
    extern void* BSGraphics_gRenderer;
    void BSGraphics_Renderer_AliasRenderTarget(void* rcx, uint32_t edx, uint32_t r8d);
}

void BSGraphics_RenderTargetManager_AliasRenderTarget(void* rcx, int aTargetSrc, int aTargetAlias) {
    struct ParamStruct {
        uint8_t unk00[0xdc4];
        uint32_t data[1];
    };

    ParamStruct* self = static_cast<ParamStruct*>(rcx);
    int32_t idx_r8 = static_cast<int32_t>(aTargetAlias);
    int32_t idx_edx = static_cast<int32_t>(aTargetSrc);

    uint32_t val_r8 = self->data[idx_r8];
    uint32_t val_edx = self->data[idx_edx];

    BSGraphics_Renderer_AliasRenderTarget(&BSGraphics_gRenderer, val_edx, val_r8);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AliasRenderTarget

// @f4 0x141d32960  bsgraphics/BSGraphicsRenderTargetManager.cpp:1075
namespace ns_BSGraphics_RenderTargetManager_CopyRenderTargetToTexture {
class BSRenderTargetManager;

// The renderer's target table, handed each request by the id this manager keeps for the slot.  src: F4SE 0.6.23 (BSGraphics.h)
struct RenderTargetTable;
extern RenderTargetTable BSGraphics_gRenderer;

void BSGraphics_Renderer_CopyRenderTargetToTexture(RenderTargetTable* table, uint32_t id, void* arg1, void* arg2, bool flag);

class BSRenderTargetManager {
public:
    char unk0000[0xdc4];
    uint32_t targetIds[1];

    // Forwards a request for one render target slot to the global table.
    void SetCurrentRenderTarget(int slot, void* arg1, void* arg2, bool flag);
};

void BSRenderTargetManager::SetCurrentRenderTarget(int aTarget, void* apTexture, void* aMipMaps, bool acceptSrgbConversion)
{
    BSGraphics_Renderer_CopyRenderTargetToTexture(&BSGraphics_gRenderer, targetIds[aTarget], apTexture, aMipMaps, acceptSrgbConversion);
}
}   // namespace ns_BSGraphics_RenderTargetManager_CopyRenderTargetToTexture

// @f4 0x141d32990  bsgraphics/BSGraphicsRenderTargetManager.cpp:1087
namespace ns_BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard {
struct RenderTargetManager
{
    uint8_t unknown000[0xdc4];
    uint32_t unknownDC4[1];
    void CopyRenderTargetToClipboard(int index);
};

extern unsigned char BSGraphics_gRenderer[];

void BSGraphics_Renderer_CopyRenderTargetToClipboard(unsigned char*, uint32_t);

void RenderTargetManager::CopyRenderTargetToClipboard(int aTarget)
{
    BSGraphics_Renderer_CopyRenderTargetToClipboard(BSGraphics_gRenderer, unknownDC4[aTarget]);
}
}   // namespace ns_BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard

// @f4 0x141d329b0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1099
namespace ns_BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget {
namespace BSGraphics {
class Renderer;
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

void BSGraphics_Renderer_GenerateMipsForRenderTarget(BSGraphics::Renderer* renderer, uint32_t target);

// The render target manager: the target behind each texture type, from 0xdc4.  src: modding community (F4SE BSRenderTargetManager)
class BSRenderTargetManager {
public:
    void LockTextureType(int type);

    char unk00[0xdc4];
    uint32_t textureTargets[1];
};

// Locks the render target of a texture type.  src: modding community (F4SE 0.6.23)
void BSRenderTargetManager::LockTextureType(int aTarget)
{
    BSGraphics_Renderer_GenerateMipsForRenderTarget(&BSGraphics_gRenderer, textureTargets[aTarget]);
}
}   // namespace ns_BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget

// @f4 0x141d329d0  bsgraphics/BSGraphicsRenderTargetManager.cpp:783
namespace ns_BSGraphics_RenderTargetManager_AcquireRenderTarget {
struct GlobalTable {
    uint8_t unknown000[0x65422d0];
    uint64_t unknown65422d0[1];
    uint8_t unknown65422d8[0x388];
    uint64_t unknown6542660[1];
    uint8_t unknown6542668[0x378];
    uint16_t unknown65429e0[1];
};

extern "C" GlobalTable lambda_1472f570_operator_call_helper;

struct RenderTargetProperties {
    uint8_t unknown000[0x20];
};

struct RenderTargetManager {
    RenderTargetProperties unknown000[1];
    uint8_t unknown020[0xda4];
    uint32_t unknown0dc4[1];
    void AcquireRenderTarget(int index);
};

extern "C" void BSGraphics_RenderTargetManager_AcquireTarget_RenderTargetProperties(RenderTargetManager* object, int index, uint16_t size, RenderTargetProperties* source, uint32_t* dest, uint64_t* table, uint64_t value);

void RenderTargetManager::AcquireRenderTarget(int aRenderTarget)
{
    int64_t wideIndex = aRenderTarget;
    uint64_t value = lambda_1472f570_operator_call_helper.unknown65422d0[wideIndex];
    RenderTargetProperties* source = &unknown000[wideIndex];
    uint32_t* dest = &unknown0dc4[wideIndex];
    uint64_t* table = &lambda_1472f570_operator_call_helper.unknown6542660[wideIndex];
    uint16_t size = lambda_1472f570_operator_call_helper.unknown65429e0[wideIndex];
    BSGraphics_RenderTargetManager_AcquireTarget_RenderTargetProperties(this, aRenderTarget, size, source, dest, table, value);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireRenderTarget

// @f4 0x141d32a40  bsgraphics/BSGraphicsRenderTargetManager.cpp:793
#pragma push_macro("persistencyArray")
#pragma push_macro("reservationArray")
namespace ns_BSGraphics_RenderTargetManager_ReleaseRenderTarget {
extern "C" char __ImageBase;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyRenderTarget(unsigned char* renderer, int targetIndex);
extern "C" long _InterlockedDecrement(volatile long* addend);
extern "C" long _InterlockedCompareExchange(volatile long* destination, long exchange, long comparand);

enum TargetPersistency {
    TARGET_PERSISTENCY_FRAME = 0,
    TARGET_PERSISTENCY_ALWAYS = 1,
    TARGET_PERSISTENCY_NEVER = 2,
};

struct Persistency {
    unsigned char m_Persistency;  // src: PDB 1.10.155
    unsigned char m_KeepTarget;   // src: PDB 1.10.155
};

struct TargetHandle {
    unsigned int reserved0;
    unsigned int AcquireCount;   // src: PDB 1.10.155
    unsigned int ReservedValue;  // src: PDB 1.10.155
};

#define reservationArray ((TargetHandle**)((char*)&__ImageBase + 0x6542660))
#define persistencyArray ((Persistency*)((char*)&__ImageBase + 0x65429e0))

// BSGraphics::RenderTargetManager::ReleaseCubemap  // src: PDB 1.10.155
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void* manager, int aRenderTarget)
{
    TargetHandle* handle = reservationArray[aRenderTarget];
    unsigned int* targetSlots = (unsigned int*)manager + aRenderTarget;
    Persistency persistency = persistencyArray[aRenderTarget];
    int acquireCount = 0;

    if (handle != (TargetHandle*)-1)
    {
        if (persistency.m_Persistency != TARGET_PERSISTENCY_NEVER)
            acquireCount = _InterlockedDecrement((long*)&handle->AcquireCount);

        if (persistency.m_Persistency != TARGET_PERSISTENCY_ALWAYS && !persistency.m_KeepTarget && acquireCount == 0)
        {
            if (persistency.m_Persistency == TARGET_PERSISTENCY_NEVER)
                BSGraphics_Renderer_DestroyRenderTarget(BSGraphics_gRenderer, targetSlots[881]);
            else
                _InterlockedCompareExchange((long*)&handle->ReservedValue, -1, aRenderTarget);

            targetSlots[881] = 0xffffffff;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseRenderTarget
#pragma pop_macro("persistencyArray")
#pragma pop_macro("reservationArray")

// @f4 0x141d32ae0  bsgraphics/BSGraphicsRenderTargetManager.cpp:803
namespace ns_BSGraphics_RenderTargetManager_AcquireDepthStencil {
struct RenderTargetManager
{
    uint8_t unknown000[0xc80];
    uint8_t unknownc80[1][0x18];
    uint8_t unknownc98[0x2bc];
    uint32_t unknownf54[1];
    void AcquireDepthStencil(int index);
};

struct Table
{
    uint8_t unknown000[0x65425f0];
    uint64_t unknown65425f0[1];
    uint8_t unknown65425ff8[0x388];
    uint64_t unknown6542980[1];
    uint8_t unknown6542988[0x120];
    uint16_t unknown6542aa8[1];
};

extern Table lambda_1472f570_operator_call_helper;

void BSGraphics_RenderTargetManager_AcquireTarget_DepthStencilTargetProperties(RenderTargetManager* object, int index, uint16_t value, void* elements, void* entries, void* tablePointer, uint64_t tableValue);

void RenderTargetManager::AcquireDepthStencil(int aDepthTarget)
{
    BSGraphics_RenderTargetManager_AcquireTarget_DepthStencilTargetProperties(this, aDepthTarget, lambda_1472f570_operator_call_helper.unknown6542aa8[aDepthTarget],
                  &unknownc80[aDepthTarget], &unknownf54[aDepthTarget],
                  &lambda_1472f570_operator_call_helper.unknown6542980[aDepthTarget],
                  lambda_1472f570_operator_call_helper.unknown65425f0[aDepthTarget]);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireDepthStencil

// @f4 0x141d32b50  bsgraphics/BSGraphicsRenderTargetManager.cpp:813
namespace ns_BSGraphics_RenderTargetManager_ReleaseDepthStencil {
struct SharedResource
{
	uint32_t unk00;     // 00
	long     refCount;  // 04
	long     owner;     // 08
};

struct ResourceInfo
{
	uint8_t type;    // 00 (1 = static, 2 = pooled)
	uint8_t locked;  // 01
};

struct ResourcePool
{
	void BSGraphics_Renderer_DestroyDepthStencilTarget(uint32_t a_slot);  // free a pooled slot
};

extern SharedResource* DepthStencilTargetReservationA[37];  // per index: shared resource, -1 = none
extern ResourceInfo DepthStencilTargetPersistencyA[37];     // per index: kind and lock
extern ResourcePool BSGraphics_gRenderer;

// src: reasoned - drops this owner's use of resource a_index and frees its slot when it was the last one.
struct RenderTargetManager
{
	void BSGraphics_RenderTargetManager_ReleaseDepthStencil(int32_t a_index);

	uint8_t  unk000[0xF54];
	uint32_t slots[1];  // F54
};

void RenderTargetManager::BSGraphics_RenderTargetManager_ReleaseDepthStencil(int32_t aDepthTarget)
{
	SharedResource* resource = DepthStencilTargetReservationA[aDepthTarget];
	uint32_t* slot = &slots[aDepthTarget];
	ResourceInfo info = DepthStencilTargetPersistencyA[aDepthTarget];
	int32_t remaining = 0;
	if (resource == reinterpret_cast<SharedResource*>(-1))
		return;
	if (info.type != 2)
		remaining = _InterlockedDecrement(&resource->refCount);
	if (info.type == 1 || info.locked || remaining)
		return;
	if (info.type == 2) {
		BSGraphics_gRenderer.BSGraphics_Renderer_DestroyDepthStencilTarget(*slot);
		*slot = 0xFFFFFFFF;
	} else {
		_InterlockedCompareExchange(&resource->owner, -1, aDepthTarget);
		*slot = 0xFFFFFFFF;
	}
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseDepthStencil

// @f4 0x141d32bf0  bsgraphics/BSGraphicsRenderTargetManager.cpp:823
namespace ns_BSGraphics_RenderTargetManager_AcquireCubemap {
struct RenderTargetManager
{
    uint32_t unknown000[1];
    uint8_t unknown004[0xf80];
    uint32_t unknownF84[1];
    void AcquireCubemap(int32_t index);
};

struct DataTable
{
    uint8_t unknown000[0x6542650];
    uint64_t unknown6542650[1];
    void* unknown6542658[1];
    uint8_t unknown6542660[0x460];
    uint16_t unknown6542ac0[1];
};

extern DataTable lambda_1472f570_operator_call_helper;

extern "C" void BSGraphics_RenderTargetManager_AcquireTarget_CubeMapRenderTargetProperties(void* object, int32_t count, uint16_t value, void* third, void* first, void* second, uint64_t stored);

void RenderTargetManager::AcquireCubemap(int32_t aCubemapTarget)
{
    uint64_t i = (uint64_t)aCubemapTarget;
    DataTable* table = &lambda_1472f570_operator_call_helper;
    void* first = &unknownF84[i];
    uint64_t offset = i + (i + 0x6d) * 8;
    void* second = &table->unknown6542658[i];
    void* third = &unknown000[offset];
    uint64_t stored = table->unknown6542650[i];
    uint16_t value = table->unknown6542ac0[i];
    BSGraphics_RenderTargetManager_AcquireTarget_CubeMapRenderTargetProperties(this, aCubemapTarget, value, third, first, second, stored);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireCubemap

// @f4 0x141d32c60  bsgraphics/BSGraphicsRenderTargetManager.cpp:833
#pragma push_macro("persistencyArray")
#pragma push_macro("reservationArray")
namespace ns_BSGraphics_RenderTargetManager_ReleaseCubemap {
extern "C" char __ImageBase;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyCubeMapRenderTarget(unsigned char* renderer, int targetIndex);
extern "C" long _InterlockedDecrement(volatile long* addend);
extern "C" long _InterlockedCompareExchange(volatile long* destination, long exchange, long comparand);

enum TargetPersistency {
    TARGET_PERSISTENCY_FRAME = 0,
    TARGET_PERSISTENCY_ALWAYS = 1,
    TARGET_PERSISTENCY_NEVER = 2,
};

struct Persistency {
    unsigned char m_Persistency;  // src: PDB 1.10.155
    unsigned char m_KeepTarget;   // src: PDB 1.10.155
};

struct TargetHandle {
    unsigned int reserved0;
    unsigned int AcquireCount;   // src: PDB 1.10.155
    unsigned int ReservedValue;  // src: PDB 1.10.155
};

#define reservationArray ((TargetHandle**)((char*)&__ImageBase + 0x6542658))
#define persistencyArray ((Persistency*)((char*)&__ImageBase + 0x6542ac0))

// BSGraphics::RenderTargetManager::ReleaseCubemap  // src: PDB 1.10.155
void BSGraphics_RenderTargetManager_ReleaseCubemap(void* manager, int aCubemapTarget)
{
    TargetHandle* handle = reservationArray[aCubemapTarget];
    unsigned int* targetSlots = (unsigned int*)manager + aCubemapTarget;
    Persistency persistency = persistencyArray[aCubemapTarget];
    int acquireCount = 0;

    if (handle != (TargetHandle*)-1)
    {
        if (persistency.m_Persistency != TARGET_PERSISTENCY_NEVER)
            acquireCount = _InterlockedDecrement((long*)&handle->AcquireCount);

        if (persistency.m_Persistency != TARGET_PERSISTENCY_ALWAYS && !persistency.m_KeepTarget && acquireCount == 0)
        {
            if (persistency.m_Persistency == TARGET_PERSISTENCY_NEVER)
                BSGraphics_Renderer_DestroyCubeMapRenderTarget(BSGraphics_gRenderer, targetSlots[993]);
            else
                _InterlockedCompareExchange((long*)&handle->ReservedValue, -1, aCubemapTarget);

            targetSlots[993] = 0xffffffff;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseCubemap
#pragma pop_macro("persistencyArray")
#pragma pop_macro("reservationArray")

// @f4 0x141d32d00  bsgraphics/BSGraphicsRenderTargetManager.cpp:844
namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget {
struct RenderTargetManager {
    char unk000[0xdc4];
    int ids[1];  // dc4
    bool QIsAcquiredRenderTarget(int i) const;
};

// src: reasoned; true when id i is set (not -1). Name unknown.
bool RenderTargetManager::QIsAcquiredRenderTarget(int aRenderTarget) const
{
    return ids[aRenderTarget] != -1;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredRenderTarget

// @f4 0x141d32d20  bsgraphics/BSGraphicsRenderTargetManager.cpp:853
namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil {
struct RenderTargetManager {
    char unk000[0xf54];
    int ids[1];  // f54
    bool QIsAcquiredDepthStencil(int i) const;
};

// src: reasoned; true when id i of the second table is set (not -1). Name unknown.
bool RenderTargetManager::QIsAcquiredDepthStencil(int aDepthStencilTarget) const
{
    return ids[aDepthStencilTarget] != -1;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredDepthStencil

// @f4 0x141d32d40  bsgraphics/BSGraphicsRenderTargetManager.cpp:862
namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredCubemap {
struct RenderTargetManager {
    char unk000[0xf84];
    int ids[1];  // f84
    bool QIsAcquiredCubemap(int i) const;
};

// src: reasoned; true when id i of the third table is set (not -1). Name unknown.
bool RenderTargetManager::QIsAcquiredCubemap(int aCubemapTarget) const
{
    return ids[aCubemapTarget] != -1;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QIsAcquiredCubemap

// @f4 0x141d32d60  bsgraphics/BSGraphicsRenderTargetManager.cpp:1110
// Does nothing (an empty override or callback).
void BSGraphics_RenderTargetManager_SyncRenderTarget()
{
}

// @f4 0x141d32d70  bsgraphics/BSGraphicsRenderTargetManager.cpp:1118
namespace ns_BSGraphics_RenderTargetManager_SyncDepthTarget {
// Does nothing (an empty override or callback).
void BSGraphics_RenderTargetManager_SyncDepthTarget()
{
}
}   // namespace ns_BSGraphics_RenderTargetManager_SyncDepthTarget

// @f4 0x141d32d80  bsgraphics/BSGraphicsRenderTargetManager.cpp:1308
namespace ns_BSGraphics_RenderTargetManager_DestroyRenderTargets {
// src: Reasoned name for the list links and stored value.
template <class T>
struct BSTListNode
{
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};

// src: PC_PDB_2019 0x141d35630
template <class T>
class BSTListConstIterator
{
public:
    BSTListNode<T>* GetNode() const { return node; }
    void SetNode(BSTListNode<T>* newNode) { node = newNode; }

private:
    BSTListNode<T>* node;
};

class BSTListHeapAllocator;

// src: PC_PDB_2019 0x141d35630
template <class T, class Allocator>
class BSTList
{
public:
    BSTListConstIterator<T> begin() const;
    BSTListConstIterator<T> end() const;

    void Clear()
    {
        if (sentinel)
        {
            for (BSTListNode<T>* node = sentinel->next; node != sentinel;)
            {
                BSTListNode<T>* next = node->next;
                MemoryManager::Instance().Deallocate(node, false);
                node = next;
            }
            sentinel->previous = sentinel;
            sentinel->next = sentinel;
        }
    }

private:
    BSTListNode<T>* sentinel;
};

namespace BSGraphics
{
// src: Reasoned names for the target creation parameters.
struct RenderTargetProperties
{
    unsigned width, height, format, samples;
    bool copyable, unorderedAccess, mipGeneration, linear;
    int mipLevel;
    unsigned textureTarget;
    bool fastClear;
};

struct DepthStencilTargetProperties
{
    unsigned width, height, arraySize, samples;
    int alias;
    bool sampleable, htile, stencil, depth16;
};

struct CubeMapRenderTargetProperties
{
    unsigned width, height, format, samples;
    bool sampleable;
    int alias, alias360, group360, tileHeight360;
};

// src: PC_PDB_2019 0x141d32d80
class RenderTargetManager
{
public:
    void DestroyRenderTargets();

    struct TargetHandle
    {
        unsigned id;
    };

    // src: PC_PDB_2019 0x141d338f0, with reasoned field and mode names.
    struct Persistency
    {
        enum Mode : unsigned char
        {
            Pooled,
            Persistent,
            PersistentOnDemand
        };

        Mode mode;
        bool requested;
    };

    template <class Properties>
    struct TTargetHandles
    {
        Properties properties;
        BSTList<TargetHandle*, BSTListHeapAllocator> targets;
    };

private:
    void InitializeTargets();

    RenderTargetProperties pRenderTargetDataA[100];
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];
    CubeMapRenderTargetProperties pCubeMapRenderTargetDataA[1];
    unsigned RenderTargetIdA[100];
    unsigned DepthStencilTargetIdA[12];
    unsigned CubeMapRenderTargetIdA[1];
};

// src: PC_PDB_2019 0x141d15680
class Renderer
{
    friend class RenderTargetManager;

protected:
    void DestroyRenderTarget(unsigned id);
    void DestroyDepthStencilTarget(unsigned id);
    void DestroyCubeMapRenderTarget(unsigned id);
};

// src: Reasoned name for the storage of each target handle array.
struct TargetHandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern Renderer BSGraphics_gRenderer;
extern RenderTargetManager::TTargetHandles<RenderTargetProperties>* RenderTargetA[100];
extern RenderTargetManager::TTargetHandles<DepthStencilTargetProperties>* DepthStencilTargetA[12];
extern RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties>* CubeMapRenderTargetA[1];
extern RenderTargetManager::Persistency RenderTargetPersistencyA[100];
extern RenderTargetManager::Persistency DepthStencilTargetPersistencyA[12];
extern RenderTargetManager::Persistency CubeMapRenderTargetPersistencyA[1];
extern TargetHandleArray RenderTargetHandleA, DepthStencilTargetHandleA, CubeMapRenderTargetHandleA;

// src: PC_PDB_2019 0x141d32d80
void RenderTargetManager::DestroyRenderTargets()
{
    const unsigned invalidTargetId = ~0u;

    for (unsigned index = 1; index < 100; ++index)
    {
        switch (RenderTargetPersistencyA[index].mode)
        {
        case Persistency::Pooled:
        {
            TTargetHandles<RenderTargetProperties>* handles = RenderTargetA[index];
            auto target = handles->targets.begin();
            const auto end = handles->targets.end();
            auto* node = target.GetNode();
            auto* last = end.GetNode();
            // Q14: Advance a local cursor and update the iterator after a nonempty traversal.
            if (node != last)
            {
                do
                {
                    BSGraphics_gRenderer.DestroyRenderTarget(node->value->id);
                    node = node->next;
                } while (node != last);
                target.SetNode(node);
            }
            handles->targets.Clear();
            break;
        }
        case Persistency::Persistent:
        case Persistency::PersistentOnDemand:
        {
            unsigned id = RenderTargetIdA[index];
            if (id != invalidTargetId)
                BSGraphics_gRenderer.DestroyRenderTarget(id);
            break;
        }
        }
    }
    RenderTargetHandleA.Clear();

    for (unsigned index = 1; index < 12; ++index)
    {
        switch (DepthStencilTargetPersistencyA[index].mode)
        {
        case Persistency::Pooled:
        {
            TTargetHandles<DepthStencilTargetProperties>* handles = DepthStencilTargetA[index];
            auto target = handles->targets.begin();
            const auto end = handles->targets.end();
            auto* node = target.GetNode();
            auto* last = end.GetNode();
            // Q14: Advance a local cursor and update the iterator after a nonempty traversal.
            if (node != last)
            {
                do
                {
                    BSGraphics_gRenderer.DestroyDepthStencilTarget(node->value->id);
                    node = node->next;
                } while (node != last);
                target.SetNode(node);
            }
            handles->targets.Clear();
            break;
        }
        case Persistency::Persistent:
        case Persistency::PersistentOnDemand:
        {
            unsigned id = DepthStencilTargetIdA[index];
            if (id != invalidTargetId)
                BSGraphics_gRenderer.DestroyDepthStencilTarget(id);
            break;
        }
        }
    }
    DepthStencilTargetHandleA.Clear();

    for (unsigned index = 0; index < 1; ++index)
    {
        switch (CubeMapRenderTargetPersistencyA[index].mode)
        {
        case Persistency::Pooled:
        {
            TTargetHandles<CubeMapRenderTargetProperties>* handles = CubeMapRenderTargetA[index];
            auto target = handles->targets.begin();
            const auto end = handles->targets.end();
            auto* node = target.GetNode();
            auto* last = end.GetNode();
            for (; node != last; node = node->next)
                BSGraphics_gRenderer.DestroyCubeMapRenderTarget(node->value->id);
            handles->targets.Clear();
            break;
        }
        case Persistency::Persistent:
        case Persistency::PersistentOnDemand:
        {
            unsigned id = CubeMapRenderTargetIdA[index];
            if (id != invalidTargetId)
                BSGraphics_gRenderer.DestroyCubeMapRenderTarget(id);
            break;
        }
        }
    }
    CubeMapRenderTargetHandleA.Clear();

    InitializeTargets();
}
}
}   // namespace ns_BSGraphics_RenderTargetManager_DestroyRenderTargets

// @f4 0x141d33110  bsgraphics/BSGraphicsRenderTargetManager.cpp:1130
namespace ns_BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget {
struct RenderTargetManager
{
    uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(int32_t index) const;

    uint8_t unk00[0xDC4];
    uint32_t values[1]; // 0xDC4
};

// Returns the value at the index.
uint32_t RenderTargetManager::BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(int32_t aTarget) const
{
    return values[aTarget];
}
}   // namespace ns_BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget

// @f4 0x141d33130  bsgraphics/BSGraphicsRenderTargetManager.cpp:1142
namespace ns_BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget {
struct RenderTargetManager
{
    uint32_t BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(int32_t index) const;

    uint8_t unk00[0xF54];
    uint32_t values[1]; // 0xF54
};

// Returns the value at the index.
uint32_t RenderTargetManager::BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(int32_t aTarget) const
{
    return values[aTarget];
}
}   // namespace ns_BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget

// @f4 0x141d33150  bsgraphics/BSGraphicsRenderTargetManager.cpp:1302
// Two flag bytes passed by value.
struct BSGraphics_RenderTargetManager_MustBeKept_Flags
{
    uint8_t mode;
    uint8_t forced;
};

// Reasoned: whether the mode is 1 or the forced flag is set.
bool BSGraphics_RenderTargetManager_MustBeKept(void* unused, BSGraphics_RenderTargetManager_MustBeKept_Flags flags)
{
    if (flags.mode == 1 || flags.forced)
        return true;
    return false;
}

// @f4 0x141d33170  bsgraphics/BSGraphicsRenderTargetManager.cpp:1401
namespace ns_BSGraphics_RenderTargetManager_InitializeTargets {
namespace BSGraphics {

struct TargetPersistency {
    uint8_t mode;
    uint8_t flags;
};

extern void* RenderTargetA[];
extern void* CubeMapRenderTargetA;
extern void* CubeMapRenderTargetReservationA;
extern int64_t RenderTargetReservationA[];
extern int64_t DepthStencilTargetReservationA[];
extern void* DepthStencilTargetA[];
extern TargetPersistency RenderTargetPersistencyA[];
extern TargetPersistency DepthStencilTargetPersistencyA[];
extern TargetPersistency CubeMapRenderTargetPersistencyA;

class RenderTargetManager {
public:
    void InitializeTargets();
private:
    uint8_t pRenderTargetDataA[3200];
    uint8_t pDepthStencilTargetDataA[288];
    uint8_t pCubeMapRenderTargetDataA[36];
    uint32_t RenderTargetIdA[100];
    uint32_t DepthStencilTargetIdA[12];
    uint32_t CubeMapRenderTargetIdA[1];
};

// src: PC_PDB_2019 0x141d33170
void RenderTargetManager::InitializeTargets()
{
    for (unsigned int i = 0; i < 99; i++) {
        RenderTargetIdA[i + 1] = 0xffffffff;
        RenderTargetReservationA[i + 1] = 0;
        RenderTargetA[i + 1] = 0;
        RenderTargetPersistencyA[i + 1].mode = 2;
        RenderTargetPersistencyA[i + 1].flags = 0;
    }
    for (unsigned int i = 0; i < 11; i++) {
        DepthStencilTargetIdA[i + 1] = 0xffffffff;
        DepthStencilTargetReservationA[i + 1] = 0;
        DepthStencilTargetA[i + 1] = 0;
        DepthStencilTargetPersistencyA[i + 1].mode = 2;
        DepthStencilTargetPersistencyA[i + 1].flags = 0;
    }
    CubeMapRenderTargetIdA[0] = 0xffffffff;
    CubeMapRenderTargetReservationA = 0;
    CubeMapRenderTargetA = 0;
    CubeMapRenderTargetPersistencyA.mode = 2;
    CubeMapRenderTargetPersistencyA.flags = 0;
    RenderTargetIdA[0] = 0;
    RenderTargetReservationA[0] = -1;
    RenderTargetPersistencyA[0].mode = 1;
    DepthStencilTargetIdA[0] = 0;
    DepthStencilTargetReservationA[0] = -1;
    DepthStencilTargetPersistencyA[0].mode = 1;
}

}
}   // namespace ns_BSGraphics_RenderTargetManager_InitializeTargets

// @f4 0x141d33280  bsgraphics/BSGraphicsRenderTargetManager.cpp:1251
namespace ns_BSGraphics_RenderTargetManager_CreateTarget_RenderTargetProperties {
extern char BSGraphics_gRenderer;
extern char str_Shared_target;

void BSGraphics_Renderer_CreateRenderTarget(void* table, int index, void* key, void* arg);

void BSGraphics_RenderTargetManager_CreateTarget_RenderTargetProperties(void* unused, void* arProps)
{
    BSGraphics_Renderer_CreateRenderTarget(&BSGraphics_gRenderer, -1, &str_Shared_target, arProps);
}
}   // namespace ns_BSGraphics_RenderTargetManager_CreateTarget_RenderTargetProperties

// @f4 0x141d332a0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1259
namespace ns_BSGraphics_RenderTargetManager_CreateTarget_DepthStencilTargetProperties {
extern char BSGraphics_gRenderer[];
extern char str_Shared_target[];
void BSGraphics_Renderer_CreateDepthStencilTarget(void*, unsigned int, void*, unsigned __int64);

void BSGraphics_RenderTargetManager_CreateTarget_DepthStencilTargetProperties(void*, unsigned __int64 arProps)
{
	BSGraphics_Renderer_CreateDepthStencilTarget(BSGraphics_gRenderer, (unsigned int)arProps | 0xffffffff, str_Shared_target, arProps);
}
}   // namespace ns_BSGraphics_RenderTargetManager_CreateTarget_DepthStencilTargetProperties

// @f4 0x141d332c0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1267
namespace ns_BSGraphics_RenderTargetManager_CreateTarget_CubeMapRenderTargetProperties {
extern char BSGraphics_gRenderer[];
extern char str_Shared_target[];
void BSGraphics_Renderer_CreateCubeMapRenderTarget(void*, unsigned int, void*, unsigned __int64);

void BSGraphics_RenderTargetManager_CreateTarget_CubeMapRenderTargetProperties(void*, unsigned __int64 arProps)
{
	BSGraphics_Renderer_CreateCubeMapRenderTarget(BSGraphics_gRenderer, (unsigned int)arProps | 0xffffffff, str_Shared_target, arProps);
}
}   // namespace ns_BSGraphics_RenderTargetManager_CreateTarget_CubeMapRenderTargetProperties

// @f4 0x141d332e0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1275
namespace ns_BSGraphics_RenderTargetManager_DestroyTarget_RenderTargetProperties {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DestroyRenderTarget(void*);

void* BSGraphics_RenderTargetManager_DestroyTarget_RenderTargetProperties(void) {
    return BSGraphics_Renderer_DestroyRenderTarget(&BSGraphics_gRenderer);
}
}   // namespace ns_BSGraphics_RenderTargetManager_DestroyTarget_RenderTargetProperties

// @f4 0x141d33300  bsgraphics/BSGraphicsRenderTargetManager.cpp:1284
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DestroyDepthStencilTarget(void*);

void* BSGraphics_RenderTargetManager_DestroyTarget_DepthStencilTargetProperties(void) {
    return BSGraphics_Renderer_DestroyDepthStencilTarget(&BSGraphics_gRenderer);
}

// @f4 0x141d33320  bsgraphics/BSGraphicsRenderTargetManager.cpp:1293
namespace ns_BSGraphics_RenderTargetManager_DestroyTarget_CubeMapRenderTargetProperties {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DestroyCubeMapRenderTarget(void*);

void* BSGraphics_RenderTargetManager_DestroyTarget_CubeMapRenderTargetProperties(void) {
    return BSGraphics_Renderer_DestroyCubeMapRenderTarget(&BSGraphics_gRenderer);
}
}   // namespace ns_BSGraphics_RenderTargetManager_DestroyTarget_CubeMapRenderTargetProperties

// @f4 0x141d33340  bsgraphics/BSGraphicsRenderTargetManager.cpp:107
namespace ns_AcquireTarget {
// name: CAS on -1

// src: reasoned name (lock-free compare-and-swap on a reference count: claims the count if it is

bool TryAcquireOwner(void* arHandle, uint32_t aTarget, uint32_t* arId, void** apReservation)
{
    uint32_t* count = reinterpret_cast<uint32_t*>(static_cast<char*>(arHandle) + 8);
    uint32_t observed = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(count), static_cast<long>(aTarget), -1));
    if (observed != aTarget && observed != 0xffffffff)
        return false;
    *arId = *reinterpret_cast<uint32_t*>(arHandle);
    *apReservation = arHandle;
    return true;
}
}   // namespace ns_AcquireTarget

// @f4 0x141d33370  bsgraphics/BSGraphicsRenderTargetManager.cpp:123
// Reasoned: marks the slot (0x08) as -1 if it still holds the expected value; reports -1.
struct ReleaseTarget_Slot
{
    long ReleaseTarget(long expected, uint32_t* result);

    uint64_t      unk00;
    volatile long value; // 0x08
};

long ReleaseTarget_Slot::ReleaseTarget(long expected, uint32_t* result)
{
    long previous = _InterlockedCompareExchange(&value, -1, expected);
    *result = 0xFFFFFFFF;
    return previous;
}

// @f4 0x141d33390  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_c100f464_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSGraphicsRenderTargetManager_lambda_c100f464_ctor(PairB220* self, void* _ArProps, void* _AprHandles)
{
    self->first = _ArProps;
    self->second = _AprHandles;
    return self;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_c100f464_ctor

// @f4 0x141d333b0  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_c100f464_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned char u12;
	unsigned char u13;
	unsigned int u14;
	unsigned int u18;
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned char u12;
	unsigned char u13;
	unsigned int u14;
	unsigned int u18;
	unsigned char u1c;
};

struct Type3_8
{
	Arg1* p0;
};

unsigned int BSGraphicsRenderTargetManager_lambda_c100f464_operator_call(Object* apThis, Arg1* apHandles)
{
	Type1_0* v0 = apThis->p0;
	if (apHandles->u0 == v0->u0)
	{
	if (apHandles->u4 == v0->u4)
	{
	if (apHandles->u8 == v0->u8)
	{
	if (apHandles->uc == v0->uc)
	{
	if (apHandles->u10 == (unsigned char)v0->u10)
	{
	if (apHandles->u11 == (unsigned char)v0->u11)
	{
	if (apHandles->u12 == (unsigned char)v0->u12)
	{
	if (apHandles->u13 == (unsigned char)v0->u13)
	{
	if (apHandles->u14 == v0->u14)
	{
	if (apHandles->u18 == v0->u18)
	{
	if (apHandles->u1c == (unsigned char)v0->u1c)
	{
	Type3_8* v1 = apThis->p8;
	apThis->p8->p0 = apHandles;
	return BSContainer::Stop;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_c100f464_operator_call

// @f4 0x141d33430  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_ee2d7e17_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSGraphicsRenderTargetManager_lambda_ee2d7e17_ctor(PairB220* self, void* _ArProps, void* _AprHandles)
{
    self->first = _ArProps;
    self->second = _AprHandles;
    return self;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_ee2d7e17_ctor

// @f4 0x141d33450  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_ee2d7e17_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Type3_8
{
	Arg1* p0;
};

unsigned int BSGraphicsRenderTargetManager_lambda_ee2d7e17_operator_call(Object* apThis, Arg1* apHandles)
{
	Type1_0* v0 = apThis->p0;
	if (apHandles->u0 == v0->u0)
	{
	if (apHandles->u4 == v0->u4)
	{
	if (apHandles->u8 == v0->u8)
	{
	if (apHandles->uc == v0->uc)
	{
	if (apHandles->u10 == v0->u10)
	{
	if (apHandles->u14 == (unsigned char)v0->u14)
	{
	if (apHandles->u15 == (unsigned char)v0->u15)
	{
	if (apHandles->u16 == (unsigned char)v0->u16)
	{
	if (apHandles->u17 == (unsigned char)v0->u17)
	{
	Type3_8* v1 = apThis->p8;
	apThis->p8->p0 = apHandles;
	return BSContainer::Stop;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_ee2d7e17_operator_call

// @f4 0x141d334c0  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_3f450685_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSGraphicsRenderTargetManager_lambda_3f450685_ctor(PairB220* self, void* _ArProps, void* _AprHandles)
{
    self->first = _ArProps;
    self->second = _AprHandles;
    return self;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_3f450685_ctor

// @f4 0x141d334e0  bsgraphics/BSGraphicsRenderTargetManager.cpp:89
namespace ns_BSGraphicsRenderTargetManager_lambda_3f450685_operator_call {
struct KeyData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10;
    uint8_t pad11[3];
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct KeyHolder {
    KeyData* data;
    KeyData** out;
};

int BSGraphicsRenderTargetManager_lambda_3f450685_operator_call(KeyHolder* holder, KeyData* apHandles)
{
    KeyData* data = holder->data;

    if (apHandles->unk00 == data->unk00
        && apHandles->unk04 == data->unk04
        && apHandles->unk08 == data->unk08
        && apHandles->unk0c == data->unk0c
        && apHandles->unk10 == data->unk10
        && apHandles->unk14 == data->unk14
        && apHandles->unk18 == data->unk18
        && apHandles->unk1c == data->unk1c
        && apHandles->unk20 == data->unk20)
    {
        *holder->out = apHandles;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsRenderTargetManager_lambda_3f450685_operator_call

// @f4 0x141d33550  bsgraphics/BSGraphicsRenderTargetManager.cpp:1158
namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_CubeMapRenderTargetProperties {
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    friend MemoryManager& GetMemoryManager() throw();
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

template <class T>
class BSTListConstIterator
{
public:
    struct Node { Node* pNext; Node* pPrev; T kItem; };
    Node* pNode;
    BSTListConstIterator(const BSTListConstIterator& arOther) throw() : pNode(arOther.pNode) {}
    const T& operator*() const throw() { return pNode->kItem; }
    BSTListConstIterator& operator++() throw() { pNode = pNode->pNext; return *this; }
    bool operator!=(const BSTListConstIterator& arOther) const throw() { return pNode != arOther.pNode; }
};

template <class T, class A>
class BSTList
{
public:
    BSTListConstIterator<T> begin() const throw();
    BSTListConstIterator<T> end() const throw();
    bool AddBack(const T& aValue) throw();
};

namespace BSGraphics
{
    struct CubeMapRenderTargetProperties;
    class RenderTargetManager;

    class Renderer
    {
        friend class RenderTargetManager;
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties) throw();
    };

    class RenderTargetManager
    {
    public:
        struct Persistency
        {
            unsigned char eType;
            unsigned char ePad;
        };

        struct TargetHandle
        {
            unsigned int uiID;
            long lRefCount;
            long lOwner;

            TargetHandle() throw() : uiID(0xffffffff), lRefCount(0), lOwner(-1) {}
            static void* operator new(unsigned __int64 aSize) throw() { return GetMemoryManager().Allocate(aSize, 0, false); }

            bool TryReserve(int aTarget, unsigned int& arId, TargetHandle*& apReservation) throw()
            {
                long lPrev = _InterlockedCompareExchange(&lOwner, aTarget, -1);
                if (lPrev == aTarget || lPrev == -1)
                {
                    arId = uiID;
                    apReservation = this;
                    return true;
                }
                return false;
            }
        };

        template <class T>
        struct TTargetHandles
        {
            char pad00[0x28];
            BSTList<TargetHandle*, BSTListHeapAllocator> HandleList;
        };

    private:
        template <class T>
        void AcquireTarget(int aTarget, Persistency aPersistency, const T& arProperties, unsigned int& arId, TargetHandle*& apReservationA, TTargetHandles<T>* apTargetHandle);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const wchar_t str_Shared_target[];

// src: PC_PDB_2019 0x141d33550
template <class T>
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency, const T& arProperties, unsigned int& arId, TargetHandle*& apReservationA, TTargetHandles<T>* apTargetHandle)
{
    if (apReservationA == (TargetHandle*)-1)
        return;
    if (arId == 0xffffffff)
    {
        if (aPersistency.eType == 2)
        {
            arId = BSGraphics_gRenderer.CreateCubeMapRenderTarget(-1, str_Shared_target, arProperties);
        }
        else if (!apReservationA || !apReservationA->TryReserve(aTarget, arId, apReservationA))
        {
            bool bFound = false;
            for (TargetHandle* pHandle : apTargetHandle->HandleList)
            {
                if (pHandle->lOwner == -1 && pHandle->TryReserve(aTarget, arId, apReservationA))
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                TargetHandle* pNew = new TargetHandle;
                TargetHandle* handle = pNew;
                pNew->uiID = BSGraphics_gRenderer.CreateCubeMapRenderTarget(-1, str_Shared_target, arProperties);
                pNew->TryReserve(aTarget, arId, apReservationA);
                apTargetHandle->HandleList.AddBack(handle);
            }
        }
    }
    TargetHandle* pReservation = apReservationA;
    if (pReservation != (TargetHandle*)-1 && aPersistency.eType != 2)
        _InterlockedIncrement(&pReservation->lRefCount);
}

template void BSGraphics::RenderTargetManager::AcquireTarget<BSGraphics::CubeMapRenderTargetProperties>(int, Persistency, const BSGraphics::CubeMapRenderTargetProperties&, unsigned int&, TargetHandle*&, TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>*);
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_CubeMapRenderTargetProperties

// @f4 0x141d33720  bsgraphics/BSGraphicsRenderTargetManager.cpp:1158
namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_DepthStencilTargetProperties {
namespace BSGraphics
{
struct RenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    int eFormat;
    unsigned int uiMultiSample;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    bool bEnableFastClear;
};

// src: PC_PDB_2019 for the name; only its size (0x18) matters here, as the stride to the handle list.
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiArraySize;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bStencil;
    unsigned int uiMultiSample;
    unsigned int uiTextureTarget;
};

struct Renderer
{
    uint8_t pad0[0x1000];
};

struct RenderTargetManager
{
    struct Persistency
    {
        unsigned char m_Persistency;
        bool m_KeepTarget;
    };

    struct TargetHandle
    {
        unsigned int TargetId;
        long AcquireCount;
        long Reserved;
    };

    struct TTargetHandles
    {
        DepthStencilTargetProperties Properties;
        uint8_t pad18[8];
    };

    void AcquireTarget(int aTarget, Persistency aPersistency,
                       const DepthStencilTargetProperties& arProperties, unsigned int& arId,
                       TargetHandle*& apReservationA, TTargetHandles* apTargetHandle);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const char str_Shared_target[];
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// BSGraphics::Renderer::CreateDepthStencilTarget
extern int BSGraphics_Renderer_CreateDepthStencilTarget(BSGraphics::Renderer* renderer, int id, const char* name,
                         const BSGraphics::DepthStencilTargetProperties& properties);

struct Node
{
    Node* pNext;
    unsigned char pad8[8];
    BSGraphics::RenderTargetManager::TargetHandle* pHandle;
};

struct Iter
{
    Node* pNode;
    void next() { pNode = pNode->pNext; }
};

extern void BSTList_begin(void* list, Iter* iter);
extern void BSTList_end(void* list, Iter* iter);
extern void BSTList_AddBack_BSGraphics(void* list, BSGraphics::RenderTargetManager::TargetHandle* const& handle);
extern void MemoryManager_UpdateInitState(char* allocator, unsigned int* state);
extern void* MemoryManager_Allocate(char* allocator, unsigned long long size, unsigned int align, bool threadScrap);

// src: PC_PDB_2019 0x141d33720 (the depth-stencil instance; sibling 0x141d338f0 is the render-target one)
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency,
                                                    const DepthStencilTargetProperties& arProperties,
                                                    unsigned int& arId, TargetHandle*& apReservationA,
                                                    TTargetHandles* apTargetHandle)
{
    TargetHandle* handle = apReservationA;
    if (handle == (TargetHandle*)-1)
        return;

    if (arId == 0xffffffff)
    {
        if (aPersistency.m_Persistency == 2)
        {
            arId = BSGraphics_Renderer_CreateDepthStencilTarget(&BSGraphics_gRenderer, -1, str_Shared_target, arProperties);
        }
        else
        {
            if (handle)
            {
                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&handle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = handle->TargetId;
                    apReservationA = handle;
                    goto acquired;
                }
            }

            {
                uint8_t* list = (uint8_t*)apTargetHandle + sizeof(DepthStencilTargetProperties);
                Iter beginIter;
                Iter endIter;
                BSTList_begin(list, &beginIter);
                BSTList_end(list, &endIter);

                while (beginIter.pNode != endIter.pNode)
                {
                    TargetHandle* candidate = beginIter.pNode->pHandle;
                    if (candidate->Reserved == -1)
                    {
                        long oldReserved = -1;
                        oldReserved = _InterlockedCompareExchange(&candidate->Reserved, aTarget, oldReserved);
                        if (oldReserved == aTarget || oldReserved == -1)
                        {
                            arId = candidate->TargetId;
                            apReservationA = candidate;
                            goto acquired;
                        }
                    }
                    beginIter.next();
                }

                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

                TargetHandle* newHandle = (TargetHandle*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xc, 0, 0);
                if (newHandle)
                {
                    newHandle->TargetId = 0xffffffff;
                    newHandle->AcquireCount = 0;
                    newHandle->Reserved = -1;
                }
                else
                {
                    newHandle = 0;
                }

                TargetHandle* addHandle = newHandle;
                newHandle->TargetId = BSGraphics_Renderer_CreateDepthStencilTarget(&BSGraphics_gRenderer, -1, str_Shared_target, arProperties);

                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&newHandle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = newHandle->TargetId;
                    apReservationA = newHandle;
                }

                BSTList_AddBack_BSGraphics(list, addHandle);
            }
        }
    }

acquired:
    handle = apReservationA;
    if (handle != (TargetHandle*)-1 && aPersistency.m_Persistency != 2)
        _InterlockedIncrement(&handle->AcquireCount);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_DepthStencilTargetProperties

// @f4 0x141d338f0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1158
namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_RenderTargetProperties {
namespace BSGraphics
{
struct RenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    int eFormat;
    unsigned int uiMultiSample;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    bool bEnableFastClear;
};

struct Renderer
{
    uint8_t pad0[0x1000];
};

struct RenderTargetManager
{
    struct Persistency
    {
        unsigned char m_Persistency;
        bool m_KeepTarget;
    };

    struct TargetHandle
    {
        unsigned int TargetId;
        long AcquireCount;
        long Reserved;
    };

    struct TTargetHandles
    {
        RenderTargetProperties Properties;
        uint8_t pad20[8];
    };

    void AcquireTarget(int aTarget, Persistency aPersistency,
                       const RenderTargetProperties& arProperties, unsigned int& arId,
                       TargetHandle*& apReservationA, TTargetHandles* apTargetHandle);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const char str_Shared_target[];
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern int BSGraphics_Renderer_CreateRenderTarget(BSGraphics::Renderer* renderer, int id, const char* name,
                         const BSGraphics::RenderTargetProperties& properties);

struct Node
{
    Node* pNext;
    unsigned char pad8[8];
    BSGraphics::RenderTargetManager::TargetHandle* pHandle;
};

struct Iter
{
    Node* pNode;
    void next() { pNode = pNode->pNext; }
};

extern void BSTList_begin(void* list, Iter* iter);
extern void BSTList_end(void* list, Iter* iter);
extern void BSTList_AddBack_BSGraphics(void* list, BSGraphics::RenderTargetManager::TargetHandle* const& handle);
extern void MemoryManager_UpdateInitState(char* allocator, unsigned int* state);
extern void* MemoryManager_Allocate(char* allocator, unsigned long long size, unsigned int align, bool threadScrap);

// src: PC_PDB_2019 0x141d338f0
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency,
                                                    const RenderTargetProperties& arProperties,
                                                    unsigned int& arId, TargetHandle*& apReservationA,
                                                    TTargetHandles* apTargetHandle)
{
    TargetHandle* handle = apReservationA;
    if (handle == (TargetHandle*)-1)
        return;

    if (arId == 0xffffffff)
    {
        if (aPersistency.m_Persistency == 2)
        {
            arId = BSGraphics_Renderer_CreateRenderTarget(&BSGraphics_gRenderer, -1, str_Shared_target, arProperties);
        }
        else
        {
            if (handle)
            {
                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&handle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = handle->TargetId;
                    apReservationA = handle;
                    goto acquired;
                }
            }

            {
                uint8_t* list = (uint8_t*)apTargetHandle + 0x20;
                Iter beginIter;
                Iter endIter;
                BSTList_begin(list, &beginIter);
                BSTList_end(list, &endIter);

                while (beginIter.pNode != endIter.pNode)
                {
                    TargetHandle* candidate = beginIter.pNode->pHandle;
                    if (candidate->Reserved == -1)
                    {
                        long oldReserved = -1;
                        oldReserved = _InterlockedCompareExchange(&candidate->Reserved, aTarget, oldReserved);
                        if (oldReserved == aTarget || oldReserved == -1)
                        {
                            arId = candidate->TargetId;
                            apReservationA = candidate;
                            goto acquired;
                        }
                    }
                    beginIter.next();
                }

                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

                TargetHandle* newHandle = (TargetHandle*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xc, 0, 0);
                if (newHandle)
                {
                    newHandle->TargetId = 0xffffffff;
                    newHandle->AcquireCount = 0;
                    newHandle->Reserved = -1;
                }
                else
                {
                    newHandle = 0;
                }

                TargetHandle* addHandle = newHandle;
                newHandle->TargetId = BSGraphics_Renderer_CreateRenderTarget(&BSGraphics_gRenderer, -1, str_Shared_target, arProperties);

                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&newHandle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = newHandle->TargetId;
                    apReservationA = newHandle;
                }

                BSTList_AddBack_BSGraphics(list, addHandle);
            }
        }
    }

acquired:
    handle = apReservationA;
    if (handle != (TargetHandle*)-1 && aPersistency.m_Persistency != 2)
        _InterlockedIncrement(&handle->AcquireCount);
}
}   // namespace ns_BSGraphics_RenderTargetManager_AcquireTarget_RenderTargetProperties

// @f4 0x141d33b50  bsgraphics/BSGraphicsRenderTargetManager.cpp:86
namespace ns_FindHandles_BSGraphics_CubeMapRenderTargetProperties {
uint64_t BSTArray_ForEach_CubeMapRenderTargetProperties(uint64_t, uint64_t);

uint64_t FindHandles_BSGraphics_CubeMapRenderTargetProperties(uint64_t aprHandles, uint64_t arProps, uint64_t arList)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arProps;
    *reinterpret_cast<uint64_t*>(aprHandles) = 0;
    localState1.value2 = aprHandles;
    const uint64_t callResult1 = BSTArray_ForEach_CubeMapRenderTargetProperties(arList, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_FindHandles_BSGraphics_CubeMapRenderTargetProperties

// @f4 0x141d33b80  bsgraphics/BSGraphicsRenderTargetManager.cpp:86
namespace ns_FindHandles_BSGraphics_DepthStencilTargetProperties {
struct Key;

// Carries the key being searched for and receives the matching entry.
struct LookupRequest {
    Key* key;
    void** result;
};

bool BSTArray_ForEach_DepthStencilTargetProperties(void* container, LookupRequest* request);

void FindHandles_BSGraphics_DepthStencilTargetProperties(void** aprHandles, Key* arProps, void* arList) {
    LookupRequest request;
    request.key = arProps;
    *aprHandles = nullptr;
    request.result = aprHandles;
    BSTArray_ForEach_DepthStencilTargetProperties(arList, &request);
}
}   // namespace ns_FindHandles_BSGraphics_DepthStencilTargetProperties

// @f4 0x141d33bb0  bsgraphics/BSGraphicsRenderTargetManager.cpp:86
extern "C" void BSTArray_ForEach_RenderTargetProperties(void* self, void* args);

extern "C" void FindHandles_BSGraphics_RenderTargetProperties(void* self, void* arProps, void* arList)
{
    void* args[2];
    args[0] = arProps;
    *(void**)self = nullptr;
    args[1] = self;
    BSTArray_ForEach_RenderTargetProperties(arList, args);
}

// @f4 0x141d33be0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_CubeMapRenderTargetProperties {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// BSGraphics::CubeMapRenderTargetProperties  // src: PDB 1.10.155
struct CubeMapRenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int eFormat;
    unsigned int uiMultiSample;
    bool bSampleable;
    int iAlias;
    int i360Alias;
    int i360Group;
    int i360TileHeight;

    bool operator==(const CubeMapRenderTargetProperties& other) const
    {
        return uiWidth == other.uiWidth && uiHeight == other.uiHeight && eFormat == other.eFormat &&
               uiMultiSample == other.uiMultiSample && bSampleable == other.bSampleable && iAlias == other.iAlias &&
               i360Alias == other.i360Alias && i360Group == other.i360Group && i360TileHeight == other.i360TileHeight;
    }
};

// BSGraphics::RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties>: only the properties are read.
struct CubeMapTargetHandles
{
    CubeMapRenderTargetProperties Properties;
};

// Captures of the finder lambda: the wanted properties and the slot receiving the match.
struct FindCubeMapHandles
{
    const CubeMapRenderTargetProperties& arProps;
    CubeMapTargetHandles*& aprHandles;

    BSContainer::ForEachResult operator()(CubeMapTargetHandles* handles) const
    {
        if (handles->Properties == arProps)
        {
            aprHandles = handles;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// BSTArray<TTargetHandles<CubeMapRenderTargetProperties>*, BSTArrayHeapAllocator>
struct CubeMapTargetArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        CubeMapTargetHandles** pCurrent;

        CubeMapTargetHandles*& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& other) const { return pCurrent != other.pCurrent; }
    };

    iterator BSTArray_begin_CubeMapRenderTargetProperties();
    iterator BSTArray_end_CubeMapRenderTargetProperties();

    iterator begin() { return BSTArray_begin_CubeMapRenderTargetProperties(); }
    iterator end() { return BSTArray_end_CubeMapRenderTargetProperties(); }

    BSContainer::ForEachResult BSTArray_ForEach_CubeMapRenderTargetProperties(const FindCubeMapHandles& functor);
};

BSContainer::ForEachResult CubeMapTargetArray::BSTArray_ForEach_CubeMapRenderTargetProperties(const FindCubeMapHandles& functor)
{
    CubeMapTargetArray& range = *this;
    iterator first = range.begin();
    iterator last = range.end();
    for (iterator it = first; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_CubeMapRenderTargetProperties

// @f4 0x141d33e60  bsgraphics/BSGraphicsRenderTargetManager.cpp:1219
namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_CubeMapRenderTargetProperties {
extern int BSGraphics_gRenderer;
int BSGraphics_Renderer_DestroyCubeMapRenderTarget(int*, uint32_t);

struct Persistency {
    uint8_t m_Persistency;
    uint8_t m_KeepTarget;
};

struct TargetHandle {
    long TargetId;
    long AcquireCount;
    long Reserved;
};

void BSGraphics_RenderTargetManager_ReleaseTarget_CubeMapRenderTargetProperties(void* unused, long aTarget, Persistency aPersistency, uint32_t* arId, TargetHandle* apReservationA)
{
    long remaining = 0;
    if ((uintptr_t)apReservationA != (uintptr_t)-1)
    {
        if (aPersistency.m_Persistency != 2)
        {
            remaining = _InterlockedExchangeAdd(&apReservationA->AcquireCount, -1) - 1;
        }
        if (aPersistency.m_Persistency != 1 && aPersistency.m_KeepTarget == 0 && remaining == 0)
        {
            if (aPersistency.m_Persistency == 2)
            {
                BSGraphics_Renderer_DestroyCubeMapRenderTarget(&BSGraphics_gRenderer, *arId);
                *arId = 0xffffffffu;
                return;
            }
            _InterlockedCompareExchange(&apReservationA->Reserved, -1, aTarget);
            *arId = 0xffffffffu;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_CubeMapRenderTargetProperties

// @f4 0x141d33ee0  bsgraphics/BSGraphicsRenderTargetManager.cpp:1219
namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_DepthStencilTargetProperties {
struct TargetHandle {
    uint32_t TargetId;
    volatile long refs;
    volatile long slot;
};

struct Persistency {
    uint8_t m_Persistency;
    uint8_t m_KeepTarget;
};

extern uint8_t BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyDepthStencilTarget(void*, int);

void BSGraphics_RenderTargetManager_ReleaseTarget_DepthStencilTargetProperties(void* a, int aTarget, Persistency aPersistency, uint32_t* arId, TargetHandle* apReservationA)
{
    long count = 0;
    if (apReservationA != (TargetHandle*)(intptr_t)-1)
    {
        if (aPersistency.m_Persistency != 2)
        {
            count = _InterlockedExchangeAdd(&apReservationA->refs, -1) - 1;
        }
        if (aPersistency.m_Persistency != 1 && aPersistency.m_KeepTarget == 0 && count == 0)
        {
            if (aPersistency.m_Persistency == 2)
            {
                BSGraphics_Renderer_DestroyDepthStencilTarget(&BSGraphics_gRenderer, (int)*arId);
            }
            else
            {
                _InterlockedCompareExchange(&apReservationA->slot, -1, aTarget);
            }
            *arId = 0xFFFFFFFFu;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_DepthStencilTargetProperties

// @f4 0x141d33f60  bsgraphics/BSGraphicsRenderTargetManager.cpp:1219
namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_RenderTargetProperties {
struct TargetHandle {
    uint32_t TargetId;
    long AcquireCount;
    long Reserved;
};

struct Persistency {
    uint8_t m_Persistency;
    uint8_t m_KeepTarget;
};

extern uint8_t BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyRenderTarget(void*, uint32_t);

void BSGraphics_RenderTargetManager_ReleaseTarget_RenderTargetProperties(void* unused, long aTarget, Persistency aPersistency, uint32_t* arId, TargetHandle* apReservationA)
{
    long count = 0;
    if (apReservationA != (TargetHandle*)-1)
    {
        if (aPersistency.m_Persistency != 2)
        {
            count = _InterlockedExchangeAdd(&apReservationA->AcquireCount, -1) - 1;
        }
        if (aPersistency.m_Persistency != 1 && aPersistency.m_KeepTarget == 0 && count == 0)
        {
            if (aPersistency.m_Persistency == 2)
            {
                BSGraphics_Renderer_DestroyRenderTarget(&BSGraphics_gRenderer, *arId);
                *arId = 0xffffffff;
                return;
            }
            _InterlockedCompareExchange(&apReservationA->Reserved, -1, aTarget);
            *arId = 0xffffffff;
        }
    }
}
}   // namespace ns_BSGraphics_RenderTargetManager_ReleaseTarget_RenderTargetProperties

// @f4 0x141d34170  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CubeMapRenderTargetProperties {
// src: PC_PDB_2019 0x141d34170


// BSTArray<T, BSTArrayHeapAllocator>::~BSTArray(): free the heap block (clearing the element
// count), destroy the shared element-count base, then destroy the allocator base.

void BSTArrayHeapAllocator_Deallocate(void* apAllocator);   // BSTArrayHeapAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(void* apAllocator);   // BSTArrayHeapAllocator destructor

struct HeapAllocStub
{
	void BSTArrayHeapAllocator_Deallocate();
	void BSTArrayHeapAllocator_dtor();

	void*        m_pData;       // +0x00
	unsigned int m_iCapacity;   // +0x08
	unsigned int m_uiPad;       // +0x0c

	~HeapAllocStub() { BSTArrayHeapAllocator_dtor(); }
};

struct ArrayCountStub
{
	void BSTArrayBase_dtor();

	int m_iSize;      // +0x10
	int m_iCapacity;  // +0x14

	~ArrayCountStub() { BSTArrayBase_dtor(); }
};

class LocalBSTArray
{
public:
	~LocalBSTArray();

	HeapAllocStub  m_alloc;   // +0x00
	ArrayCountStub m_base;    // +0x10
};

LocalBSTArray::~LocalBSTArray()
{
	if (m_alloc.m_pData)
	{
		m_alloc.BSTArrayHeapAllocator_Deallocate();
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSTArray_dtor_CubeMapRenderTargetProperties

// @f4 0x141d34290  bscore/bstlist.inl:138
namespace ns_BSTList_dtor_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Clear_BSGraphics(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_BSGraphics(void* apArg1)
{
    BSTList_Clear_BSGraphics(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_dtor_BSGraphics

// @f4 0x141d344e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CubeMapRenderTargetProperties {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
__int64 BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

inline __int64 ehdtor(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; LFrame(__int64 table, __int64 allocator) { q[0] = table; q[1] = allocator; } ~LFrame() { ehdtor((__int64)this); } };

__int64 BSTArray_Add_CubeMapRenderTargetProperties(__int64 self, __int64 aValue)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 addUninitialized;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(aValue));
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    {
        LFrame lframe(v1005, (__int64)(self));
        v1006 = (__int64)((__int64)(self) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        addUninitialized = (__int64)BSTArrayBase_AddUninitialized((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(addUninitialized) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(addUninitialized));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(addUninitialized);
}
}   // namespace ns_BSTArray_Add_CubeMapRenderTargetProperties

// @f4 0x141d34550  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DepthStencilTargetProperties {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
__int64 BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

inline __int64 ehdtor(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; LFrame(__int64 table, __int64 allocator) { q[0] = table; q[1] = allocator; } ~LFrame() { ehdtor((__int64)this); } };

__int64 BSTArray_Add_DepthStencilTargetProperties(__int64 self, __int64 aValue)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 addUninitialized;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(aValue));
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    {
        LFrame lframe(v1005, (__int64)(self));
        v1006 = (__int64)((__int64)(self) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        addUninitialized = (__int64)BSTArrayBase_AddUninitialized((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(addUninitialized) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(addUninitialized));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(addUninitialized);
}
}   // namespace ns_BSTArray_Add_DepthStencilTargetProperties

// @f4 0x141d345c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_RenderTargetProperties {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
__int64 BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

inline __int64 ehdtor(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; LFrame(__int64 table, __int64 allocator) { q[0] = table; q[1] = allocator; } ~LFrame() { ehdtor((__int64)this); } };

__int64 BSTArray_Add_RenderTargetProperties(__int64 self, __int64 aValue)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 addUninitialized;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(aValue));
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    {
        LFrame lframe(v1005, (__int64)(self));
        v1006 = (__int64)((__int64)(self) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        addUninitialized = (__int64)BSTArrayBase_AddUninitialized((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(addUninitialized) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(addUninitialized));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(addUninitialized);
}
}   // namespace ns_BSTArray_Add_RenderTargetProperties

// @f4 0x141d34660  bscore/bstlist.inl:311
namespace ns_BSTList_AddBack_BSGraphics {
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

namespace BSGraphics {
namespace RenderTargetManager {
    struct TargetHandle;
}
}

struct BSTListHeapAllocator {
    static void* Allocate(uint64_t size) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

template <typename T, typename Allocator>
class BSTList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T kItem;
    };
    Node* AllocNode() { return static_cast<Node*>(Allocator::Allocate(sizeof(Node))); }
    bool AddBack(T const& aValue);
    Node* pHead;
};

// src: PC_PDB_2019 0x141d34660
bool BSTList<BSGraphics::RenderTargetManager::TargetHandle*, BSTListHeapAllocator>::AddBack(BSGraphics::RenderTargetManager::TargetHandle* const& aValue) {
    bool bResult = false;
    if (!pHead) {
        pHead = AllocNode();
        if (pHead) {
            pHead->pNext = pHead;
            pHead->pPrev = pHead;
        }
    }
    if (pHead) {
        Node* pNode = AllocNode();
        if (pNode) {
            new (&pNode->kItem) BSGraphics::RenderTargetManager::TargetHandle*(aValue);
            pNode->pNext = pHead;
            pNode->pPrev = pHead->pPrev;
            pHead->pPrev->pNext = pNode;
            pHead->pPrev = pNode;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTList_AddBack_BSGraphics

// @f4 0x141d34810  bscore/bstlist.inl:1306
namespace ns_BSTListHeapAllocator_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTListHeapAllocator_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_BSTListHeapAllocator_Allocate

// @f4 0x141d34850  bscore/bstlist.inl:473
namespace ns_BSTList_Begin {
struct Holder {
    void** pointer;  // 00
};

// src: reasoned; copies the value the held pointer points to into *result (null without one) and returns result. Name unknown.
void** BSTList_Begin(const Holder* holder, void** result)
{
    void** pointer = holder->pointer;
    if (pointer) {
        *result = *pointer;
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_BSTList_Begin

// @f4 0x141d34870  bscore/bscoremath.h:166
// src: REASONED conditionally replaces the shared 32-bit value and returns its previous value.
long CompareExchangeAgainstValue(volatile long* target, long expected, long replacement) {
    return _InterlockedCompareExchange(target, replacement, expected);
}

// @f4 0x141d34880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CubeMapRenderTargetProperties {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetPropertiesPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CubeMapRenderTargetProperties

// @f4 0x141d348b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DepthStencilTargetProperties {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetPropertiesPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DepthStencilTargetProperties

// @f4 0x141d348e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RenderTargetProperties {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetPropertiesPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RenderTargetProperties

// @f4 0x141d34910  bscore/bstlist.inl:970
namespace ns_BSTList_Clear_BSGraphics {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_Clear_BSGraphics(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace ns_BSTList_Clear_BSGraphics

// @f4 0x141d349a0  bscore/bstlist.inl:1057
namespace ns_BSTList_CreateList_BSGraphics {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* initState);

bool BSTList_CreateList_BSGraphics(ListNode** result)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace ns_BSTList_CreateList_BSGraphics

// @f4 0x141d34a00  bscore/bstlist.inl:1095
namespace ns_BSTList_CreateNode_BSGraphics {
// BSTList_CreateNode_BSGraphics: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* BSTList_CreateNode_BSGraphics(const NodeValue& value);
};

ListNode* NodeList::BSTList_CreateNode_BSGraphics(const NodeValue& aP0)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(aP0);
    return node;
}
}   // namespace ns_BSTList_CreateNode_BSGraphics

// @f4 0x141d34a60  bscore/bstlist.inl:1314
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTListHeapAllocator_Deallocate_BSGraphics(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141d34ab0  bscore/bstlist.inl:1077
namespace ns_BSTList_DestroyList_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_DestroyList_BSGraphics(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BSTList_DestroyList_BSGraphics

// @f4 0x141d34b10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CubeMapRenderTargetProperties {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CubeMapRenderTargetProperties()
{
}
}   // namespace ns_BSTArray_DestructItems_CubeMapRenderTargetProperties

// @f4 0x141d34b20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DepthStencilTargetProperties {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DepthStencilTargetProperties()
{
}
}   // namespace ns_BSTArray_DestructItems_DepthStencilTargetProperties

// @f4 0x141d34b30  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_RenderTargetProperties {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RenderTargetProperties()
{
}
}   // namespace ns_BSTArray_DestructItems_RenderTargetProperties

// @f4 0x141d34b40  bscore/bstlist.inl:493
namespace ns_BSTList_End_BSGraphics {
void* BSTList_End_BSGraphics(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace ns_BSTList_End_BSGraphics

// @f4 0x141d34b50  bscore/bscoremath.h:144
// src: reasoned; atomically increments the count and returns the new value. Name unknown.
long BSTAtomicValue_int_Increment(volatile long* count)
{
    return _InterlockedIncrement(count);
}

// @f4 0x141d34b60  bsgraphics/BSGraphicsRenderTargetManager.h:163
namespace ns_BSGraphics_RenderTargetManager_QGetEnableDynamicResolution {
// BSGraphics_RenderTargetManager_QGetEnableDynamicResolution: whether the 32-bit value at +0xFB4 is zero.
// src: reasoned (name unknown)
struct RenderTargetManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    uint64_t unkE08;  // E08
    uint64_t unkE10;  // E10
    uint64_t unkE18;  // E18
    uint64_t unkE20;  // E20
    uint64_t unkE28;  // E28
    uint64_t unkE30;  // E30
    uint64_t unkE38;  // E38
    uint64_t unkE40;  // E40
    uint64_t unkE48;  // E48
    uint64_t unkE50;  // E50
    uint64_t unkE58;  // E58
    uint64_t unkE60;  // E60
    uint64_t unkE68;  // E68
    uint64_t unkE70;  // E70
    uint64_t unkE78;  // E78
    uint64_t unkE80;  // E80
    uint64_t unkE88;  // E88
    uint64_t unkE90;  // E90
    uint64_t unkE98;  // E98
    uint64_t unkEA0;  // EA0
    uint64_t unkEA8;  // EA8
    uint64_t unkEB0;  // EB0
    uint64_t unkEB8;  // EB8
    uint64_t unkEC0;  // EC0
    uint64_t unkEC8;  // EC8
    uint64_t unkED0;  // ED0
    uint64_t unkED8;  // ED8
    uint64_t unkEE0;  // EE0
    uint64_t unkEE8;  // EE8
    uint64_t unkEF0;  // EF0
    uint64_t unkEF8;  // EF8
    uint64_t unkF00;  // F00
    uint64_t unkF08;  // F08
    uint64_t unkF10;  // F10
    uint64_t unkF18;  // F18
    uint64_t unkF20;  // F20
    uint64_t unkF28;  // F28
    uint64_t unkF30;  // F30
    uint64_t unkF38;  // F38
    uint64_t unkF40;  // F40
    uint64_t unkF48;  // F48
    uint64_t unkF50;  // F50
    uint64_t unkF58;  // F58
    uint64_t unkF60;  // F60
    uint64_t unkF68;  // F68
    uint64_t unkF70;  // F70
    uint64_t unkF78;  // F78
    uint64_t unkF80;  // F80
    uint64_t unkF88;  // F88
    uint64_t unkF90;  // F90
    uint64_t unkF98;  // F98
    uint64_t unkFA0;  // FA0
    uint64_t unkFA8;  // FA8
    uint32_t iNbFramesSinceLastIncrease;  // FB0
    uint32_t uiDynamicResolutionDisabled;  // FB4

    bool BSGraphics_RenderTargetManager_QGetEnableDynamicResolution();
};

bool RenderTargetManager::BSGraphics_RenderTargetManager_QGetEnableDynamicResolution()
{
    return uiDynamicResolutionDisabled == 0;
}
}   // namespace ns_BSGraphics_RenderTargetManager_QGetEnableDynamicResolution

// @f4 0x141d34b70  bsgraphics/win32/BSGraphicsRenderer.inl:632
namespace ns_BSGraphics_Renderer_ResummarizeHTileDepthStencilTarget {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_ResummarizeHTileDepthStencilTarget()
{
}
}   // namespace ns_BSGraphics_Renderer_ResummarizeHTileDepthStencilTarget

// @f4 0x141d34b80  bsgraphics/win32/BSGraphicsRenderer.inl:1290
namespace ns_BSGraphics_Renderer_SetCSTextureDepthStencil {
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct ID3D11ShaderResourceView;

struct RenderThreadState
{
    uint32_t dirtyFlags;
    unsigned char otherMasks[0x18];
    uint32_t computeDepthStencilDirty;
    uint32_t computeDepthStencilCountsDirty;
    unsigned char otherState[4];
    bool needsUpdate;
    unsigned char otherBindings[0x4f7];
    ID3D11ShaderResourceView* computeDepthStencil[16];
    uint32_t computeDepthStencilCount[16];
};

struct RenderThreadData
{
    unsigned char otherThreadState[0x1b70];
    RenderThreadState state;
};

extern __declspec(thread) RenderThreadData* BSGraphics_pCurContext;
extern RenderThreadData* BSGraphics_pDefaultContext;

namespace BSGraphics
{
    // src: CommonLibF4, RE/B/BSGraphics.h
    class DepthStencilTarget
    {
    public:
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* views[4];
        ID3D11DepthStencilView* readOnlyDepthViews[4];
        ID3D11DepthStencilView* readOnlyStencilViews[4];
        ID3D11DepthStencilView* readOnlyDepthStencilViews[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };

    struct RendererData
    {
        unsigned char precedingTargets[0x1d48];
        DepthStencilTarget depthStencilTargets[13];
    };

    class Renderer
    {
    protected:
        void SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);

    private:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };

    // src: PC_PDB_2019 0x141d34b80
    void Renderer::SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget)
    {
        ID3D11ShaderResourceView* texture = Data.depthStencilTargets[aiDepthStencilTarget].srViewDepth;
        RenderThreadData* threadData = BSGraphics_pCurContext;
        RenderThreadState& state = threadData ? threadData->state : BSGraphics_pDefaultContext->state;
        if (state.computeDepthStencil[auiStage] != texture)
        {
            state.computeDepthStencil[auiStage] = texture;
            state.dirtyFlags |= 1;
            state.needsUpdate = true;
            const uint32_t stageMask = 1u << auiStage;
            state.computeDepthStencilDirty |= stageMask;
            if (state.computeDepthStencilCount[auiStage] != 0)
            {
                state.computeDepthStencilCount[auiStage] = 0;
                state.computeDepthStencilCountsDirty |= stageMask;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetCSTextureDepthStencil

// @f4 0x141d34c10  bsgraphics/win32/bsgraphicsrenderer_win32.h:886
namespace ns_BSGraphics_RendererShadowState_SetCSTextureDirty {
struct RendererShadowState {
    char unk00[0x1c];
    unsigned int mask;  // 1c
    void SetCSTextureDirty(int n);
};

// src: reasoned; sets bit n of the +0x1c mask. Name unknown.
void RendererShadowState::SetCSTextureDirty(int aiFlag)
{
    mask |= 1 << aiFlag;
}
}   // namespace ns_BSGraphics_RendererShadowState_SetCSTextureDirty

// @f4 0x141d34c30  bsgraphics/win32/BSGraphicsRenderer.inl:1101
namespace ns_BSGraphics_Renderer_SetCSTextureRenderTarget {
// The renderer's shadow copy of the device state.
struct ShadowState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t textureDirty;
    uint32_t samplerDirty;
    uint32_t unk24;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    void* textures[16];
    uint32_t samplerModes[16];
};

struct RenderContext {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    ShadowState state;
};

// The calling thread's render context, when it has its own.
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
// The default render context.
extern RenderContext* BSGraphics_pDefaultContext;

// A texture slot of the table: the texture and its alternate.
struct TextureEntry {
    void* texture;
    void* alternate;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Renderer {
    void BSGraphics_Renderer_SetCSTextureRenderTarget(uint32_t slot, uint32_t index, bool alternate);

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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    TextureEntry entries[1];
};

// Binds texture `index` (or its alternate) to slot `slot` of the current context's shadow state, marking the slot
// dirty and resetting its sampler mode.
void Renderer::BSGraphics_Renderer_SetCSTextureRenderTarget(uint32_t auiStage, uint32_t aiRenderTarget, bool abCopy)
{
    void* texture = abCopy ? entries[aiRenderTarget].alternate : entries[aiRenderTarget].texture;
    RenderContext* context = BSGraphics_pCurContext;
    ShadowState* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->textures[auiStage] != texture) {
        state->textures[auiStage] = texture;
        uint32_t mask = 1u << auiStage;
        state->textureDirty |= mask;
        if (state->samplerModes[auiStage] != 0) {
            state->samplerModes[auiStage] = 0;
            state->samplerDirty |= mask;
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetCSTextureRenderTarget

// @f4 0x141d34cd0  bsgraphics/win32/bsgraphicsrenderer_win32.h:894
namespace ns_BSGraphics_RendererShadowState_SetCSTextureStateDirty {
struct RendererShadowState {
    char unk00[0x20];
    unsigned int mask;  // 20
    void SetCSTextureStateDirty(int n);
};

// src: reasoned; sets bit n of the +0x20 mask. Name unknown.
void RendererShadowState::SetCSTextureStateDirty(int aiFlag)
{
    mask |= 1 << aiFlag;
}
}   // namespace ns_BSGraphics_RendererShadowState_SetCSTextureStateDirty

// @f4 0x141d34cf0  bsgraphics/win32/bsgraphicsrenderer_win32.h:898
namespace ns_BSGraphics_RendererShadowState_SetCSUAVDirty {
struct RendererShadowState {
    char unk00[0x24];
    unsigned int mask;  // 24
    void SetCSUAVDirty(int n);
};

// src: reasoned; sets bit n of the +0x24 mask. Name unknown.
void RendererShadowState::SetCSUAVDirty(int aiFlag)
{
    mask |= 1 << aiFlag;
}
}   // namespace ns_BSGraphics_RendererShadowState_SetCSUAVDirty

// @f4 0x141d34d10  bsgraphics/win32/BSGraphicsRenderer.inl:958
namespace ns_BSGraphics_Renderer_SetCSUnorderedAccessTarget {
struct Inner {
    uint8_t pad0[0x24];
    uint32_t flags;
    uint8_t pad28[0x5b8];
    uint64_t slots[64];
};

struct Context {
    uint8_t pad0[0x1b70];
    Inner inner;
};

extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;

void BSGraphics_CheckCurrentThread();

class Renderer {
public:
    void SetCSUnorderedAccessTarget(uint32_t index, int slot);
};

void Renderer::SetCSUnorderedAccessTarget(uint32_t auiIndex, int auiTarget)
{
    BSGraphics_CheckCurrentThread();
    uint64_t value = 0;
    if (auiTarget != -1) {
        value = *(uint64_t*)(this + (int64_t)auiTarget * 48 + 0xa90);
    }
    Context* ctx = BSGraphics_pCurContext;
    Inner* in;
    if (ctx != 0) {
        in = (Inner*)((uint8_t*)ctx + 0x1b70);
    } else {
        in = (Inner*)((uint8_t*)BSGraphics_pDefaultContext + 0x1b70);
    }
    if (in->slots[auiIndex] != value) {
        in->slots[auiIndex] = value;
        in->flags |= (1u << auiIndex);
    }
}
}   // namespace ns_BSGraphics_Renderer_SetCSUnorderedAccessTarget

// @f4 0x141d34e50  bsgraphics/win32/BSGraphicsRenderer.inl:186
namespace ns_BSGraphics_Renderer_SetRenderTarget {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t BSGraphics_gState_uiFrameID;
extern __declspec(thread) uint32_t BSGraphics_pContext;
extern void BSGraphics_CheckCurrentThread(void);

void BSGraphics_Renderer_SetRenderTarget(int64_t self,uint32_t *arShadowState,uint32_t auiIndex,int aiTarget,uint32_t aeMode)
{
  int64_t *value1;

  BSGraphics_CheckCurrentThread();
  if (aeMode == BSGraphics::SRTM_FORCE_COPY_RESTORE) {
    aeMode = BSGraphics::SRTM_NO_CLEAR;
    value1 = *(int64_t **)
              &BSGraphics_pContext;
    ((Callback3V)(*(uint64_t *)(*value1 + 0x178)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(self + 0xa70 + (int64_t)(int)aiTarget * 0x30)), (uint64_t)(*(uint64_t *)(self + 0xa68 + (int64_t)(int)aiTarget * 0x30)));
  }
  if (((arShadowState[(uint64_t)auiIndex + 0xb] != aiTarget) ||
      (arShadowState[(uint64_t)auiIndex + 0x17] != aeMode)) || (aeMode != BSGraphics::SRTM_NO_CLEAR)) {
    arShadowState[(uint64_t)auiIndex + 0xb] = aiTarget;
    arShadowState[0x15] = 0xffffffff;
    arShadowState[(uint64_t)auiIndex + 0x17] = aeMode;
    *arShadowState = *arShadowState | 1;
  }
  if (auiIndex == 0) {
    BSGraphics_gState_uiFrameID = BSGraphics_gState_uiFrameID + 1;
  }
  return;
}
}   // namespace ns_BSGraphics_Renderer_SetRenderTarget

// @f4 0x141d34ff0  bsgraphics/win32/BSGraphicsRenderer.inl:1142
namespace ns_BSGraphics_Renderer_SetTextureDepth_BSGraphicsRenderTargetManager {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d34ff0
    void SetTextureDepth(uint32_t slot, int target);
};

// src: PC_PDB_2019 0x141d34ff0
void Renderer::SetTextureDepth(uint32_t auiStage, int aiDepthStencilTarget)
{
    void* view = depthStencilTargets[aiDepthStencilTarget].depthResourceView;
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    if (state->psTexture[auiStage] != view) {
        state->psTexture[auiStage] = view;
        state->stateUpdateFlags |= 1;
        state->depthTextureBound = true;
        state->psResourceModifiedBits |= 1 << auiStage;
        if (state->psTextureMinLodMode[auiStage] != 0) {
            state->psTextureMinLodMode[auiStage] = 0;
            state->psSamplerModifiedBits |= 1 << auiStage;
        }
    }
}
}
}   // namespace ns_BSGraphics_Renderer_SetTextureDepth_BSGraphicsRenderTargetManager

// @f4 0x141d35080  bsgraphics/win32/BSGraphicsRenderer.inl:1171
namespace ns_BSGraphics_Renderer_SetTextureDepth_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0;
    uint32_t unk4A4;
    uint32_t unk4A8;
    uint32_t unk4AC;
    uint32_t unk4B0;
    uint32_t unk4B4;
    uint32_t unk4B8;
    uint32_t unk4BC;
    uint32_t unk4C0;
    uint32_t unk4C4;
    uint32_t unk4C8;
    uint32_t unk4CC;
    uint32_t unk4D0;
    uint32_t unk4D4;
    uint32_t unk4D8;
    uint32_t unk4DC;
    uint32_t unk4E0;
    uint32_t unk4E4;
    uint32_t unk4E8;
    uint32_t unk4EC;
    uint32_t unk4F0;
    uint32_t unk4F4;
    uint32_t unk4F8;
    uint32_t unk4FC;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50C;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
};

class Renderer
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d34ff0
    void SetTextureDepth(uint32_t slot, int target);

    // src: PC_PDB_2019 0x141d35080
    void SetTextureDepth(uint32_t slot, int target, TextureAddressMode addressMode);
};

// src: PC_PDB_2019 0x141d35080
void Renderer::SetTextureDepth(uint32_t auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode)
{
    SetTextureDepth(auiStage, aiDepthStencilTarget);
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    if (state->psTextureAddressMode[auiStage] != aeMode) {
        state->psTextureAddressMode[auiStage] = aeMode;
        state->psSamplerModifiedBits |= 1 << auiStage;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_SetTextureDepth_TextureAddressMode

// @f4 0x141d350f0  bsgraphics/win32/BSGraphicsRenderer.inl:1128
namespace ns_BSGraphics_Renderer_SetTextureRenderTarget_TextureAddressMode {
// The values last sent to the graphics device, with a bit per slot that changed.
struct StateCache {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t changedSlots;
    uint32_t unk1C;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t slotValues[16];
};

// The data of one renderer context.
struct RendererData {
    uint64_t pShadowState;
    uint64_t D3DResourceCreator;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pDevice;
    uint64_t pContext;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    StateCache cache;
};

// The calling thread's renderer context, when it has its own.
extern __declspec(thread) RendererData* BSGraphics_pCurContext;
// The main renderer context.
extern RendererData* BSGraphics_pDefaultContext;

inline StateCache* GetStateCache() throw()
{
    RendererData* data = BSGraphics_pCurContext;
    if (data) {
        return &data->cache;
    }
    return &BSGraphics_pDefaultContext->cache;
}

void BSGraphics_Renderer_SetTextureRenderTarget_BSGraphicsRenderTargetManager(void* device, uint32_t slot, void* resource, bool flag) throw();

// Sets a resource for a slot and records the slot's new value, marking the slot as changed when it differs.
void BSGraphics_Renderer_SetTextureRenderTarget_TextureAddressMode(void* device, uint32_t auiStage, void* aiRenderTarget, uint32_t aeMode, bool abCopy)
{
    BSGraphics_Renderer_SetTextureRenderTarget_BSGraphicsRenderTargetManager(device, auiStage, aiRenderTarget, abCopy);
    StateCache* cache = GetStateCache();
    if (cache->slotValues[auiStage] != aeMode) {
        cache->slotValues[auiStage] = aeMode;
        cache->changedSlots |= 1 << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTextureRenderTarget_TextureAddressMode

// @f4 0x141d35160  bsgraphics/win32/BSGraphicsRenderer.inl:1075
namespace ns_BSGraphics_Renderer_SetTextureRenderTarget_BSGraphicsRenderTargetManager {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d35160
    void SetTextureRenderTarget(uint32_t slot, int target, bool copy);
};

// src: PC_PDB_2019 0x141d35160
void Renderer::SetTextureRenderTarget(uint32_t auiStage, int aiRenderTarget, bool abCopy)
{
    void* view = abCopy ? renderTargets[aiRenderTarget].copyResourceView : renderTargets[aiRenderTarget].resourceView;
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    if (state->psTexture[auiStage] != view) {
        state->psTexture[auiStage] = view;
        state->psResourceModifiedBits |= 1 << auiStage;
        if (state->psTextureMinLodMode[auiStage] != 0) {
            state->psTextureMinLodMode[auiStage] = 0;
            state->psSamplerModifiedBits |= 1 << auiStage;
        }
    }
}
}
}   // namespace ns_BSGraphics_Renderer_SetTextureRenderTarget_BSGraphicsRenderTargetManager

// @f4 0x141d35200  bsgraphics/win32/BSGraphicsRenderer.inl:1185
namespace ns_BSGraphics_Renderer_SetTextureStencil_BSGraphicsRenderTargetManager {
struct DepthStencil {
    char unknown00[0x1de8];
    void* surface;
};

struct RenderState {
    uint32_t flags;                 // 0x00
    char unknown04[0x10];
    uint32_t dirtyMask;             // 0x14
    uint32_t dirtyMask2;            // 0x18
    char unknown1c[0xd];
    uint8_t dirty;                  // 0x29
    char unknown2a[0x3e0 - 0x2a];
    void* resources[16];            // 0x3e0
    uint32_t values[32];            // 0x460
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

class Renderer {
public:
    void SetTextureStencil(uint32_t auiStage, int aiDepthStencilTarget);

    char pad[0x1de8];
    struct { void* surface; char rest[0x90]; } targets[1];
};

// src: PC_PDB_2019 0x141d35200
void Renderer::SetTextureStencil(uint32_t auiStage, int aiDepthStencilTarget)
{
    void* resource = targets[aiDepthStencilTarget].surface;
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.resources[auiStage] != resource)
    {
        s.resources[auiStage] = resource;
        s.flags |= 1;
        s.dirty = 1;
        s.dirtyMask |= 1u << auiStage;
        if (s.values[auiStage] != 0)
        {
            s.values[auiStage] = 0;
            s.dirtyMask2 |= 1u << auiStage;
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTextureStencil_BSGraphicsRenderTargetManager

// @f4 0x141d35290  bsgraphics/win32/BSGraphicsRenderer.inl:1214
namespace ns_BSGraphics_Renderer_SetTextureStencil_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d35200
    void SetTextureStencil(uint32_t slot, int target);

    // src: PC_PDB_2019 0x141d35290
    void SetTextureStencil(uint32_t slot, int target, TextureAddressMode addressMode);
};

// src: PC_PDB_2019 0x141d35290
void Renderer::SetTextureStencil(uint32_t auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode)
{
    SetTextureStencil(auiStage, aiDepthStencilTarget);
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    if (state->psTextureAddressMode[auiStage] != aeMode) {
        state->psTextureAddressMode[auiStage] = aeMode;
        state->psSamplerModifiedBits |= 1 << auiStage;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_SetTextureStencil_TextureAddressMode

// @f4 0x141d35360  bsgraphics/win32/BSGraphicsRenderer.inl:818
namespace ns_BSGraphics_Renderer_SetVSTextureDepthStencil_BSGraphicsRenderTargetManager {
// src: PC_PDB_2019 0x141d35360

namespace BSGraphics {

struct TargetEntry
{
    void* pTarget;              // +0x00
    uint8_t pad[0x98 - 8];
};

class Renderer
{
protected:
    void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);

    uint8_t pad0[0x1de0];
    TargetEntry m_targets[1];   // +0x1de0, stride 0x98
};

} // namespace BSGraphics

struct RenderState
{
    uint32_t m_flags0;          // +0x00
    uint32_t m_flagsStage;      // +0x04
    uint32_t m_flags2;          // +0x08
    uint8_t pad0[0x28 - 0x0c];
    uint8_t m_byte28;           // +0x28
    uint8_t pad1[0x160 - 0x29];
    void* m_pStencil[16];       // +0x160, stride 8
    uint32_t m_dword1e0[16];    // +0x1e0, stride 4
};

extern "C" __declspec(thread) RenderState* BSGraphics_pCurContext;
extern "C" void* BSGraphics_pDefaultContext;

void BSGraphics::Renderer::SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget)
{
    void* pTarget = m_targets[aiDepthStencilTarget].pTarget;
    void* pFinal;
    if (BSGraphics_pCurContext)
        pFinal = (void*)((char*)BSGraphics_pCurContext + 0x1b70);
    else
        pFinal = (void*)((char*)BSGraphics_pDefaultContext + 0x1b70);
    RenderState* pState = (RenderState*)pFinal;

    if (pState->m_pStencil[auiStage] != pTarget)
    {
        pState->m_pStencil[auiStage] = pTarget;
        pState->m_flags0 |= 1u;
        pState->m_byte28 = 1;
        uint32_t mask = 1u << auiStage;
        pState->m_flagsStage |= mask;
        if (pState->m_dword1e0[auiStage] != 0)
        {
            pState->m_dword1e0[auiStage] = 0;
            pState->m_flags2 |= mask;
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetVSTextureDepthStencil_BSGraphicsRenderTargetManager

// @f4 0x141d353f0  bsgraphics/win32/BSGraphicsRenderer.inl:847
namespace ns_BSGraphics_Renderer_SetVSTextureDepthStencil_TextureAddressMode {
namespace BSGraphics {
    enum TextureAddressMode {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0
    };

    // The renderer state the next draw flushes.  src: PC_PDB_2019 (class name).  Reasoned fields.
    struct RendererShadowState {
        uint8_t unk00[0x08];
        uint32_t uiVSTextureDirtyBits;
        uint8_t unk0c[0xdc - 0x0c];
        uint32_t VSTextureAddressMode[16];
    };

    // This thread's render context.  Reasoned layout.
    struct RenderContext {
        uint8_t unk00[0x1b70];
        RendererShadowState kShadowState;
    };

    // src: PC_PDB_2019 (class and member names)
    class Renderer {
    public:
        void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode);

    protected:
        void SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;   // this thread's render context
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;                      // the default render context

namespace BSGraphics {
    static inline RendererShadowState* GetRendererShadowState()
    {
        RenderContext* pContext = BSGraphics_pCurContext;
        if (pContext) {
            return &pContext->kShadowState;
        }
        return &BSGraphics_pDefaultContext->kShadowState;
    }

    // src: PC_PDB_2019 0x141d353f0
    void Renderer::SetVSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget, TextureAddressMode aeMode)
    {
        SetVSTextureDepthStencil(auiStage, aiDepthStencilTarget);
        RendererShadowState* pState = GetRendererShadowState();
        if (pState->VSTextureAddressMode[auiStage] != static_cast<uint32_t>(aeMode)) {
            pState->VSTextureAddressMode[auiStage] = aeMode;
            pState->uiVSTextureDirtyBits |= 1 << auiStage;
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetVSTextureDepthStencil_TextureAddressMode

// @f4 0x141d35480  bsgraphics/win32/BSGraphicsRenderer.inl:804
namespace ns_BSGraphics_Renderer_SetVSTextureRenderTarget_TextureAddressMode {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* BSGraphics_pCurContext;
extern RenderThreadContext* BSGraphics_pDefaultContext;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d354f0
    void SetVSTextureRenderTarget(uint32_t slot, int target, bool copy);

    // src: PC_PDB_2019 0x141d35480
    void SetVSTextureRenderTarget(uint32_t slot, int target, TextureAddressMode addressMode, bool copy);
};

// src: PC_PDB_2019 0x141d35480
void Renderer::SetVSTextureRenderTarget(uint32_t auiStage, int aiRenderTarget, TextureAddressMode aeMode, bool abCopy)
{
    SetVSTextureRenderTarget(auiStage, aiRenderTarget, abCopy);
    RenderThreadContext* context = BSGraphics_pCurContext;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &BSGraphics_pDefaultContext->shadowState;
    }
    if (state->vsTextureAddressMode[auiStage] != aeMode) {
        state->vsTextureAddressMode[auiStage] = aeMode;
        state->vsSamplerModifiedBits |= 1 << auiStage;
    }
}
}
}   // namespace ns_BSGraphics_Renderer_SetVSTextureRenderTarget_TextureAddressMode

// @f4 0x141d354f0  bsgraphics/win32/BSGraphicsRenderer.inl:777
namespace ns_BSGraphics_Renderer_SetVSTextureRenderTarget_BSGraphicsRenderTargetManager {
struct Slot {
    void* first;
    void* second;
    char unknown10[0x20];
};

struct Renderer {
    char unknown00[0xa80];
    Slot slots[1];
    void SetVSTextureRenderTarget(uint32_t index, int slotIndex, bool useSecond);
};

struct RenderState {
    uint32_t unknown00;
    uint32_t dirtyMask;             // 0x04
    uint32_t dirtyMask2;            // 0x08
    char unknown0c[0x154];
    void* resources[16];            // 0x160
    uint32_t values[32];            // 0x1e0
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void Renderer::SetVSTextureRenderTarget(uint32_t auiStage, int aiRenderTarget, bool abCopy)
{
    void* resource = abCopy ? slots[aiRenderTarget].second : slots[aiRenderTarget].first;
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.resources[auiStage] != resource)
    {
        s.resources[auiStage] = resource;
        s.dirtyMask |= 1u << auiStage;
        if (s.values[auiStage] != 0)
        {
            s.values[auiStage] = 0;
            s.dirtyMask2 |= 1u << auiStage;
        }
    }
}
}   // namespace ns_BSGraphics_Renderer_SetVSTextureRenderTarget_BSGraphicsRenderTargetManager

// @f4 0x141d35590  bsgraphics/win32/bsgraphicsrenderer_win32.h:865
namespace ns_BSGraphics_RendererShadowState_SetVSTextureStateDirty {
struct RendererShadowState {
    void* unk00;        // 00
    unsigned int uiVSTextureStateDirty;  // 08
    void SetVSTextureStateDirty(int n);
};

// src: reasoned; sets bit n of the +8 mask. Name unknown.
void RendererShadowState::SetVSTextureStateDirty(int aiFlag)
{
    uiVSTextureStateDirty |= 1 << aiFlag;
}
}   // namespace ns_BSGraphics_RendererShadowState_SetVSTextureStateDirty

// @f4 0x141d355b0  bsgraphics/win32/BSGraphicsRenderer.inl:246
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_SyncDepthTarget()
{
}

// @f4 0x141d355c0  bsgraphics/win32/BSGraphicsRenderer.inl:237
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_SyncRenderTarget()
{
}

// @f4 0x141d355d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_CubeMapRenderTargetProperties {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_CubeMapRenderTargetProperties(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_CubeMapRenderTargetProperties

// @f4 0x141d355f0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_DepthStencilTargetProperties {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_DepthStencilTargetProperties(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_DepthStencilTargetProperties

// @f4 0x141d35610  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_RenderTargetProperties {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_RenderTargetProperties(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_begin_RenderTargetProperties

// @f4 0x141d35630  bscore/bstlist.h:242
namespace ns_BSTList_begin {
void BSTList_Begin(void*, void*);

void* BSTList_begin(void* apArg1, void* apArg2)
{
    BSTList_Begin(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_BSTList_begin

// @f4 0x141d35650  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_CubeMapRenderTargetProperties {
extern "C" uint64_t* BSTArray_end_CubeMapRenderTargetProperties(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_CubeMapRenderTargetProperties

// @f4 0x141d35680  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_DepthStencilTargetProperties {
extern "C" uint64_t* BSTArray_end_DepthStencilTargetProperties(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_DepthStencilTargetProperties

// @f4 0x141d356b0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_RenderTargetProperties(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x141d356e0  bscore/bstlist.h:243
namespace ns_BSTList_end {
void BSTList_End_BSGraphics(void*, void*);

void* BSTList_end(void* apArg1, void* apArg2)
{
    BSTList_End_BSGraphics(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_BSTList_end

// @f4 0x142af6de0  bsgraphics/BSGraphicsRenderTargetManager.cpp:56
namespace ns_init_CubeMapRenderTargetHandleA {
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern BSTArrayHeapAllocator CubeMapRenderTargetHandleA;
extern BSTArrayBase CubeMapRenderTargetHandleA_iSize;
extern void atexit_CubeMapRenderTargetHandleA();
extern "C" int atexit(void (*)());

void init_CubeMapRenderTargetHandleA()
{
    try {
        BSTArrayHeapAllocator_ctor(&CubeMapRenderTargetHandleA);
    } catch (...) {
    }
    try {
        BSTArrayBase_ctor(&CubeMapRenderTargetHandleA_iSize);
    } catch (...) {
    }
    atexit(atexit_CubeMapRenderTargetHandleA);
}
}   // namespace ns_init_CubeMapRenderTargetHandleA

// @f4 0x142af6e20  bsgraphics/BSGraphicsRenderTargetManager.cpp:54
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern BSTArrayHeapAllocator DepthStencilTargetHandleA;
extern BSTArrayBase DepthStencilTargetHandleA_iSize;
extern void atexit_DepthStencilTargetHandleA();
extern "C" int atexit(void (*)());

void init_DepthStencilTargetHandleA()
{
    try {
        BSTArrayHeapAllocator_ctor(&DepthStencilTargetHandleA);
    } catch (...) {
    }
    try {
        BSTArrayBase_ctor(&DepthStencilTargetHandleA_iSize);
    } catch (...) {
    }
    atexit(atexit_DepthStencilTargetHandleA);
}

// @f4 0x142af6e60  bsgraphics/BSGraphicsRenderTargetManager.cpp:52
namespace ns_init_RenderTargetHandleA {
class BSTArrayHeapAllocator;
class BSTArrayBase;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern BSTArrayHeapAllocator RenderTargetHandleA;
extern BSTArrayBase RenderTargetHandleA_iSize;
extern void atexit_RenderTargetHandleA();
extern "C" int atexit(void (*)());

void init_RenderTargetHandleA()
{
    try {
        BSTArrayHeapAllocator_ctor(&RenderTargetHandleA);
    } catch (...) {
    }
    try {
        BSTArrayBase_ctor(&RenderTargetHandleA_iSize);
    } catch (...) {
    }
    atexit(atexit_RenderTargetHandleA);
}
}   // namespace ns_init_RenderTargetHandleA

// @f4 0x142af6ea0  bsgraphics/BSGraphicsRenderTargetManager.cpp:31
namespace ns_init_bForceAllRenderTarget {
// src: placeholder name init_bForceAllRenderTarget (dynamic initializer for 'bForceAllRenderTarget', PC_PDB_2019 0x142af6ea0)

extern SettingT<INISettingCollection> bForceAllRenderTarget;
extern void atexit_bForceAllRenderTarget();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&bForceAllRenderTarget);
    }
};

int init_bForceAllRenderTarget()
{
    reinterpret_cast<SettingInit &>(bForceAllRenderTarget).SettingInit::SettingInit();
    return atexit(atexit_bForceAllRenderTarget);
}
}   // namespace ns_init_bForceAllRenderTarget

// @f4 0x142af6f10  bsgraphics/BSGraphicsRenderTargetManager.cpp:139
namespace ns_init_BSGraphics_gRenderTargetManager {
struct GlobalObject;
extern GlobalObject BSGraphics_gRenderTargetManager;
void BSGraphics_RenderTargetManager_InitializeTargets(GlobalObject* object);
void atexit_BSGraphics_gRenderTargetManager();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSGraphics_gRenderTargetManager()
{
    BSGraphics_RenderTargetManager_InitializeTargets(&BSGraphics_gRenderTargetManager);
    return atexit_atonexit(atexit_BSGraphics_gRenderTargetManager);
}
}   // namespace ns_init_BSGraphics_gRenderTargetManager

// @f4 0x142bff6e0
namespace ns_atexit_CubeMapRenderTargetHandleA {
struct ArrayState
{
    uint32_t count;
};

extern BSTArrayHeapAllocator CubeMapRenderTargetHandleA;
extern ArrayState CubeMapRenderTargetHandleA_iSize;

extern void BSTArray_DestructItems_CubeMapRenderTargetProperties(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count);
extern void BSTArrayBase_dtor(ArrayState* state);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* array);

void atexit_CubeMapRenderTargetHandleA()
{
    try
    {
        if (CubeMapRenderTargetHandleA.data != 0)
        {
            BSTArray_DestructItems_CubeMapRenderTargetProperties(&CubeMapRenderTargetHandleA, 0, CubeMapRenderTargetHandleA_iSize.count);
            CubeMapRenderTargetHandleA.Deallocate();
            CubeMapRenderTargetHandleA_iSize.count = 0;
        }
    }
    catch (...)
    {
    }
    BSTArrayBase_dtor(&CubeMapRenderTargetHandleA_iSize);
    __nop();
    BSTArrayHeapAllocator_dtor(&CubeMapRenderTargetHandleA);
}
}   // namespace ns_atexit_CubeMapRenderTargetHandleA

// @f4 0x142bff740
namespace ns_atexit_DepthStencilTargetHandleA {
void BSTArray_DestructItems_DepthStencilTargetProperties(void* arr, uint32_t itemSize, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* alloc);
extern "C" void* DepthStencilTargetHandleA;
extern "C" uint32_t DepthStencilTargetHandleA_iSize;

struct Dtor {
    ~Dtor() { BSTArrayHeapAllocator_dtor(&DepthStencilTargetHandleA); }
};

void atexit_DepthStencilTargetHandleA() {
    Dtor d;
    if (DepthStencilTargetHandleA) {
        BSTArray_DestructItems_DepthStencilTargetProperties(&DepthStencilTargetHandleA, 0, DepthStencilTargetHandleA_iSize);
        BSTArrayHeapAllocator_Deallocate(&DepthStencilTargetHandleA);
        DepthStencilTargetHandleA_iSize = 0;
    }
    BSTArrayBase_dtor(&DepthStencilTargetHandleA_iSize);
}
}   // namespace ns_atexit_DepthStencilTargetHandleA

// @f4 0x142bff7a0
namespace ns_atexit_RenderTargetHandleA {
struct ArrayState;

struct LocalArrayState
{
    uint32_t count;
};

extern BSTArrayHeapAllocator RenderTargetHandleA;
extern LocalArrayState RenderTargetHandleA_iSize;

extern void BSTArray_DestructItems_RenderTargetProperties(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(ArrayState*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* array);

void atexit_RenderTargetHandleA()
{
    try
    {
        if (RenderTargetHandleA.data != 0)
        {
            BSTArray_DestructItems_RenderTargetProperties(&RenderTargetHandleA, 0, RenderTargetHandleA_iSize.count);
            RenderTargetHandleA.Deallocate();
            RenderTargetHandleA_iSize.count = 0;
        }
    }
    catch (...)
    {
    }
    BSTArrayBase_dtor((ArrayState*)&RenderTargetHandleA_iSize);
    __nop();
    BSTArrayHeapAllocator_dtor(&RenderTargetHandleA);
}
}   // namespace ns_atexit_RenderTargetHandleA

// @f4 0x142bff800
namespace ns_atexit_bForceAllRenderTarget {
// src: placeholder name atexit_bForceAllRenderTarget (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff800)

extern SettingT<INISettingCollection> bForceAllRenderTarget;

void atexit_bForceAllRenderTarget()
{
    bForceAllRenderTarget.~SettingT();
}
}   // namespace ns_atexit_bForceAllRenderTarget

// @f4 0x142bff850
namespace ns_atexit_BSGraphics_gRenderTargetManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSGraphics_gRenderTargetManager()
{
}
}   // namespace ns_atexit_BSGraphics_gRenderTargetManager

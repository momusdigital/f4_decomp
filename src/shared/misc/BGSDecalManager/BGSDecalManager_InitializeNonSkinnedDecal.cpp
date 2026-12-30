#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "shared/ProcessLists.h"

struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *lpCriticalSection);
}

// src: PC_PDB_2019 BSCriticalSection (bscore/bscriticalsection.h:47)
class BSCriticalSection {
public:
    char CriticalSection[40];
    void Lock() { EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(CriticalSection)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION *>(CriticalSection)); }
};

extern BSCriticalSection DecalDataLock;
extern __declspec(thread) unsigned int etMemContextS;

// DirectXMath globals not yet named in f4decomp_symbols.json.
extern const DirectX::XMVECTORI32 DirectX_g_XMMaskX; // DirectX::g_XMMaskX
extern const DirectX::XMVECTORI32 DirectX_g_XMMaskY; // DirectX::g_XMMaskY
extern const DirectX::XMVECTORI32 DirectX_g_XMMaskZ; // DirectX::g_XMMaskZ
extern const DirectX::XMVECTORU32 DirectX_g_XMSelect1110; // DirectX::g_XMSelect1110

// Local DirectXMath wrappers (our names) referencing the unnamed DAT_ masks above.
// Q14: XMMatrixScalingFromVectorLocal uses the XMMATRIX(...) constructor form and
// XMMatrixTranslationFromVectorLocal uses the XMMATRIX M; form so VC2012's c2 symbol
// keys match the original operand sort order in XMMatrixMultiply.
static __forceinline DirectX::XMMATRIX XMMatrixScalingFromVectorLocal(DirectX::FXMVECTOR Scale) {
    using namespace DirectX;
    return XMMATRIX(
        XMVectorAndInt(Scale, DirectX_g_XMMaskX.v),
        XMVectorAndInt(Scale, DirectX_g_XMMaskY.v),
        XMVectorAndInt(Scale, DirectX_g_XMMaskZ.v),
        g_XMIdentityR3.v);
}

static __forceinline DirectX::XMMATRIX XMMatrixTranslationFromVectorLocal(DirectX::FXMVECTOR Offset) {
    using namespace DirectX;
    XMMATRIX M;
    M.r[0] = g_XMIdentityR0.v;
    M.r[1] = g_XMIdentityR1.v;
    M.r[2] = g_XMIdentityR2.v;
    M.r[3] = XMVectorSelect(g_XMIdentityR3.v, Offset, DirectX_g_XMSelect1110.v);
    return M;
}

// Our helper names for aligned SIMD loads/stores of NiPoint4 and NiTransform conversion.
static __forceinline DirectX::XMVECTOR LoadNiPoint4(const NiPoint4 &arPt) {
    return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A *>(arPt.m_pt));
}

static __forceinline void StoreNiPoint4(NiPoint4 &arPt, DirectX::FXMVECTOR av) {
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(arPt.m_pt), av);
}

static __forceinline DirectX::XMMATRIX NiTransformToXMMatrix(const NiTransform &kWorld) {
    using namespace DirectX;
    XMVECTOR vTransScale = LoadNiPoint4(*reinterpret_cast<const NiPoint4 *>(&kWorld.m_Translate.x));
    XMVECTOR vScale = XMVectorSplatW(vTransScale);
    XMVECTOR vTrans = XMVectorOrInt(XMVectorAndInt(vTransScale, g_XMMask3.v), g_XMIdentityR3.v);
    XMVECTOR r0 = XMVectorMultiply(LoadNiPoint4(kWorld.m_Rotate.m_pEntry[0]), vScale);
    XMVECTOR r1 = XMVectorMultiply(LoadNiPoint4(kWorld.m_Rotate.m_pEntry[1]), vScale);
    XMVECTOR r2 = XMVectorMultiply(LoadNiPoint4(kWorld.m_Rotate.m_pEntry[2]), vScale);
    return XMMATRIX(r0, r1, r2, vTrans);
}

// Our name for the TLS memory-context RAII guard (TLS etMemContextS).
// Q14: destructor restores etMemContextS directly while ctor calls GetContext/SetContext
// so c2 symbol keys match the original operand sort order.
struct ScopedMemoryContext {
    unsigned int uiOldContext;
    static unsigned int GetContext() { return etMemContextS; }
    static void SetContext(unsigned int auiContext) { etMemContextS = auiContext; }
    explicit ScopedMemoryContext(unsigned int auiContext) : uiOldContext(GetContext()) {
        SetContext(auiContext);
    }
    ~ScopedMemoryContext() { etMemContextS = uiOldContext; }
};

class NiRTTI;
class NiTexture;
class TESObjectCELL;
class BSMultiBound;
class NiNode;

extern const NiRTTI BSTempEffectScreenSpaceDecal_ms_RTTI;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned int BGSDecalManager_iMaxDecals_uValue_str;
// Our helper names for late-referenced globals.
// Q14: inline getter indirection places these globals after DirectX::g_XMIdentityR0..R2
// in c2's global symbol table, matching the original XMMatrixMultiply operand order.
static inline const NiRTTI *GetScreenSpaceDecalRTTI() { return &BSTempEffectScreenSpaceDecal_ms_RTTI; }
static inline ProcessLists *GetProcessLists() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }
static inline unsigned int GetMaxDecals() { return BGSDecalManager_iMaxDecals_uValue_str; }

namespace BSTextureDB {
struct DBTraits;
}

namespace BSResource {
enum ErrorCode {
    E_NONE = 0,
    E_NOT_EXIST = 1
};
struct EntryBase {
    unsigned int NameID[3];
    volatile unsigned int Ctrl;
    void *pStream;
    EntryBase *pNext;
};
class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase *apEntry);
};
template <class T> class EntryDB;
template <class T, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
} // namespace BSResource

extern void BSResource_EntryQueue_Push_NiTexture(void *self, BSResource::EntryBase *apEntry);

// Our names (TextureEntryQueue, TextureEntryDB) modelling BSResource::EntryDB<BSTextureDB::DBTraits>.
struct TextureEntryQueue {
    size_t lock;
    BSResource::EntryBase *head;
    BSResource::EntryBase **tail;
    void PushEntry(BSResource::EntryBase *apEntry) { BSResource_EntryQueue_Push_NiTexture(this, apEntry); }
};

struct TextureEntryDB {
    char dbCache[0x22700];
    TextureEntryQueue Buckets[64];
    volatile unsigned int uiStep;
    static TextureEntryDB *GetSingleton();
    void ReleaseEntry(BSResource::EntryBase *apEntry) {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
            // Q14: separate += and &= emits `add r8d, 0x3f; and r8d, 0x3f` rather than `dec`.
            unsigned int uiDelay = 63;
            uiDelay += uiStep;
            uiDelay &= 63;
            Buckets[uiDelay].PushEntry(apEntry);
        }
    }
};

extern TextureEntryDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
inline TextureEntryDB *TextureEntryDB::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSTextureDB; }

namespace BSResource {
template <class T, class DB> class RHandleType {
public:
    T *pEntry;
    RHandleType() : pEntry(0) {}
    ~RHandleType() {
        if (pEntry) {
            TextureEntryDB::GetSingleton()->ReleaseEntry(pEntry);
        }
    }
};
typedef RHandleType<TextureEntry, TextureDB> TextureHandle;
} // namespace BSResource

namespace BSTextureDB {
BSResource::ErrorCode Request(const char *apNameText, BSResource::TextureHandle &aResult, bool abAllowSearch,
                              bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority,
                              bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
}

class NiAVObject : public NiObject {
public:
    char pad_0010[0x60];
    NiTransform m_kWorld; // +0x70
    const NiTransform &GetWorldTransform() const { return m_kWorld; }
};

class TESBoundObject {
public:
    virtual ~TESBoundObject();
    char pad_0008[0x60];
};

class BSTextureSet {
public:
    virtual ~BSTextureSet();
    // Our placeholder names (vslot01..vslot40) for earlier virtual slots before +0x148.
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual const char *GetTexturePath(unsigned int auiSlot) const; // +0x148
};

// src: PC_PDB_2019 BGSTextureSet (bgstextureset.h:55)
class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
};

// Our names (AlignedPoint3A, AlignedMatrix3) for 16-byte SIMD wrappers over kit NiPoint3A/NiMatrix3.
// Q14: uses XMLoadFloat4A/XMStoreFloat4A so copies emit 16-byte movaps rather than scalar floats.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A {
    AlignedPoint3A() {}
    AlignedPoint3A(const __m128 &v) { Store(v); }
    AlignedPoint3A(const AlignedPoint3A &pt) { Store(pt.Load()); }
    DirectX::XMVECTOR Load() const {
        return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A *>(&x));
    }
    void Store(DirectX::FXMVECTOR v) {
        DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(&x), v);
    }
    DirectX::XMVECTOR Subtract(const AlignedPoint3A &rhs) const {
        return DirectX::XMVectorSubtract(Load(), rhs.Load());
    }
    AlignedPoint3A &operator=(const __m128 &v) {
        Store(v);
        return *this;
    }
};

struct __declspec(align(16)) AlignedMatrix3 : public NiMatrix3 {
    AlignedMatrix3() {}
    AlignedMatrix3(const NiMatrix3 &m) {
        StoreNiPoint4(m_pEntry[0], LoadNiPoint4(m.m_pEntry[0]));
        StoreNiPoint4(m_pEntry[1], LoadNiPoint4(m.m_pEntry[1]));
        StoreNiPoint4(m_pEntry[2], LoadNiPoint4(m.m_pEntry[2]));
    }
    DirectX::XMMATRIX ToXMMatrix() const {
        using namespace DirectX;
        return XMMATRIX(
            LoadNiPoint4(m_pEntry[0]),
            LoadNiPoint4(m_pEntry[1]),
            LoadNiPoint4(m_pEntry[2]),
            g_XMIdentityR3.v);
    }
    AlignedMatrix3 &operator=(const DirectX::XMMATRIX &xm) {
        StoreNiPoint4(m_pEntry[0], xm.r[0]);
        StoreNiPoint4(m_pEntry[1], xm.r[1]);
        StoreNiPoint4(m_pEntry[2], xm.r[2]);
        return *this;
    }
};

// src: PC_PDB_2019 DECAL_CREATION_DATA
class __declspec(align(16)) DECAL_CREATION_DATA {
public:
    NiMatrix3 kProjection;         // +0x00
    AlignedPoint3A pOrigin;        // +0x30
    AlignedPoint3A pDirection;     // +0x40
    AlignedPoint3A pSurfaceNormal; // +0x50
    unsigned int hObjRefr;         // +0x60
    NiPointer<NiAVObject> spAVObj; // +0x68
    NiNode *pClone;                // +0x70
    BGSTextureSet *pTexSet;        // +0x78
    BGSTextureSet *pTexSet2;       // +0x80
    int iIndex;                    // +0x88
    float fDecalWidth;             // +0x8c
    float fDecalHeight;            // +0x90
    float fDecalDepth;             // +0x94
    TESObjectCELL *pParentCell;    // +0x98
    float fParallaxOcclusionScale; // +0xa0
    NiNode *pSkinnedDecalNode;     // +0xa8
    float fSpecular;               // +0xb0
    float fDecalEpsilon;           // +0xb4
    float fPlacementRadius;        // +0xb8
    float fVertexColor[3];         // +0xbc
    unsigned int iBodyParts;       // +0xc8
    unsigned char cSubTex;         // +0xcc
    bool bPermanent;               // +0xcd
    bool bParallaxOcclusionShadows;// +0xce
    bool bAlphaTesting;            // +0xcf
    bool bAlphaBlending;           // +0xd0
    bool bMultiplicativeBlending;  // +0xd1
    unsigned char ucParallaxOcclusionMaxPasses; // +0xd2
    bool bModelSpace;              // +0xd3
    bool bForceFade;               // +0xd4
    bool bTwoSided;                // +0xd5
    bool bPreprocessed;            // +0xd6
    bool bManualSaveLoad;          // +0xd7
    unsigned int uiSceneGraphIndex;// +0xd8
    float fDecalLifetime;          // +0xdc
    bool bDynamic;                 // +0xe0
    bool bUseGbufferNormal;        // +0xe1
};

namespace BSDeferredDecal {
// src: PC_PDB_2019 BSDeferredDecal::BSDFDecal
class __declspec(align(16)) BSDFDecal : public NiRefObject {
public:
    BSResource::TextureHandle hTextureHandles[10]; // +0x10
    NiPointer<NiAVObject> spDynamicObject;         // +0x60
    BSMultiBound *pMultibound;                     // +0x68
    NiMatrix3 kProjection;                         // +0x70
    AlignedPoint3A kOrigin;                        // +0xa0
    float fDecalWidth;                             // +0xb0
    float fDecalHeight;                            // +0xb4
    float fDecalDepth;                             // +0xb8
    float fParallaxOcclusionScale;                 // +0xbc
    float fAlpha;                                  // +0xc0
    unsigned short uiStencilRef;                   // +0xc4
    unsigned char ucSubTex;                        // +0xc6
    unsigned char maxParralaxOcclusionSteps;       // +0xc7
    bool bMultiplicative;                          // +0xc8
    bool bUseGBufferNormals;                       // +0xc9
    bool bIsFirstInstance;                         // +0xca
    bool bIntersectFrustrum;                       // +0xcb
    bool bParallaxOcclusionShadows;                // +0xcc

    const AlignedPoint3A &GetOrigin() const { return kOrigin; }
    float GetWidth() const { return fDecalWidth; }
    float GetHeight() const { return fDecalHeight; }
    bool QDynamic() const { return uiStencilRef > 0; }
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 16, true); }
    static void operator delete(void *, size_t) {}
    BSDFDecal(const NiPoint3 &arOrigin, const NiMatrix3 &arProj, DECAL_CREATION_DATA &arData,
              BSResource::TextureHandle *const apHandles, unsigned short ausStencilRef);
};
} // namespace BSDeferredDecal

class BSTempEffect : public NiObject {
public:
    float fLifetime;        // +0x10
    TESObjectCELL *pCell;   // +0x18
    float fAge;             // +0x20
    bool bInitialized;      // +0x24
    unsigned int uiEffectID;// +0x28
    unsigned int GetEffectID() const { return uiEffectID; }
};

namespace {
// src: PC_PDB_2019 `anonymous namespace'::BSTempEffectScreenSpaceDecal
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
    bool bPermanent;                                  // +0x30
    NiPointer<BSDeferredDecal::BSDFDecal> spDecal;    // +0x38

    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *, size_t) {}
    BSTempEffectScreenSpaceDecal(BSDeferredDecal::BSDFDecal *apDecal, const DECAL_CREATION_DATA &arData);
    bool IsValidDecal() const { return spDecal != 0; }
    const AlignedPoint3A &GetOrigin() const { return spDecal->GetOrigin(); }
    float GetWidth() const { return spDecal->GetWidth(); }
    float GetHeight() const { return spDecal->GetHeight(); }
    bool QDynamic() const { return IsValidDecal() && spDecal->QDynamic(); }
    unsigned short QStencilRef() const { return spDecal->uiStencilRef; }
};
} // namespace

extern void ProcessLists_AddTempEffect(ProcessLists *self, BSTempEffect *apTempEffect);
extern unsigned int BSTArray_Add_BSTempEffect(void *self, BSTempEffectScreenSpaceDecal *apEffect);

// Our names (DecalIterator, DecalArray) for BSTArray iteration/SetAllocSize wrappers.
// Q14: 1-pointer iterator struct paired with raw end pointer matches the Spot-1 loop codegen.
template <class T> class DecalIterator {
public:
    T *pCurrent;
    DecalIterator(T *apCurrent) : pCurrent(apCurrent) {}
    T &operator*() const { return *pCurrent; }
    DecalIterator &operator++() {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const T *other) const { return pCurrent != other; }
};

template <class T> class DecalArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    bool QEmpty() const { return this->size == 0; }
    T *GetBuffer() { return static_cast<T *>(this->data); }
    DecalIterator<T> begin() {
        T *p = 0;
        if (!QEmpty())
            p = GetBuffer();
        return DecalIterator<T>(p);
    }
    T *end() {
        if (QEmpty())
            return 0;
        return GetBuffer() + this->size;
    }
    T &operator[](unsigned int idx) { return static_cast<T *>(this->data)[idx]; }
    __forceinline void SetAllocSize(unsigned int auiNewAllocSize) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        BSTArrayBase::SetAllocSize(kFunctor, this->capacity, auiNewAllocSize, sizeof(T));
    }
};

// src: PC_PDB_2019 BGSDecalManager
class BGSDecalManager {
public:
    char pad_0000[0x21b8];
    DecalArray<NiPointer<BSTempEffect> > kDecalA;          // +0x21b8
    unsigned int uiNextDecalWriteIdx;                      // +0x21d0
    DecalArray<NiPointer<BSTempEffect> > kPermanentDecalA; // +0x21d8
    unsigned int uiDynamicObjects[63];                     // +0x21f0

    unsigned int InitializeNonSkinnedDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd);

private:
    void UpdateDecalLighting(NiAVObject &arAVObject, unsigned short &arStencilRef);
};

// Our helper name.
static __forceinline float MaxFloat(float a, float b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x140180a80
unsigned int BGSDecalManager::InitializeNonSkinnedDecal(DECAL_CREATION_DATA &arDecalData, bool abForceAdd) {
    BSAutoLock<BSCriticalSection> kLock(DecalDataLock);
    unsigned int uiResult = 0xffffffffu;

    if (!abForceAdd && arDecalData.fPlacementRadius > 0.0f) {
        DecalIterator<NiPointer<BSTempEffect> > it = kDecalA.begin();
        for (NiPointer<BSTempEffect> *end = kDecalA.end(); it != end; ++it) {
            BSTempEffectScreenSpaceDecal *pScreenDecal =
                static_cast<BSTempEffectScreenSpaceDecal *>(static_cast<BSTempEffect *>(*it));
            if (pScreenDecal->IsValidDecal() && (pScreenDecal->QStencilRef() > 0) == arDecalData.bDynamic) {
                AlignedPoint3A kOrigin(pScreenDecal->GetOrigin());
                float fOtherSize = MaxFloat(pScreenDecal->GetWidth(), pScreenDecal->GetHeight());
                DirectX::XMVECTOR vDiff = arDecalData.pOrigin.Subtract(kOrigin);
                AlignedPoint3A kSq(DirectX::XMVectorMultiply(vDiff, vDiff));
                // Q14: copy kSq into kSq2 to match the game's extra movaps store before scalar x+y+z sum.
                AlignedPoint3A kSq2(kSq);
                float fNewSize = MaxFloat(arDecalData.fDecalWidth, arDecalData.fDecalHeight);
                float fCombined = fNewSize + fOtherSize;
                float fThreshold = (fCombined * fCombined) / arDecalData.fPlacementRadius;
                float fDistSq = (kSq2.x + kSq2.y) + kSq2.z;
                if (fDistSq <= fThreshold) {
                    return uiResult;
                }
            }
        }
    }

    {
        ScopedMemoryContext kMemContext(0x21);
        BSResource::TextureHandle htexturehandles[10];

        BSResource::ErrorCode eDiffuse = BSTextureDB::Request(
            arDecalData.pTexSet->GetTexturePath(0), htexturehandles[0], true, false, 0, 0, false, true, true);
        BSResource::ErrorCode eNormal = BSTextureDB::Request(
            arDecalData.pTexSet->GetTexturePath(1), htexturehandles[1], true, false, 0, 0, false, false, true);
        BSTextureDB::Request(arDecalData.pTexSet->GetTexturePath(7), htexturehandles[7], true, false, 0, 0,
                             false, false, true);
        BSTextureDB::Request(arDecalData.pTexSet->GetTexturePath(3), htexturehandles[3], true, false, 0, 0,
                             false, false, true);
        BSTextureDB::Request(arDecalData.pTexSet->GetTexturePath(4), htexturehandles[4], true, false, 0, 0,
                             false, false, true);

        if (eDiffuse != BSResource::E_NOT_EXIST && eNormal != BSResource::E_NOT_EXIST) {
            unsigned short uistencilref = 0;
            AlignedMatrix3 kdecalproj(arDecalData.kProjection);
            AlignedPoint3A kdecalorigin(arDecalData.pOrigin);

            if (arDecalData.bDynamic && arDecalData.spAVObj) {
                using namespace DirectX;
                XMVECTOR vdeterminantScratch;
                XMMATRIX xminvobjxform = XMMatrixInverse(
                    &vdeterminantScratch, NiTransformToXMMatrix(arDecalData.spAVObj->GetWorldTransform()));

                XMMATRIX xmrotmat = kdecalproj.ToXMMatrix();

                XMMATRIX xmdecalxform = XMMatrixMultiply(
                    XMMatrixMultiply(
                        XMMatrixMultiply(XMMatrixIdentity(),
                                         XMMatrixScalingFromVectorLocal(XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f))),
                        XMMatrixRotationQuaternion(XMQuaternionRotationMatrix(xmrotmat))),
                    XMMatrixTranslationFromVectorLocal(kdecalorigin.Load()));
                xmdecalxform = XMMatrixMultiply(xmdecalxform, xminvobjxform);

                XMVECTOR out_scale;
                XMVECTOR out_rot;
                XMVECTOR out_trans;
                XMMatrixDecompose(&out_scale, &out_rot, &out_trans, xmdecalxform);

                // Q14: materializing kLocalRot before assigning kdecalproj matches VC2012's stack-spill layout.
                XMMATRIX kLocalRot = XMMatrixRotationQuaternion(out_rot);
                kdecalproj = kLocalRot;
                kdecalorigin = out_trans;
                UpdateDecalLighting(*arDecalData.spAVObj, uistencilref);
            }

            BSDeferredDecal::BSDFDecal *pDecal =
                new BSDeferredDecal::BSDFDecal(kdecalorigin, kdecalproj, arDecalData, htexturehandles, uistencilref);
            // Q14: direct field writes/checks below (bMultiplicative, capacity, size, GetRTTI) avoid extra
            // inline frame symbols so c2 symbol keys match the original XMMatrixMultiply operand order.
            pDecal->bMultiplicative = arDecalData.bMultiplicativeBlending;

            BSTempEffectScreenSpaceDecal *pEffect = new BSTempEffectScreenSpaceDecal(pDecal, arDecalData);
            if (arDecalData.bPermanent) {
                BSTArray_Add_BSTempEffect(&kPermanentDecalA, pEffect);
            } else if (arDecalData.bForceFade) {
                ProcessLists_AddTempEffect(GetProcessLists(), pEffect);
            } else {
                unsigned int uiMaxDecals = GetMaxDecals();
                if (kDecalA.capacity < uiMaxDecals) {
                    kDecalA.SetAllocSize(uiMaxDecals);
                }
                if (kDecalA.size < uiMaxDecals || kDecalA.size <= uiNextDecalWriteIdx) {
                    BSTArray_Add_BSTempEffect(&kDecalA, pEffect);
                } else {
                    BSTempEffect *pOldEffect = kDecalA[uiNextDecalWriteIdx];
                    if (pOldEffect && pOldEffect->GetRTTI() == GetScreenSpaceDecalRTTI()) {
                        BSTempEffectScreenSpaceDecal *pOldScreenDecal =
                            static_cast<BSTempEffectScreenSpaceDecal *>(pOldEffect);
                        unsigned short usRef = pOldScreenDecal->QStencilRef();
                        if (pOldScreenDecal->QDynamic() && usRef > 1) {
                            unsigned int uiIdx = (static_cast<unsigned int>(usRef) >> 1) - 1u;
                            --uiDynamicObjects[uiIdx];
                        }
                    }
                    ProcessLists_AddTempEffect(GetProcessLists(), pOldEffect);
                    kDecalA[uiNextDecalWriteIdx] = NiPointer<BSTempEffect>(pEffect);
                    ++uiNextDecalWriteIdx;
                    if (uiNextDecalWriteIdx >= uiMaxDecals) {
                        uiNextDecalWriteIdx = 0;
                    }
                }
            }
            uiResult = pEffect->GetEffectID();
        }
    }

    return uiResult;
}

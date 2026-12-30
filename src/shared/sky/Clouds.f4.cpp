// Functions of shared/sky/Clouds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include <stddef.h>
#include "NiRefObject.h"
#include <stdlib.h>
#include <new>
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/NiColorA.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "BSNonReentrantSpinLock.h"
#include "NiAVObject.h"
#include "types/BSGeometry.h"
#include "types/NiNode.h"
#include "types/SkyObject.h"
#include "types/BSEffectShaderData.h"
#include "types/BSFadeNode.h"

// @f4 0x1406459c0  shared/sky/Clouds.cpp:41
namespace ns_Clouds_ctor {



class NiTexture : public NiRefObject
{
};

class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}

    float r;
    float g;
    float b;
};

namespace BSResource
{
    // Stand-in for the texture-database handle type (one entry pointer).
    class TextureHandle
    {
    public:
        TextureHandle() : pEntry(0) {}

        void* pEntry;
    };
}


class SkyObject
{
public:
    SkyObject();
    virtual ~SkyObject();

    NiPointer<NiNode>* pRootStandIn;  // +0x08
};

class Clouds : public SkyObject
{
public:
    Clouds();
    virtual ~Clouds();

    void ClearTransTextures();

    NiPointer<BSGeometry> spClouds[32];                 // +0x010
    BSResource::TextureHandle hTransTexture[32];        // +0x110
    NiPointer<NiTexture> spTransTexture[32];            // +0x210
    NiColor pColors[32];                                // +0x310
    float fAlpha[32];                                   // +0x490
    uint16_t usNumLayers;                               // +0x510
    bool bForceUpdate;                                  // +0x512
};

// src: PC_PDB_2019 0x1406459c0
Clouds::Clouds()
{
    usNumLayers = 0;
    ClearTransTextures();
    for (int i = 0; i < 32; ++i)
        spClouds[i] = 0;
    bForceUpdate = false;
}
}   // namespace ns_Clouds_ctor

// @f4 0x140645b10  shared/sky/Clouds.cpp:50
namespace ns_Clouds_dtor {
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push_NiTexture(void *self, void *apEntry);

template<class T> class NiPointer;
class NiTexture;
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
    template<class T, class Args> class Entry;
    template<class Traits> class EntryDB {
    public:
        struct ReleaseQueue { size_t lock; void* head; void** tail; };
        struct EntryBucketQueue {
            ReleaseQueue buckets[64];
            volatile unsigned step;
            template<class T> void enqueue(T* entry, unsigned bucket) {
                BSResource_EntryQueue_Push_NiTexture(&buckets[bucket % 64], entry);
            }
            template<class T> void release(T* entry) { enqueue(entry, step + 63); }
        };
        unsigned char state[0x22700];
        EntryBucketQueue releaseQueue;
    };
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType {
    public:
        T* entry;
        ~RHandleType();
    };
}
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
extern TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template<> inline TextureHandle::~RHandleType() {
    if (entry) {
        TextureDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureEntry* released = entry;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
            db->releaseQueue.release(released);
    }
}

class NiTexture : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void reset() {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            old->DecRefCount();
        }
    }
};
class Clouds : public SkyObject {
    NiPointer<BSGeometry> spClouds[32];
    TextureHandle hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
    bool bForceUpdate;
public:
    virtual ~Clouds();
};
extern void Clouds_RemoveTextures(Clouds *self);
extern void Clouds_ClearTransTextures(Clouds *self);

// src: PC_PDB_2019 0x140645b10
Clouds::~Clouds()
{
    Clouds_RemoveTextures(this);
    Clouds_ClearTransTextures(this);
    for (unsigned i = 0; i < 32; ++i)
        spClouds[i].reset();
}
}   // namespace ns_Clouds_dtor

// @f4 0x140646520  shared/sky/Clouds.cpp:253
namespace ns_Clouds_RemoveTextures {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const char*);
    BSFixedString& operator=(const BSFixedString&);
};
class NiTexture : public NiRefObject {};
class BSSkyShaderProperty {
public:
    NiPointer<NiTexture>& CloudTexture() { return *reinterpret_cast<NiPointer<NiTexture>*>(this + 0x80); }
    BSFixedString& TextureName() { return *reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(this) + 0x98); }
};
class BSGeometry {
public:
    BSSkyShaderProperty* SkyProperty() const { return *reinterpret_cast<BSSkyShaderProperty* const*>(reinterpret_cast<const char*>(this) + 0x138); }
};
class Clouds : public SkyObject {
    NiPointer<BSGeometry> spClouds[32];
    class TextureEntry* hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
    bool bForceUpdate;
public:
    void RemoveTextures();
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x140646520
void Clouds::RemoveTextures()
{
    for (int layer = 0; layer < usNumLayers; ++layer) {
        BSGeometry* geometry = spClouds[layer];
        if (!geometry)
            continue;
        BSSkyShaderProperty* property = geometry->SkyProperty();
        property->CloudTexture() = nullptr;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        property->TextureName() = BSFixedString_QEmptyString_empty;
    }
}
}   // namespace ns_Clouds_RemoveTextures

// @f4 0x140646710  shared/sky/Clouds.cpp:268
namespace ns_Clouds_SetBaseTexturesFromWeather {
class NiTexture : public NiRefObject {};
class NiNode;
class NiCollisionObject;
class BSShaderMaterial;
class BSGeometry;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        T* p = m_pObject;
        if (p) p->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer) {
        T* pold = m_pObject;
        if (pold != arPointer.m_pObject) {
            if (arPointer.m_pObject) arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pold) pold->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject) {
        T* pold = m_pObject;
        if (pold != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pold) pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};


template <class T, unsigned int N, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMax(0) {}
    bool Set(const char* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const char* apString);
    const char* QString() const { return pString ? pString : ""; }

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMax;
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abLoadNow, NiPointer<NiTexture>& arspTexture, bool abNormalMap,
                           bool abCubeMap, bool abErrorIfMissing);
};








class NiProperty : public NiObjectNET {};

class NiShadeProperty : public NiProperty {};


class BSRenderPass;
class BSShaderProperty : public NiShadeProperty {
public:
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    BSRenderPass* kRenderPassList;
    BSRenderPass* kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    uint32_t uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
    uint32_t uiAlign;
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    NiColorA VertexColor;
    NiPointer<NiTexture> spTexture[3];
    BSFixedString TextureFilename;
    float fBlendValue;
    uint16_t usCloudLayer;
    bool bFadeSecondTexture;
    int SkyObjectType;
};


class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class TESTexture {
public:
    virtual void vfunc_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void GetMaxAllowedSize();
    virtual void GetAsNormalFile();
    virtual const char* GetDefaultPath() const;

    BSFixedString strTextureName;
};

class TESTexture1024 : public TESTexture {};

class TESWeather : public TESForm {
public:
    int32_t eContext;
    TESTexture1024 cloudTexture[32];
    uint8_t ucCloudLayerSpeedY[32];
    uint8_t ucCloudLayerSpeedX[32];
    uint32_t uiCloudColorData[32][8];
    float fCloudAlpha[32][8];
    uint32_t uiCloudLayerDisabledBits;
};

extern NiTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;

class SkyObject {
public:
    virtual ~SkyObject();
    NiPointer<NiNode> spRoot;
};

class Clouds : public SkyObject {
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);

    NiPointer<BSGeometry> spClouds[32];
    void* hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    uint16_t usNumLayers;
    bool bForceUpdate;
};

// src: PC_PDB_2019 0x140646710
void Clouds::SetBaseTexturesFromWeather(const TESWeather& arWeather) {
    for (int i = 0; i < usNumLayers; ++i) {
        BSSkyShaderProperty* pproperty = static_cast<BSSkyShaderProperty*>(spClouds[i].m_pObject->spProperties[1].m_pObject);
        if (!(arWeather.uiCloudLayerDisabledBits & (1 << i))) {
            BSStringT<char, 260, FixedLengthMemoryManagementPol> strfilename;
            const TESTexture* ptexture = &arWeather.cloudTexture[i];
            if (ptexture && ptexture->strTextureName.QLength()) {
                strfilename.Set(ptexture->GetDefaultPath(), 0);
                strfilename += ptexture->strTextureName.QString();
                NiPointer<NiTexture> spTex;
                BSShaderManager::GetTexture(strfilename.QString(), true, spTex, false, true, false);
                if (spTex) {
                    pproperty->spTexture[0] = spTex.m_pObject;
                    pproperty->TextureFilename = BSFixedString(strfilename.QString());
                    pproperty->fBlendValue = 0.0f;
                }
            }
            spClouds[i].m_pObject->SetAppCulled(false);
        } else {
            pproperty->spTexture[0] = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
            spClouds[i].m_pObject->SetAppCulled(true);
        }
    }
}
}   // namespace ns_Clouds_SetBaseTexturesFromWeather

// @f4 0x1429da2a0  shared/sky/Clouds.cpp:35
namespace ns_init_fWeatherCloudSpeedMax {
// src: PC_PDB_2019 0x1429da2a0: fWeatherCloudSpeedMax. One definition, two functions: its dynamic initializer 0x1429da2a0 and its atexit
// destructor 0x142b70910.
SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);
}   // namespace ns_init_fWeatherCloudSpeedMax

// @f4 0x142b70910
// src: PC_PDB_2019 0x1429da2a0: fWeatherCloudSpeedMax. One definition, two functions: its dynamic initializer 0x1429da2a0 and its atexit
// destructor 0x142b70910.
SettingT<GameSettingCollection> fWeatherCloudSpeedMax("fWeatherCloudSpeedMax", 0.1f);

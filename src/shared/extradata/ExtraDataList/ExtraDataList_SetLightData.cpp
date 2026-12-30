// src: PC_PDB_2019 0x1400884b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots, the lock policy)
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/BSAutoLockWriteLockPolicy.h"

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_LIGHT_DATA = 0x91
};

// ExtraLightDataStruct's static default values (src: PDB 1.10.155: fDefaultFOV, fDefaultFade, fDefaultEndDistanceCap,
// fDefaultShadowDepthBias, fDefaultSpotNearClip, fDefaultVolumetricLightIntensity), read through their placeholders
// since the shared map does not name them
extern float ExtraLightDataStruct_fDefaultFOV;
extern float ExtraLightDataStruct_fDefaultFade;
extern float ExtraLightDataStruct_fDefaultEndDistanceCap;
extern float ExtraLightDataStruct_fDefaultShadowDepthBias;
extern float ExtraLightDataStruct_fDefaultSpotNearClip;
extern float ExtraLightDataStruct_fDefaultVolumetricLightIntensity;

// src: PDB 1.10.155 (members, the default constructor and IsDefault; the size, 0x18)
struct ExtraLightDataStruct
{
    ExtraLightDataStruct()
        : fFOV(ExtraLightDataStruct_fDefaultFOV), fFade(ExtraLightDataStruct_fDefaultFade), fEndDistanceCap(ExtraLightDataStruct_fDefaultEndDistanceCap),
          fShadowDepthBias(ExtraLightDataStruct_fDefaultShadowDepthBias), fSpotNearClip(ExtraLightDataStruct_fDefaultSpotNearClip), fVolumetricLightIntensity(ExtraLightDataStruct_fDefaultVolumetricLightIntensity)
    {
    }

    bool IsDefault() const
    {
        return fFOV == ExtraLightDataStruct_fDefaultFOV && fFade == ExtraLightDataStruct_fDefaultFade && fEndDistanceCap == ExtraLightDataStruct_fDefaultEndDistanceCap &&
               fShadowDepthBias == ExtraLightDataStruct_fDefaultShadowDepthBias && fSpotNearClip == ExtraLightDataStruct_fDefaultSpotNearClip &&
               fVolumetricLightIntensity == ExtraLightDataStruct_fDefaultVolumetricLightIntensity;
    }

    float fFOV;
    float fFade;
    float fEndDistanceCap;
    float fShadowDepthBias;
    float fSpotNearClip;
    float fVolumetricLightIntensity;
};



// src: PDB 1.10.155 (members, the constructor from a type, the destructor, the virtual slots; the size, 0x18)
class BSExtraData
{
public:
    BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    virtual bool CompareForUI(const BSExtraData* apCompare) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (members, the default constructor, IsDefault, CompareImpl; the size, 0x30)
class ExtraLightData : public BSExtraData
{
public:
    ExtraLightData() : BSExtraData(EXTRA_LIGHT_DATA) {}
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    bool IsDefault() const { return Data.IsDefault(); }

    ExtraLightDataStruct Data;
};

// src: PDB 1.10.155 (members, RemoveExtra, UnlinkExtra and their parameters; the size, 0x18). RemoveExtra as the game's
// own copy shows it (0x140080480): the data's type is unlinked from the list, and the unlinked data deleted on request.
class BaseExtraList
{
public:
    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        if (apExtra)
        {
            BSExtraData* pRemoved = UnlinkExtra(apExtra->cEtype);
            if (pRemoved && abDelete)
                delete pRemoved;
        }
    }

    BSExtraData* UnlinkExtra(unsigned char aeType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, methods and their parameters; the
// size, 0x28). RemoveExtra as the game's own copy shows it (0x140046150): the list's lock held for writing around the
// base list's removal.
class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);

    void RemoveExtra(BSExtraData* apExtra, bool abDelete)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
        ExtraData.RemoveExtra(apExtra, abDelete);
    }

    void SetLightData(const ExtraLightDataStruct& arLightData);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Sets the reference's light data (in the game's extra data memory context): default data needs no extra data and
// removes it; any other is copied into the light data, made and added first if the list has none, and the light data
// is removed again if what it holds is the default. The memory context's other arguments do not reach the code:
// written false, __FILE__ and __LINE__.
void ExtraDataList::SetLightData(const ExtraLightDataStruct& arLightData)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (!arLightData.IsDefault())
    {
        ExtraLightData* pLightData = static_cast<ExtraLightData*>(GetExtraData(EXTRA_LIGHT_DATA));
        if (!pLightData)
        {
            pLightData = new ExtraLightData();
            AddExtra(pLightData);
        }
        pLightData->Data = arLightData;
        if (pLightData->IsDefault())
            RemoveExtra(pLightData, true);
    }
    else
    {
        RemoveExtra(EXTRA_LIGHT_DATA);
    }
}

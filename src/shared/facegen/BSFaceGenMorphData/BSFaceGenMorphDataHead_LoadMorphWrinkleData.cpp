#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "enums/ENUM_LOD_MULT.h"

class ScrapHeap {
public:
    void* Allocate(size_t bytes, size_t alignment);
    void Deallocate(void* ptr);
};


namespace CompactingStore {
class Accessor {
public:
    Accessor();
    ~Accessor();
private:
    uint8_t unknown000[0x10];
};
}

struct FffTriDiffMorphS;
struct FffTriFileDataS {
    uint8_t unknown000[0x10];
    uint32_t diffMorphCount;
    uint8_t unknown020[0x34];
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& access, uint32_t index) const;
};

class BSFixedString {
public:
    const char* pData;
    const char* QString() const;
};

struct FffTriDiffMorphS {
    BSFixedString name;
    uint8_t unknown008[0x20];
    float fScale;
    uint32_t uiVertCount;
    uint32_t uiDestVertCount;
    uint32_t uiRunCount;
};

template<unsigned N> class BSStaticStringT {
public:
    char buffer[N];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

namespace BSResource {
struct ID {
    uint32_t dir, file, extension;
private:
    static void GenerateFromPath(ID&, const char* __restrict path);
public:
    explicit ID(const char* path) : dir(0), file(0), extension(0) { GenerateFromPath(*this, path); }
};
class IEntryDB {
public:
    bool ExistsIn(const ID&) const;
};
}


class BSGeometry;
class NiNode;


// src: PC_PDB_2019 NiAVObject (only the virtual slots this function calls)
class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
};


// src: PC_PDB_2019 NiNode (m_kChildren at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned char GetRTTI[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSResource { enum ErrorCode { RC_OK = 0 }; }

namespace BSModelDB
{
struct DBTraits
{
    // src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType (12 bytes)
    struct ArgsType
    {
        int eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
BSResource::ErrorCode Demand(const char* apPath, NiPointer<NiNode>& arModel, const DBTraits::ArgsType& arArgs);
}

namespace BSVisit { enum BSVisitControl { Continue, Stop }; }
struct ExtractWrinkleDataFunctor {
    float* pfWeights;
    uint32_t& uiRLE;
    uint32_t& uiLastNonZero;
    uint32_t uiMaxWeights;
    uint32_t uiCurrWeights;
    ExtractWrinkleDataFunctor(float* weights, uint32_t& rle, uint32_t& last, uint32_t maxWeights)
        : pfWeights(weights), uiRLE(rle), uiLastNonZero(last), uiMaxWeights(maxWeights), uiCurrWeights(0) {}
    BSVisit::BSVisitControl operator()(BSGeometry*);
};
namespace BSVisit {
// src: PC_PDB_2019 BSVisit::TraverseScenegraphGeometries
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, Visitor& arVisitor)
{
    BSVisitControl eControl = Continue;
    if (apObject)
    {
        BSGeometry* pGeometry = apObject->IsGeometry();
        if (pGeometry)
            return arVisitor(pGeometry);
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            const unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                if (eControl == Stop)
                    break;
                eControl = TraverseScenegraphGeometries(pNode->m_kChildren.m_pBase[i], arVisitor);
            }
        }
    }
    return eControl;
}
}

struct WrinkleWeight {
    uint32_t value;
    static void* operator new[](size_t size);
};

struct WrinkleWeightData {
    uint32_t start;
    uint32_t count;
    WrinkleWeight* array;
    WrinkleWeightData() : start(0), count(0), array(0) {}
    static void* operator new(size_t size);
};

struct MorphNameEntry {
    const char* name;
    uint64_t unknown008;
};

class BSFaceGenMorphDataHead {
public:
    void LoadMorphWrinkleData(const char* apPath, const char* apWrinkleMapPath);
    uint8_t unknown000[0x10];
    FffTriFileDataS* triFileData;
    unsigned char MorphMapping[108];
    uint8_t unknown132[4];
    WrinkleWeightData** pWrinkleWeightData;
    uint8_t unknown144[0x18];
};

extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // the entry database singleton pointer
extern const char str_empty;              // the empty fallback directory string
extern MorphNameEntry BSFaceGenMorphData_Morphs[0x36];    // the morph name table

inline void* WrinkleWeight::operator new[](size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
}
inline void* WrinkleWeightData::operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
}
namespace FilePathUtilities {
bool SplitPath(const char* path, BSStaticStringT<260>& outDir, BSStaticStringT<260>& outName);
}
bool BSstrempty(const char* str);
int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

// src: PC_PDB_2019 0x140683730
void BSFaceGenMorphDataHead::LoadMorphWrinkleData(const char* apPath, const char* apWrinkleMapPath)
{
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    uint32_t totalMorphs = triFileData->diffMorphCount;

    CompactingStore::Accessor access;
    uint32_t destVertCount = triFileData->GetDiffMorph(access, 0)->uiDestVertCount;

    pWrinkleWeightData = (WrinkleWeightData**)MemoryManager::Instance().Allocate(0x1b0, 0, false);

    for (uint32_t i = 0; i < 0x36; ++i)
        pWrinkleWeightData[i] = 0;

    uint32_t morphIndex = 0;
    for (; morphIndex < totalMorphs; ++morphIndex)
    {
        WrinkleWeightData* result = 0;
        const FffTriDiffMorphS* diff = triFileData->GetDiffMorph(access, morphIndex);

        BSStaticStringT<260> strDir, strFile;
        FilePathUtilities::SplitPath(apPath, strDir, strFile);

        char strWrinkleFilename[0x1000];
        if (BSstrempty(apWrinkleMapPath)) {
            BSsprintf(strWrinkleFilename, 0x1000, "%s/Morphs/%s.nif", strDir.pString ? strDir.pString : &str_empty, diff->name.QString());
        } else {
            BSsprintf(strWrinkleFilename, 0x1000, "%s/%s.nif", apWrinkleMapPath, diff->name.QString());
        }

        BSResource::ID id(strWrinkleFilename);

        if (BSTSingletonSDMBase_pinstanceS_BSModelDB->ExistsIn(id)) {
            NiPointer<NiNode> pn;
            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = LOD_MULT_NONE;
            args.uiLoadLevel = 3;
            args.bPrepareAfterLoad = false;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = false;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;

            BSModelDB::Demand(strWrinkleFilename, pn, args);
            uint32_t* childBuffer = (uint32_t*)heap->Allocate((size_t)destVertCount * sizeof(uint32_t), 8);

            uint32_t uirle = 0;
            uint32_t uilast = 0;
            ExtractWrinkleDataFunctor processExtractWrinkleData((float*)childBuffer, uirle, uilast, destVertCount);

            BSVisit::TraverseScenegraphGeometries(pn, processExtractWrinkleData);

            uint32_t writeCount = uirle ? (uilast - uirle + 1) : uilast;
            if (uilast) {
                result = new WrinkleWeightData;
                result->start = uirle;
                result->count = writeCount;
                result->array = new WrinkleWeight[writeCount];
                size_t bytes = sizeof(WrinkleWeight) * writeCount;
                memcpy_s(result->array, bytes, childBuffer + uirle, bytes);
            }

            heap->Deallocate(childBuffer);


        }
        uint8_t found = 0xff;
        for (uint8_t k = 0; k < 0x36 && found == 0xff; ++k)
            if (BSFaceGenMorphData_Morphs[k].name == diff->name.pData) found = k;
        if (found != 0xff)
            pWrinkleWeightData[found] = result;
    }

}

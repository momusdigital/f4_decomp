// Functions of Umbra/StartCellFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142916830
namespace Umbra
{
    class KDTree
    {
    public:
        static int getLUTSize(int aiCount);
    };
}

struct UmbraTomeContext
{
    void* pTome;
    uint64_t ulField08;
    uint64_t ulField10;
    uint64_t ulField18;
    uint64_t ulField20;
    uint64_t ulField28;
    uint32_t uiField30;
    uint32_t uiErrorCode;
};

struct UmbraQueryScratch
{
    UmbraTomeContext* pContext;
    uint64_t ulTraversalBuffer[399];
    uint8_t ucWorkBuffer[0xffe];
};

struct UmbraQueryRunner
{
    UmbraQueryScratch* pScratch;
    uint64_t ulField08;
    int32_t iMode;

    bool QueryKDTree(uint32_t auiCellIndex, uint32_t auiObjectIndex);
};

struct UmbraKDTreeData
{
    uint64_t ulField00;
    uint64_t ulField08;
    uint64_t ulField10;
    uint32_t uiNodeBits;
    uint32_t uiEntryCount;
    uint64_t ulField20;
    uint64_t ulField28;
    uint64_t ulField30;
    uint32_t uiValid;
};

struct UmbraCellInfo
{
    int32_t iCellId;
    int32_t iField04;
    void* pField08;
    void* pRangeFirst;
    void* pRangeSecond;
    uint64_t ulField20;
    uint64_t ulField28;
    UmbraKDTreeData* pTree;
    UmbraKDTreeData* pTreeExtra;
    uint64_t ulField40;
    uint64_t ulField48;

    UmbraCellInfo()
        : iCellId(-1)
        , pRangeFirst(0)
        , pRangeSecond(0)
        , pTree(0)
        , pTreeExtra(0)
        , pField08(0)
    {
    }
};

struct UmbraQueryTarget
{
    uint32_t uiObjectIndex;
    uint32_t uiCellIndex;
};

void Umbra_QueryContext_mapTile_MappedTile(void* apTome, UmbraCellInfo* apCellInfo, uint32_t auiCellIndex);
bool Umbra_StartCellFinder_findStartCellsForObject(UmbraQueryRunner* apRunner, UmbraQueryTarget akTarget, UmbraCellInfo* apCellInfo);
bool Umbra_StartCellFinder_findStartCells(UmbraQueryRunner* apRunner, UmbraQueryTarget akTarget, UmbraKDTreeData* apTree);

struct UmbraErrorGuard
{
    UmbraQueryRunner* pRunner;
    bool bDisarmed;

    explicit UmbraErrorGuard(UmbraQueryRunner* apRunner)
        : pRunner(apRunner)
        , bDisarmed(false)
    {
    }

    ~UmbraErrorGuard()
    {
        if (!bDisarmed)
            pRunner->pScratch->pContext->uiErrorCode = 7;
    }
};

// src: reasoned (Umbra KD-tree query dispatch)
bool UmbraQueryRunner::QueryKDTree(uint32_t auiCellIndex, uint32_t auiObjectIndex)
{
    UmbraQueryTarget kTarget;
    kTarget.uiObjectIndex = auiObjectIndex;
    kTarget.uiCellIndex = auiCellIndex;

    UmbraCellInfo kCellInfo;
    Umbra_QueryContext_mapTile_MappedTile(pScratch->pContext, &kCellInfo, auiCellIndex);

    UmbraErrorGuard kErrorGuard(this);
    UmbraKDTreeData* pTree = kCellInfo.pTree;
    if (pTree != 0 && pTree->uiValid != 0)
    {
        Umbra::KDTree::getLUTSize(static_cast<int>(pTree->uiNodeBits >> 5));
        if (pTree->uiEntryCount != 0)
        {
            memset(pScratch->ucWorkBuffer, 0, 0xffe);
            kErrorGuard.bDisarmed = true;
            if (iMode != -1)
                return Umbra_StartCellFinder_findStartCellsForObject(this, kTarget, &kCellInfo);
            return Umbra_StartCellFinder_findStartCells(this, kTarget, pTree);
        }
    }

    return false;
}

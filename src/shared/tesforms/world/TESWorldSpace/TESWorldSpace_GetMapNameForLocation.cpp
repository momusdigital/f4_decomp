#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "types/TESRegionData.h"
#include "types/TESRegionPoint.h"
#include "types/TESRegionPointList.h"

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString() throw();
    BGSLocalizedString(const char* apString) throw();
    ~BGSLocalizedString();
    void SetString(const char* apString);
    unsigned int QLength() const;

    static const BGSLocalizedString& QEmptyString() {
        static BGSLocalizedString empty("");
        return empty;
    }
};

enum REGION_DATA_ID {
    RDT_MAP = 4
};


class TESRegionDataMap : public TESRegionData {
public:
    BGSLocalizedString MapName;
};

class TESRegionDataManager {
public:
    virtual ~TESRegionDataManager();
    virtual void GetLastLoadedRegion();
    virtual void ConstructRegionData();
    virtual void IsRegionDataObjects();
    virtual void IsRegionDataWeather();
    virtual TESRegionDataMap* GetAsMap(TESRegionData* apData);
};

class TESRegionDataList {
public:
    TESRegionData* Find(REGION_DATA_ID aeType);
};



class TESWorldSpace;

class TESRegion {
public:
    virtual ~TESRegion();

    char pad08[0x8];
    unsigned int iFormFlags;
    char pad14[0xc];
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class TESRegionList : public BSSimpleList<TESRegion*> {
public:
    virtual ~TESRegionList();

    TESRegionData* GetDerivedData(REGION_DATA_ID aeType, const NiPoint3& arPoint, const TESWorldSpace* apWorld);
};

class TESObjectCELL {
public:
    char pad00[0x28];
    BGSLocalizedString FullName;

    TESRegionList* GetRegionList(bool abCreate);
};

class TESDataHandler {
public:
    char pad0000[0xf50];
    TESRegionList* pRegionList;
    char pad0f58[0xc0];
    TESRegionDataManager* pRegionDataManager;

    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorld, bool abCreate);
};

class TESWorldSpace {
public:
    char pad00[0x28];
    BGSLocalizedString FullName;

    const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& arWorldLoc) const;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* TESObjectCELL_sDefaultCellName_uValue_str;

unsigned int* CopyDword0To0And4To4(unsigned int* apDest, const unsigned int* apSrc);

// src: PC_PDB_2019 0x1404939f0
const BGSLocalizedString& TESWorldSpace::GetMapNameForLocation(const NiPoint3& arWorldLoc) const {
    static BGSLocalizedString lastMapName;
    static NiPoint3 lastWorldLoc;
    static const TESWorldSpace* plastWorldSpace = 0;

    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return BGSLocalizedString::QEmptyString();

    if (plastWorldSpace != this || lastWorldLoc.x != arWorldLoc.x || lastWorldLoc.y != arWorldLoc.y || lastWorldLoc.z != arWorldLoc.z) {
        lastWorldLoc = arWorldLoc;
        plastWorldSpace = this;
        lastMapName = BGSLocalizedString::QEmptyString();

        TESObjectCELL* pCell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromWorldCoord(arWorldLoc.x, arWorldLoc.y, const_cast<TESWorldSpace*>(this), false);
        if (pCell) {
            TESRegionDataMap* pMap = 0;
            if (pCell->GetRegionList(true)) {
                TESRegionDataManager* pManager = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pRegionDataManager;
                pMap = pManager->GetAsMap(pCell->GetRegionList(true)->GetDerivedData(RDT_MAP, arWorldLoc, this));
            }
            if (pMap)
                lastMapName = pMap->MapName;
            else
                lastMapName = pCell->FullName;
        } else {
            BSSimpleList<TESRegion*>* pNode = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pRegionList;
            TESRegionPoint regpt;
            CopyDword0To0And4To4(reinterpret_cast<unsigned int*>(&regpt), reinterpret_cast<const unsigned int*>(&arWorldLoc));
            int iPriority = -1;
            bool bFoundOverride = false;
            while (pNode && pNode->m_item) {
                TESRegion* pRegion = pNode->m_item;
                if (pRegion->IsDeleted() || pRegion->pWorldSpace != this)
                    { pNode = pNode->m_pkNext; continue; }
                BSSimpleList<TESRegionPointList*>* pPoints = pRegion->pPointLists;
                if (!pPoints || (!pPoints->m_pkNext && !pPoints->m_item))
                    { pNode = pNode->m_pkNext; continue; }
                TESRegionDataManager* pManager = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pRegionDataManager;
                TESRegionDataList* pDataList = pRegion->pDataList;
                TESRegionDataMap* pMap = pManager->GetAsMap(pDataList->Find(RDT_MAP));
                if (!pMap)
                    { pNode = pNode->m_pkNext; continue; }
                for (BSSimpleList<TESRegionPointList*>* pIter = pRegion->pPointLists; pIter && pIter->m_item; pIter = pIter->m_pkNext) {
                    if (pIter->m_item->IsInsideRegion(&regpt)) {
                        bool bOverride = pMap->bOverride;
                        if ((bOverride && (!bFoundOverride || pMap->cPriority > iPriority)) || (!bOverride && !bFoundOverride && pMap->cPriority > iPriority)) {
                            iPriority = pMap->cPriority;
                            bFoundOverride = bOverride;
                            lastMapName = pMap->MapName;
                        }
                        break;
                    }
                }
                pNode = pNode->m_pkNext;
            }
        }

        if (!lastMapName.QLength()) {
            lastMapName = FullName;
            if (!lastMapName.QLength())
                lastMapName.SetString(TESObjectCELL_sDefaultCellName_uValue_str);
        }
    }
    return lastMapName;
}

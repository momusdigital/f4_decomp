#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/NiCollisionObject.h"

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiStart);
}

extern SettingT<INISettingCollection> bShowMarkersGame;

// TESForm::GetFormByNumericID (non-virtual static, not yet declared in TESForm.h)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class TESObjectREFR;
class TESObjectCELL;
class TESWaterForm;
class BSFadeNode;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class QueuedPromoteLargeReferencesTask;




template <class T, class Owner>
class NiTFlags {
public:
    void ClearBit(T aMask) { m_uFlags &= ~aMask; }
    bool GetBit(T aMask) const { return (m_uFlags & aMask) != 0; }

    T m_uFlags;
};

class NiAVObject : public NiRefObject {
public:
    virtual void AVVirtual02();
    virtual void AVVirtual03();
    virtual void AVVirtual04();
    virtual void AVVirtual05();
    virtual BSFadeNode* IsFadeNode();
    virtual void AVVirtual07();
    virtual void AVVirtual08();
    virtual void AVVirtual09();
    virtual void AVVirtual0A();
    virtual void AVVirtual0B();
    virtual void AVVirtual0C();
    virtual void AVVirtual0D();
    virtual void AVVirtual0E();
    virtual void AVVirtual0F();
    virtual void AVVirtual10();
    virtual void AVVirtual11();
    virtual void AVVirtual12();
    virtual void AVVirtual13();
    virtual void AVVirtual14();
    virtual void AVVirtual15();
    virtual void AVVirtual16();
    virtual void AVVirtual17();
    virtual void AVVirtual18();
    virtual void AVVirtual19();
    virtual void AVVirtual1A();
    virtual void AVVirtual1B();
    virtual void AVVirtual1C();
    virtual void AVVirtual1D();
    virtual void AVVirtual1E();
    virtual void AVVirtual1F();
    virtual void AVVirtual20();
    virtual void AVVirtual21();
    virtual void AVVirtual22();
    virtual void AVVirtual23();
    virtual void AVVirtual24();
    virtual void AVVirtual25();
    virtual void AVVirtual26();
    virtual void AVVirtual27();
    virtual void AVVirtual28();
    virtual void AVVirtual29();
    virtual void AVVirtual2A();
    virtual void AVVirtual2B();
    virtual void AVVirtual2C();
    virtual void SetAppCulled(bool abCulled);

    bool GetFadeFlag() const { return (m_uFlags.m_uFlags >> 14) & 1; }

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSFadeNode : public NiAVObject {
public:
    void* m_kChildrenData;
    uint32_t m_kChildrenSize;
    uint32_t m_kChildrenAlloc;
    uint32_t m_kChildrenGrow;
    uint32_t m_kChildrenPad;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
    uint64_t kLightData[5];
    uint64_t kGeomArray[3];
    uint64_t MergedGeomBounds[3];
    float fNearDistSqr;
    float fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int32_t iFrameCounter;
    float fPreviousMaxA;
};


struct LOADED_REF_DATA {
    void* HandleList;
    NiAVObject* m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    bool bAttached : 1;
    bool Attached() const { return bAttached; }
};

class TESBoundObject;
struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefrVirtual4A();
    virtual void RefrVirtual4B();
    virtual void RefrVirtual4C();
    virtual void RefrVirtual4D();
    virtual void RefrVirtual4E();
    virtual void RefrVirtual4F();
    virtual void RefrVirtual50();
    virtual void RefrVirtual51();
    virtual void RefrVirtual52();
    virtual void RefrVirtual53();
    virtual void RefrVirtual54();
    virtual bool IsLargeRefSkipped() const;
    virtual void RefrVirtual56();
    virtual void RefrVirtual57();
    virtual void RefrVirtual58();
    virtual void RefrVirtual59();
    virtual void RefrVirtual5A();
    virtual void RefrVirtual5B();
    virtual void RefrVirtual5C();
    virtual void RefrVirtual5D();
    virtual void RefrVirtual5E();
    virtual void RefrVirtual5F();
    virtual void RefrVirtual60();
    virtual void RefrVirtual61();
    virtual void RefrVirtual62();
    virtual void RefrVirtual63();
    virtual void RefrVirtual64();
    virtual void RefrVirtual65();
    virtual void RefrVirtual66();
    virtual void RefrVirtual67();
    virtual void RefrVirtual68();
    virtual void RefrVirtual69();
    virtual void RefrVirtual6A();
    virtual void RefrVirtual6B();
    virtual void RefrVirtual6C();
    virtual void RefrVirtual6D();
    virtual void RefrVirtual6E();
    virtual void RefrVirtual6F();
    virtual void RefrVirtual70();
    virtual void RefrVirtual71();
    virtual void RefrVirtual72();
    virtual void RefrVirtual73();
    virtual void RefrVirtual74();
    virtual void RefrVirtual75();
    virtual void RefrVirtual76();
    virtual void RefrVirtual77();
    virtual void RefrVirtual78();
    virtual void RefrVirtual79();
    virtual void RefrVirtual7A();
    virtual void RefrVirtual7B();
    virtual void RefrVirtual7C();
    virtual void RefrVirtual7D();
    virtual void RefrVirtual7E();
    virtual void RefrVirtual7F();
    virtual void RefrVirtual80();
    virtual void RefrVirtual81();
    virtual void RefrVirtual82();
    virtual void RefrVirtual83();
    virtual void DetachLargeRef(bool abFlag);
    virtual void AttachLargeRef();
    virtual void RefrVirtual86();
    virtual void RefrVirtual87();
    virtual void RefrVirtual88();
    virtual void RefrVirtual89();
    virtual void RefrVirtual8A();
    virtual void RefrVirtual8B();
    virtual NiAVObject* Get3D() const;

    bool GetVisibleDistant() const;
    bool IsMarker() const;
    bool IsLoaded3DAttached() const { return pLoadedData ? pLoadedData->Attached() : false; }

    void* pActiveGraphSinkVtbl;
    void* pAnimGraphSinkVtbl;
    void* pInventorySinkVtbl;
    void* pAnimGraphHolderVtbl;
    void* pKeywordBaseVtbl;
    void* pActorValueOwnerVtbl;
    uint64_t ActorValueEventSource[11];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pExtraCellField;
    LOADED_REF_DATA* pLoadedData;
};


class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& arPoint);
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& arX, int& arY) const;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bool IsDeleted() const { return (iFormFlags >> 13) & 1; }

    void* pFullNameVtbl;
    BSFixedString cFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static unsigned int Hash(const Key& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const {
        const Entry* pResult = 0;
        if (apTable) {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetValue(const Key& arKey, Value& arValue) const {
        const Entry* pEntry = GetAt(pEntries, Hash(arKey), arKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    void* pReserved;
    uint32_t uiUnk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    void* pAllocatorReserved;
    Entry* pEntries;
};

class BGSLargeRefData {
public:
    struct REF_CELL_DATA {
        unsigned int iFormID;
        unsigned int uiData;
    };

    static bool IsLargeRef(TESObjectREFR* apRef);
    static bool ShouldAttachLargeRef(TESObjectREFR* apRef);

    void HandleCellAttachDetach(TESObjectCELL* apCell, bool abAttach);

    BSTHashMap<unsigned int, BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> CellOverlappingRefMap;
    BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable> CellPromoteTaskMap;
};

// src: PC_PDB_2019 0x140375120
void BGSLargeRefData::HandleCellAttachDetach(TESObjectCELL* apCell, bool abAttach) {
    if (apCell && !apCell->IsInterior() && !apCell->IsDeleted()) {
        int icellX;
        int icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned int uiKey = (static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY);
        BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator>* pRefArray = 0;
        if (CellOverlappingRefMap.GetValue(uiKey, pRefArray) && pRefArray) {
            uint32_t uiCount = pRefArray->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                TESForm* pForm = TESForm_GetFormByNumericID((*pRefArray)[i].iFormID);
                if (pForm) {
                    TESObjectREFR* pRef = pForm->IsReference();
                    NiPointer<TESObjectREFR> spRef(pRef);
                    if (pRef && IsLargeRef(pRef) && pRef->Get3D()) {
                        if (spRef->GetVisibleDistant() && !spRef->IsLargeRefSkipped()) {
                            if (TESWorldSpace::GetKeyForWorldCoord(spRef->data.Location) == static_cast<int>(uiKey)) {
                                bool bCull = !abAttach;
                                if (!bCull && spRef->IsMarker() && !bShowMarkersGame.uValue.b) {
                                    bCull = true;
                                }
                                spRef->Get3D()->SetAppCulled(bCull);
                                if (!bCull) {
                                    NiAVObject* p3D = spRef->Get3D();
                                    if (p3D->GetFadeFlag()) {
                                        BSFadeNode* pFadeNode = p3D->IsFadeNode();
                                        if (pFadeNode) {
                                            pFadeNode->fPreviousMaxA = 1.0f;
                                            pFadeNode->fCurrentFade = 0.0f;
                                            pFadeNode->fCurrentDecalFade = 0.0f;
                                            pFadeNode->m_uFlags.ClearBit(0x2000000000ull);
                                        }
                                    }
                                }
                            }
                            if (abAttach) {
                                if (!spRef->IsLoaded3DAttached()) {
                                    spRef->AttachLargeRef();
                                }
                            } else if (spRef->IsLoaded3DAttached() && !ShouldAttachLargeRef(spRef)) {
                                spRef->DetachLargeRef(false);
                            }
                        } else if (!abAttach) {
                            if (!ShouldAttachLargeRef(spRef)) {
                                spRef->Get3D()->SetAppCulled(true);
                                if (spRef->IsLoaded3DAttached()) {
                                    spRef->DetachLargeRef(false);
                                }
                            }
                        } else {
                            bool bCull = false;
                            if (spRef->IsMarker() && !bShowMarkersGame.uValue.b) {
                                bCull = true;
                            }
                            spRef->Get3D()->SetAppCulled(bCull);
                            if (!spRef->IsLoaded3DAttached()) {
                                spRef->AttachLargeRef();
                            }
                        }
                    }
                }
            }
        }
    }
}

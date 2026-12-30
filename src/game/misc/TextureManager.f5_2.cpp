// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BSTempEffect.h"

// @f4 0x140d6c9a0  game/misc/TextureManager.cpp:1054
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSVisit { enum BSVisitControl { kContinue, kStop }; }


class NiTexture : public NiRefObject {};

// src: reasoned name (BSTArray<BSTempEffect*> as the game walks it: begin/end null for an empty array)
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* p) : pCurrent(p) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const iterator& rhs) const { return pCurrent != rhs.pCurrent; }
        T* pCurrent;
    };
    iterator begin() const { T* pFirst = 0; if (size) pFirst = static_cast<T*>(data); return pFirst; }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
};

namespace BSDeferredDecal {
    class BSDFDecal {
    public:
        char pad_0000[0x10];
        unsigned __int64 TextureHandles[10];   // 0x10 (BSTextureDB handles)
        char pad_0060[0x40];
        NiPoint3 kPosition;                    // 0xa0
    };
}

class BGSDecalManager {
public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const;   // 0x140182560
    char pad_0000[0x21b8];
    BSTArray<BSTempEffect*> kDecalA;            // 0x21b8
    char pad_21d0[0x8];
    BSTArray<BSTempEffect*> kPermanentDecalA;   // 0x21d8
};
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // BGSDecalManager::pinstanceS (src: pack data_names; no map name)

class PlayerCharacter {
public:
    char pad_0000[0xe00];
    unsigned char ucFlags;   // 0xe00
    bool IsUsingFastTravelLoad() const { return (ucFlags & 0x10) != 0; }
};
extern NiPointer<PlayerCharacter> pPlayer;   // 0x145aa4388

// BSTextureDB::GetTextureFromHandle(NiPointer<NiTexture>&, RHandleType<...>&) (map name; the handle type is not in the kit)
void BSTextureDB_GetTextureFromHandle(NiPointer<NiTexture>& arspTexture, unsigned __int64& arHandle);

class TextureUpdateStage {
public:
    virtual bool Update();
    virtual BSVisit::BSVisitControl Run() = 0;
};
extern float fLevelDistancesDegrade[2];   // fLevelDistancesDegrade (src: pack data_names; no map name)
extern NiPoint3 TextureUpdateStage_WorldCenter;   // src: reasoned name (the position degrade distances are measured from; no map name)

namespace BSShaderProperty {
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture) = 0;
    };
}
class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor {
public:
    virtual int operator()(NiTexture* apTexture);
    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};
class ProcessObjectsDecals : public ProcessObjects {
public:
    virtual BSVisit::BSVisitControl Run();
};

// src: PC_PDB_2019 0x140d6c9a0
BSVisit::BSVisitControl ProcessObjectsDecals::Run()
{
    // src: reasoned name (the per-decal step, inlined at both walks in the game)
    struct DecalVisitor {
        ProcessObjectsDecals* pOwner;
        int iResult;
        __forceinline void operator()(BSTempEffect* pEffect) {
            BSDeferredDecal::BSDFDecal* pDecal = BSTSingletonSDMBase_pinstanceS_BGSDecalManager->GetDecal(pEffect);
            unsigned int uiLevel = 0;
            if (pPlayer && pPlayer->IsUsingFastTravelLoad())
                uiLevel = 2;
            else {
                float fDistance = (pDecal->kPosition - TextureUpdateStage_WorldCenter).Length();
                while (uiLevel < 2 && fDistance > fLevelDistancesDegrade[uiLevel])
                    ++uiLevel;
            }
            pOwner->uiWantState = uiLevel;
            for (unsigned int i = 0; i < 10 && iResult == 1; ++i) {
                NiPointer<NiTexture> spTexture;
                BSTextureDB_GetTextureFromHandle(spTexture, pDecal->TextureHandles[i]);
                iResult = (*pOwner)(spTexture);
            }
        }
    } kVisitor = { this, 1 };
    for (BSTempEffect* pEffect : BSTSingletonSDMBase_pinstanceS_BGSDecalManager->kDecalA) {
        kVisitor(pEffect);
        if (kVisitor.iResult != 1) break;
    }
    if (kVisitor.iResult == 1) {
        for (BSTempEffect* pEffect : BSTSingletonSDMBase_pinstanceS_BGSDecalManager->kPermanentDecalA) {
            kVisitor(pEffect);
            if (kVisitor.iResult != 1) break;
        }
    }
    return kVisitor.iResult == 1 ? BSVisit::kContinue : BSVisit::kStop;
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

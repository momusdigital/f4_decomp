// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESObjectCELL.h"
#include "types/hknpBSMaterialProperties.h"

// @f4 0x140064bc0  shared/havok/HeightFieldCaster.cpp:82
class WarnedReferenceSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        void* Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };
    unsigned int uiActiveEntry,uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
public:
    WarnedReferenceSet() : uiActiveEntry(0),uiAllocatedSize(6),pRoot(0),pAvailNodes(0)
    {
        Node* root=static_cast<Node*>(Allocate(128));
        root->uiUsedEntries=0;
        root->pNodes[0]=0;
        pRoot=root;
    }
};
class hknpSphereShape : public hkReferencedObject {public:static hknpSphereShape* createSphereShape(const hkVector4f&,float);};
class TES {public:TESObjectCELL* GetSkyCell() const;};
extern "C" TES* tes_2;   // the TES singleton
extern const float fHk2BSScaleSC_HeightFieldCaster;                         // fHk2BSScaleSC (this file's copy)
static const float fBS2HkScaleSC_HeightFieldCaster = 1.0f / fHk2BSScaleSC_HeightFieldCaster;  // fBS2HkScaleSC (this file's copy, dynamically initialized)
extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;   // the zero vector (sphere centre)
class HeightFieldCaster
{
    WarnedReferenceSet WarnedRef;
    TESObjectCELL* pCell;
    TESObjectCELL* pSkyCell;
    hknpBSMaterialProperties* pMaterialProperties;
    hkRefPtr<hknpSphereShape> spShape;
    float fCastLen,fRadius,fMaxHeight;
public:
    HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight);
};

// src: PC_PDB_2019 0x140064bc0
HeightFieldCaster::HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight)
    : pCell(apCell),pSkyCell(0),pMaterialProperties(apMaterialProperties),fCastLen(afLen)
{
    const float scale=fBS2HkScaleSC_HeightFieldCaster;
    const float radius=scale*afRadius;
    fRadius=afRadius;
    fMaxHeight=scale*afMaxHeight;
    spShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0,radius));
    pSkyCell=tes_2->GetSkyCell();
}

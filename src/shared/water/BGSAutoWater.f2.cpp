// Functions of shared/water/BGSAutoWater in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/QueuedFile.h"

// @f4 0x1407d1710  shared/water/BGSAutoWater.cpp:274
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
extern const float real_ff7fffff;

class TESObjectCELL;
class TESObjectLAND : public TESForm {
public:
    char childCellData[8];
    unsigned long long Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    struct LoadedLandData* pLoadedData;
    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    bool UnLoadVertices();
    NiPoint2 GetMinMaxLandHeight();
    NiPoint3 GetWorldOffsetForBlock(int aiBlock) throw();
    void GetVertex(int aiblock, int index, NiPoint3& vert) const throw();
};
class TESObjectCELL : public TESForm {
public:
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A(float x, float y, float z) : NiPoint3(x,y,z) {}
};
class BSMultiBoundShape : public NiRefObject {
public:
    BSMultiBoundShape() throw();
    unsigned eCullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    NiPoint3A Center, HalfExtents;
    BSMultiBoundAABB(const NiPoint3& center, const NiPoint3& extents) throw()
        : Center(center.x,center.y,center.z), HalfExtents(extents.x,extents.y,extents.z) {}
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size,16,true);
    }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class U> unsigned Add(U);
    BSTArray(unsigned reserve) throw() {
        this->size = 0;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor,reserve,sizeof(T));
    }
    ~BSTArray() throw() {
        if (this->data) { this->Deallocate(); this->size = 0; }
    }
};
struct WaterPointBounds { float minX, minY, maxX, maxY; };
class BoundBuilder {
public:
    BSTArray<WaterPointBounds> bounds;
    BoundBuilder() throw() : bounds(8) {}
};
typedef BSTArray<NiPointer<BSMultiBoundAABB> > MultiBounds;
extern void BoundBuilder_AddPoint(BoundBuilder*, NiPoint3&) throw();
extern void BoundBuilder_GetMultiBounds(const BoundBuilder*, MultiBounds&, float) throw();
extern const NiPoint3 NiPoint3_ZERO;

class BGSAutoWater {
    unsigned char singleton[8];
    MultiBounds MultiBoundsA;
    void GenerateMultibounds(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x1407d1710
void BGSAutoWater::GenerateMultibounds(TESObjectCELL* apCell) {
    TESObjectLAND* land = apCell->GetLand();
    float waterHeight = apCell->GetExteriorWaterHeight();
    if (land && waterHeight > real_ff7fffff) {
        bool loaded = land->pLoadedData != 0;
        if (!loaded) land->LoadVertices(false,true);
        NiPoint2 heightExtents = land->GetMinMaxLandHeight();
        if (heightExtents.y < waterHeight) {
            NiPoint3 cellBlockZeroOffset = land->GetWorldOffsetForBlock(0);
            NiPoint3 center(cellBlockZeroOffset.x,cellBlockZeroOffset.y,waterHeight);
            NiPoint3 halfExtents(2048,2048,0);
            MultiBoundsA.Add(new BSMultiBoundAABB(center,halfExtents));
        } else {
            NiPoint3 landPt(NiPoint3_ZERO.x,NiPoint3_ZERO.y,NiPoint3_ZERO.z);
            BoundBuilder builder;
            for (unsigned block = 0; block < 4; ++block) {
                NiPoint3 blockOffset = land->GetWorldOffsetForBlock(block);
                for (unsigned vertex = 0; vertex < 289; ++vertex) {
                    land->GetVertex(block,vertex,landPt);
                    if (landPt.z < waterHeight) {
                        landPt.x += blockOffset.x;
                        landPt.y += blockOffset.y;
                        landPt.z += blockOffset.z;
                        BoundBuilder_AddPoint(&builder,landPt);
                    }
                }
            }
            BoundBuilder_GetMultiBounds(&builder,MultiBoundsA,waterHeight);
        }
        if (!loaded) land->UnLoadVertices();
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

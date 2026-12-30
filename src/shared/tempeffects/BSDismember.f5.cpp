// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <math.h>
#include <float.h>
#include "shared/BSTArrayIteratorBase.h"
#include "Actor.h"
#include "types/NiNode.h"
#include "types/BSGeometrySegmentData.h"
#include "types/DISMEMBERMENT_CREATION_DATA.h"

// @f4 0x1402b1020  shared/tempeffects/BSDismember.cpp:1898
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BSSubIndexTriShape : public NiRefObject {
public:
    const BSGeometrySegmentData* GetSegmentData() {
        struct GeometryMethods {
            void* inherited[59];
            const BSGeometrySegmentData* (*GetSegmentData)(BSSubIndexTriShape*);
        };
        return (*reinterpret_cast<const GeometryMethods**>(this))->GetSegmentData(this);
    }
};
typedef NiPointer<BSSubIndexTriShape> Shape;
typedef BSTArray<Shape, BSTArrayHeapAllocator> ShapeArray;
struct ShapeIterator : BSTArrayIteratorBase {
    Shape* current;
    explicit ShapeIterator(Shape* ptr) : current(ptr) {}
    Shape& operator*() const { return *current; }
    ShapeIterator& operator++() { ++current; return *this; }
    bool operator!=(const ShapeIterator& rhs) const { return current != rhs.current; }
};
class CutShapes : public ShapeArray {
public:
    Shape* buffer() { return static_cast<Shape*>(QBuffer()); }
    ShapeIterator begin() { return ShapeIterator(!size ? 0 : buffer()); }
    ShapeIterator end() { return ShapeIterator(!size ? 0 : buffer() + size); }
    ~CutShapes() {
        Shape* item = buffer();
        if (item) {
            if (size) {
                size_t remaining = size;
                do {
                    item->~Shape();
                    ++item;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }
};


class BGSDismembermentManager {
public:
    class DismemberState {
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<void*, BSTArrayHeapAllocator> PostProcessShapeDataArray;
        ShapeArray PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };
private:
    bool DoCut(DismemberState& arInput, NiPointer<NiNode>& aspPrevLimb);
    unsigned char stateAndFinalizeMap[0x8440];
    __declspec(align(16)) NiPoint3A RefPoseBinormal;
    NiPoint3A RefPoseTangent;
    float fFinalCutOffset;
};

typedef BGSDismembermentManager::DismemberState CutState;
struct CollectShapes {
    NiNode*** root;
    CutState* input;
    ShapeArray* decals;
    CutShapes* shapes;
};
struct FindOffset {
    bool* found;
    BGSDismembermentManager* manager;
    CutState* input;
    CutShapes* shapes;
    float* offset;
};
struct FindBone {
    CutState* input;
    NiTransform* transform;
    bool* found;
};
struct CutShape {
    __m128* position;
    __m128* normal;
    NiTransform* transform;
    CutState* input;
    BGSDismembermentManager* manager;
};

extern int BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(NiNode*, CollectShapes&);
extern int BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(NiNode*, FindOffset&);
extern float BSGeometrySegmentData_FindClosestValidCutOffset(const BSGeometrySegmentData*, unsigned, const BSFixedString&, float);
extern int BSDismember_lambda_566f5ad3_operator_call(const FindBone&, Shape&);
extern int BSDismember_lambda_b9bbc979_operator_call(const CutShape&, Shape&);
extern const __m128 BGSDismembermentManager_NegOneC;
extern const NiTransform NiTransform_IDENTITY;

static inline __m128 Rotate(const NiMatrix3& rotation, __m128 pt) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0), _mm_load_ps(rotation.m_pEntry[0].m_pt));
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0x55), _mm_load_ps(rotation.m_pEntry[1].m_pt));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(pt, pt, 0xaa), _mm_load_ps(rotation.m_pEntry[2].m_pt));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
static inline __m128 TransformPoint(const NiTransform& pose, const __m128& pt) {
    __m128 rotated = Rotate(pose.m_Rotate, pt);
    __m128 translation = _mm_load_ps(&pose.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translation, translation, 0xff);
    return _mm_add_ps(_mm_mul_ps(rotated, scale), translation);
}

// src: PC_PDB_2019 0x1402b1020
bool BGSDismembermentManager::DoCut(DismemberState& arInput, NiPointer<NiNode>& aspPrevLimb)
{
    CutShapes shapeA;
    arInput.pLimbRoot = 0;
    NiNode* pRootNode = 0;
    arInput.spPrevLimb = aspPrevLimb;
    DISMEMBERMENT_CREATION_DATA& data = arInput.CreationData;
    NiNode** root = &pRootNode;
    CollectShapes collect = { &root, &arInput, &arInput.PostProcessDecalArray, &shapeA };
    BSVisit_TraverseScenegraphAVObjects_lambda_ab6f60cb(data.spModelRoot, collect);
    if (!shapeA.size)
        return false;

    bool bfoundValidOffset = false;
    float fcurrOffset;
    if (data.bFindFirstValidChildBone) {
        fcurrOffset = 0.0f;
        FindOffset find = { &bfoundValidOffset, this, &arInput, &shapeA, &fcurrOffset };
        BSVisit_TraverseScenegraphNodes_lambda_9eb2dc37(data.spDismemberBone, find);
    } else {
        fcurrOffset = data.fCutOffset;
        NiNode* bone = data.spDismemberBone;
        bool found = false;
        auto testOffset = [&](Shape& entry) {
            const BSGeometrySegmentData* segments = entry->GetSegmentData();
            float offset = BSGeometrySegmentData_FindClosestValidCutOffset(segments, data.uiSeg, bone->m_kName, data.fCutOffset);
            if (offset != FLT_MAX && fabsf(offset - fcurrOffset) < FLT_MAX) {
                found = true;
                fcurrOffset = offset;
            }
        };
        Shape* first = shapeA.buffer();
        Shape* last = first + shapeA.size;
        for (Shape* shape = first; shape != last; ++shape)
            testOffset(*shape);
        bfoundValidOffset = found;
    }
    arInput.pLimbRoot = pRootNode;
    if (!bfoundValidOffset)
        return false;

    fFinalCutOffset = fcurrOffset;
    const NiTransform& pose = data.ReferencePose;
    __declspec(align(16)) NiPoint3A displacement(NiPoint3(fcurrOffset > 0.0f ? fcurrOffset : 0.0f, 0.0f, 0.0f));
    __m128 cutPos(TransformPoint(pose, _mm_load_ps(&displacement.x)));
    __m128 cutNormal(Rotate(pose.m_Rotate, BGSDismembermentManager_NegOneC));
    const NiPoint4* rows = pose.m_Rotate.m_pEntry;
    RefPoseBinormal.x = rows[0].v.y;
    RefPoseBinormal.y = rows[1].v.y;
    RefPoseBinormal.z = rows[2].v.y;
    RefPoseTangent.x = rows[0].v.z;
    RefPoseTangent.y = rows[1].v.z;
    RefPoseTangent.z = rows[2].v.z;

    NiTransform bonedataxform;
    bonedataxform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
    // Q14: Initialize unit scale before copying the packed translation and scale.
    bonedataxform.m_fScale = 1.0f;
    _mm_store_ps(&bonedataxform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));

    bool foundBone = false;
    FindBone findBone = { &arInput, &bonedataxform, &foundBone };
    Shape* it = shapeA.begin().current;
    Shape* last = shapeA.end().current;
    for (; it != last; ++it) {
        if (BSDismember_lambda_566f5ad3_operator_call(findBone, *it) != 1)
            break;
    }

    if (foundBone) {
        CutShape cut = { &cutPos, &cutNormal, &bonedataxform, &arInput, this };
        for (Shape& shape : shapeA) {
            if (BSDismember_lambda_b9bbc979_operator_call(cut, shape) != 1)
                break;
        }
        return true;
    }
    return false;
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

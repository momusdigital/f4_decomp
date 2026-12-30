// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/BSPathingSolution.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingRequest.h"
#include "types/CombatPathingRequest.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSNavmeshTriLocation.h"

// @f4 0x1411ef6b0  game/ai/combat/CombatPathingRequest.cpp:792
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// The calls pass the combat base and the flags field as separate receivers.
extern void CombatObjectT_LoadGame_CombatObject(void *self, BGSLoadGameBuffer *buf);
extern void CombatFlagsT_int_LoadGame(void *self, BGSLoadGameBuffer *buf);
// The string reader takes a case-sensitive reference to the name handle.
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer *self, BSFixedStringCS &arFixedString);
// Only the outer path array uses the out-of-line resize operation.
extern bool BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
class BSNavmeshInfoMap {
  public:
    virtual ~BSNavmeshInfoMap();
    virtual void Clear();
    virtual BSNavmeshInfo *Get(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;


// Only the stream slots used by the path reader have typed arguments here.
class BSPathingStreamRead {
  public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float &arValue);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ReadInt(int &arValue);
    virtual void ReadTriangle(unsigned short &arValue);
    virtual void Slot7();
    virtual void ReadByte(unsigned char &arValue);
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void ReadFormID(unsigned &arValue);
    // These calls receive the addresses of the two intrusive pointer slots.
    virtual void ReadRequest(CombatPathingRequest *&arValue);
    virtual void ReadSolution(BSPathingSolution *&arValue);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
  public:
    PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer);
    virtual ~PathingStreamLoadGame();
    BGSLoadGameBuffer *apLoadGameBuffer;
};

template <class T> struct PathArray : public BSTArray<T, BSTArrayHeapAllocator> {
    T *Items() { return static_cast<T *>(data); }
    void SetSize(unsigned newSize) {
        if (!newSize) {
            if (data)
                size = 0;
        } else if (newSize != size && newSize > capacity) {
            bool ok = !capacity ? Allocate(newSize, sizeof(T)) : Reallocate(newSize, size, 0, 0, sizeof(T));
            if (!ok)
                return;
        }
        size = newSize;
    }
};


template <class T, class U> struct BSTTuple {
    T First;
    U Second;
};
typedef BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> TrianglePair;
typedef BSTTuple<TrianglePair, BSTTuple<unsigned char, unsigned char>> Goal;

static inline void ReadInfo(BSPathingStreamRead &stream, BSNavmeshInfo *&out) {
    unsigned id = 0;
    stream.ReadFormID(id);
    if (id)
        out = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Get(id);
    else
        out = 0;
}

static inline void ReadLocation(BSPathingStreamRead &stream, NiPoint3 &location) {
    stream.ReadFloat(location.x);
    stream.ReadFloat(location.y);
    stream.ReadFloat(location.z);
}

static inline void ReadPoint(BSPathingStreamRead &stream, BSNavmeshTriLocation &point) {
    ReadInfo(stream, point.pNavMeshInfo);
    stream.ReadTriangle(point.usTriangle);
    ReadLocation(stream, point.Location);
}

struct RequestPtr {
    CombatPathingRequest *ptr;
    void Assign(CombatPathingRequest *p);
    ~RequestPtr() {
        CombatPathingRequest *p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
};
inline void RequestPtr::Assign(CombatPathingRequest *p) {
    if (p)
        _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
    CombatPathingRequest *old = ptr;
    if (old != p) {
        ptr = p;
        p = old;
    }
    if (p && p->DecRef() == 0)
        delete p;
}
class CombatObject : public BSIntrusiveRefCounted {
  public:
    virtual ~CombatObject();
};

class CombatPathingDebugData : public CombatObject {
  public:
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

    struct PathData {
        PathArray<TrianglePair> TriangleArray;
        PathArray<BSNavmeshTriLocation> TrianglePathArray;
        PathArray<Goal> GoalArray;
        PathArray<BSNavmeshEdgeHandle> InvalidEdgeArray;
        BSPathingSolution *spPath;

        // Allocation can return null, in which case construction is skipped.
        static void *operator new(size_t size) throw() {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }
        __forceinline PathData() : spPath(0) {}
    };

    struct PathDataArrayT : public BSTArray<PathData *, BSTArrayHeapAllocator> {
        PathData **Items() { return static_cast<PathData **>(data); }
        void SetSize(unsigned newSize) { BSTArray_CombatPathingDebugData_PathData_BSTArrayHeapAllocator_SetSize(this, newSize); }
    };

    PathDataArrayT PathDataArray;
    RequestPtr spRequest;
    int Flags;
    BSFixedString Name;
};

// src: PC_PDB_2019 0x1411ef6b0
void CombatPathingDebugData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT_LoadGame_CombatObject(this, apLoadGameBuffer);
    PathingStreamLoadGame loader(apLoadGameBuffer);
    BSPathingStreamRead &stream = loader;
    RequestPtr sprequest = {0};
    stream.ReadRequest(sprequest.ptr);
    spRequest.Assign(sprequest.ptr);

    unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    PathDataArray.SetSize(count);
    for (unsigned i = 0; i < count; ++i) {
        PathData **slot = &PathDataArray.Items()[i];
        *slot = new PathData;

        unsigned n = apLoadGameBuffer->LoadVariableSizedValue();
        (*slot)->TriangleArray.SetSize(n);
        for (unsigned j = 0; j < n; ++j) {
            TrianglePair *pair = &(*slot)->TriangleArray.Items()[j];
            ReadPoint(stream, pair->First);
            ReadPoint(stream, pair->Second);
        }

        n = apLoadGameBuffer->LoadVariableSizedValue();
        (*slot)->TrianglePathArray.SetSize(n);
        for (unsigned j = 0; j < n; ++j) {
            ReadPoint(stream, (*slot)->TrianglePathArray.Items()[j]);
        }

        n = apLoadGameBuffer->LoadVariableSizedValue();
        (*slot)->GoalArray.SetSize(n);
        for (unsigned j = 0; j < n; ++j) {
            Goal *goal = &(*slot)->GoalArray.Items()[j];
            ReadPoint(stream, goal->First.First);
            ReadPoint(stream, goal->First.Second);
            stream.ReadByte(goal->Second.First);
            stream.ReadByte(goal->Second.Second);
        }

        n = apLoadGameBuffer->LoadVariableSizedValue();
        (*slot)->InvalidEdgeArray.SetSize(n);
        for (unsigned j = 0; j < n; ++j) {
            BSNavmeshEdgeHandle *edge = &(*slot)->InvalidEdgeArray.Items()[j];
            ReadInfo(stream, edge->pNavMeshInfo);
            stream.ReadTriangle(edge->usTriangle);
            stream.ReadInt(edge->iEdgeIndex);
        }

        stream.ReadSolution((*slot)->spPath);
    }

    CombatFlagsT_int_LoadGame(&Flags, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, reinterpret_cast<BSFixedStringCS &>(Name));
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

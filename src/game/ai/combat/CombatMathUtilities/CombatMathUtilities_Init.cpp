#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>

// The game's global array new (out-of-line copy 0x140042ee0).
inline void* operator new[](size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace CombatMathUtilities
{
    class Point;
    class Sphere;
    class Capsule;
    class Cone;
    class AABB;
    class Box;
    class HalfSpace;

    // One registered shape type: its name CRC and its per-type functions (filled by InitializeShapes).
    struct ShapeTypeInfo
    {
        unsigned int uiNameCRC;          // name is a guess
        void* pFunction08;               // meaning unknown
        void* pFunction10;               // meaning unknown
        void* pFunction18;               // meaning unknown
        void* pFunction20;               // meaning unknown
        void* pFunction28;               // meaning unknown
        void* pFunction30;               // meaning unknown
        unsigned long long uiUnknown38;  // meaning unknown
    };

    // A shape-pair function in the dispatch tables (signature unknown).
    typedef void (*ShapePairFunction)();


    template <class T> void InitializeShapes(const char* apName);

    void Init();
}

// CombatMathUtilities::uiShapeTypeCounter: file-local in the original unit (with external linkage VC2012 reloads
// it after every store and memset); named by its address so the checker can bind it.
extern unsigned int uiShapeTypeCounter;

extern CombatMathUtilities::ShapeTypeInfo* CombatMathUtilities_pShapeDataArray;              // per shape type info
extern CombatMathUtilities::ShapePairFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;         // shape-pair dispatch table
extern CombatMathUtilities::ShapePairFunction** CombatMathUtilities_pCalculateDistanceFunctionArray;         // second shape-pair dispatch table

// src: PC_PDB_2019 0x1408ca090
void CombatMathUtilities::Init()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x71), false, 0, 0);

    // The original's counter is file-local, so VC2012 rereads it only after calls; it is read into a local where the
    // game keeps it, as the extern copy here would otherwise be reread after every store.
    CombatMathUtilities_pCheckIntersectionFunctionArray = new ShapePairFunction*[uiShapeTypeCounter];
    ShapePairFunction** ppSecond = new ShapePairFunction*[uiShapeTypeCounter];
    unsigned int uiCount = uiShapeTypeCounter;
    CombatMathUtilities_pCalculateDistanceFunctionArray = ppSecond;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        unsigned int uiSize = uiCount;
        CombatMathUtilities_pCheckIntersectionFunctionArray[i] = new ShapePairFunction[uiSize];
        ShapePairFunction* pSecond = new ShapePairFunction[uiShapeTypeCounter];
        uiSize = uiShapeTypeCounter;
        CombatMathUtilities_pCalculateDistanceFunctionArray[i] = pSecond;
        memset(CombatMathUtilities_pCheckIntersectionFunctionArray[i], 0, uiSize * sizeof(ShapePairFunction));
        memset(CombatMathUtilities_pCalculateDistanceFunctionArray[i], 0, uiSize * sizeof(ShapePairFunction));
        uiCount = uiSize;
    }

    CombatMathUtilities_pShapeDataArray = new ShapeTypeInfo[uiCount];
    memset(CombatMathUtilities_pShapeDataArray, 0, uiShapeTypeCounter * sizeof(ShapeTypeInfo));

    InitializeShapes<Point>("Point");
    InitializeShapes<Sphere>("Sphere");
    InitializeShapes<Capsule>("Capsule");
    InitializeShapes<Cone>("Cone");
    InitializeShapes<AABB>("AABB");
    InitializeShapes<Box>("Box");
    InitializeShapes<HalfSpace>("HalfSpace");
}

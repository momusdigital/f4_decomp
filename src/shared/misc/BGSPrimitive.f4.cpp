// Functions of shared/misc/BGSPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "NiPoint4.h"
#include "types/BSFadeNode.h"
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BSPortalSharedNode.h"

// @f4 0x1401bbe40  shared/misc/BGSPrimitive.cpp:165
namespace ns_BGSPrimitive_CreateBox {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:static void UpdateInitState(char*,unsigned int*);
public:static MemoryManager& GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
 void* Allocate(size_t,unsigned int,bool);
};
class ScopedMemoryContext {unsigned int previous;public:explicit ScopedMemoryContext(unsigned int value):previous(etMemContextS){etMemContextS=value;}~ScopedMemoryContext(){etMemContextS=previous;}};
class NiPoint3 {
public:float x,y,z;
 NiPoint3(){}NiPoint3(float ax,float ay,float az):x(ax),y(ay),z(az){}
 NiPoint3 operator*(float value)const{return NiPoint3(x*value,y*value,z*value);}
};
class BGSPrimitiveBox;
class BGSPrimitive {
public:
 virtual ~BGSPrimitive();virtual void SetColor(const NiColorA&);virtual void SetRadii(const NiPoint3&);
 enum PRIMITIVE_TYPE { NONE=0,BOX=1 };
 PRIMITIVE_TYPE eType;NiPoint3 Radii;NiPointer<BSFadeNode> spNode;
 BGSPrimitive():eType(NONE){}
 static void* operator new(size_t bytes)throw(){return MemoryManager::GetSingleton().Allocate(bytes,0,false);}
 static BGSPrimitiveBox* CreateBox(const NiPoint3& aSize,const NiColorA& aColor);
};
class BGSPrimitiveBox:public BGSPrimitive {public:BGSPrimitiveBox(){eType=BOX;}};
// src: PC_PDB_2019 0x1401bbe40
BGSPrimitiveBox* BGSPrimitive::CreateBox(const NiPoint3& aSize,const NiColorA& aColor) {
 ScopedMemoryContext context(29);
 BGSPrimitiveBox* box=new BGSPrimitiveBox();
 NiPoint3 size=aSize*0.5f;
 box->eType=BOX;
 box->SetRadii(size);
 box->SetColor(aColor);
 return box;
}

}   // namespace ns_BGSPrimitive_CreateBox

// @f4 0x1401bc060  shared/misc/BGSPrimitive.cpp:150
namespace ns_BGSPrimitive_CreateLine {
// src: PC_PDB_2019 0x1401bc060

extern __declspec(thread) uint32_t etMemContextS;
extern float fLinePrimitiveWidth_uValue_str;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};


class BSFadeNode : public NiRefObject {};

class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE { NONE = 0, PLANE = 1, BOX = 2, SPHERE = 3, LINE = 4 };

    BGSPrimitive(PRIMITIVE_TYPE aeType) : eType(aeType), spNode(0) {}

    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA& aColor);
    virtual void SetRadii(const NiPoint3& aRadii);

    static class BGSPrimitiveLine* CreateLine(float fLength, const NiColorA& aColor);

    PRIMITIVE_TYPE eType;
    NiPoint3 Radii;
    NiPointer<BSFadeNode> spNode;
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    BGSPrimitiveBox(PRIMITIVE_TYPE aeType) : BGSPrimitive(aeType) {}
};

class BGSPrimitiveLine : public BGSPrimitiveBox
{
public:
    BGSPrimitiveLine() : BGSPrimitiveBox(BOX) { eType = LINE; }

    void* operator new(size_t uiSize)
    {
        MemoryManager& rMgr = MemoryManager::Instance();
        return rMgr.Allocate(uiSize, 0, false);
    }
};

// src: PC_PDB_2019 0x1401bc060
BGSPrimitiveLine* BGSPrimitive::CreateLine(float fLength, const NiColorA& aColor)
{
    MemoryContextScope kScope(0x1d);
    BGSPrimitiveLine* pLine = new BGSPrimitiveLine();
    NiPoint3 Radii;
    Radii.x = fLength;
    Radii.y = fLinePrimitiveWidth_uValue_str;
    Radii.z = fLinePrimitiveWidth_uValue_str;
    pLine->eType = LINE;
    pLine->SetRadii(Radii);
    pLine->SetColor(aColor);
    return pLine;
}
}   // namespace ns_BGSPrimitive_CreateLine

// @f4 0x1401bc170  shared/misc/BGSPrimitive.cpp:194
namespace ns_BGSPrimitive_CreateEllipsoid {
extern __declspec(thread) int etMemContextS;
extern char BGSPrimitiveEllipsoid_vftable[];

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};


struct BGSPrimitive {
    void** vtable;
    uint32_t eType;
    NiPoint3 Radii;
    BSFadeNode* spNode;

    BGSPrimitive() : spNode(0) {}
};

struct BGSPrimitiveEllipsoid : public BGSPrimitive {
    BGSPrimitiveEllipsoid() {
        vtable = (void**)BGSPrimitiveEllipsoid_vftable;
        eType = 5;
    }
};

BGSPrimitiveEllipsoid* BGSPrimitive_CreateEllipsoid(NiPoint3 const& aSize, NiColorA const& aColor)
{
    ContextGuard guard(0x1d);
    void* mem = MemoryManager::Instance().Allocate(0x20, 0, false);
    BGSPrimitiveEllipsoid* result = mem ? new (mem) BGSPrimitiveEllipsoid() : 0;

    NiPoint3 size;
    float scale = 0.5f;
    size.x = aSize.x;
    size.z = aSize.z;
    size.x = size.x * scale;
    size.z = size.z * scale;
    size.y = aSize.y * scale;

    result->eType = 5;
    void** vtable = result->vtable;
    ((void (*)(BGSPrimitiveEllipsoid*, NiPoint3 const&))vtable[2])(result, size);
    vtable = result->vtable;
    ((void (*)(BGSPrimitiveEllipsoid*, NiColorA const&))vtable[1])(result, aColor);

    return result;
}
}   // namespace ns_BGSPrimitive_CreateEllipsoid

// @f4 0x1401bc4f0  shared/misc/BGSPrimitive.cpp:321
namespace ns_BGSPrimitivePlane_MakePortal {
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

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

class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float x, y;
};





extern const NiPoint3 NiPoint3_ZERO;  // all-zero point (zero-filled data)
extern const NiMatrix3 NiMatrix3_IDENTITY; // identity rotation (data holds the identity rows)



class BSOcclusionShape : public NiObject
{
public:
    NiPoint3 kCenter;            // name inferred from the constructor parameter
    NiMatrix3 kRotation;         // name inferred from the constructor parameter
    unsigned int uiUnknown50;    // meaning unknown
    bool bUnknown54;             // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation);

    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane* pLinkedPlanes[4];
};



class BSPortal : public BSOcclusionPlane
{
public:
    BSPortal(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation)
        : BSOcclusionPlane(arCenter, arHalfExtents, arRotation)
    {
        bUnknown54 = true;
        uiUnknown50 = 0;
        pMultiBoundRoom[1] = 0;
        pMultiBoundRoom[0] = 0;
        spSharedGeometry = 0;
    }

    static void* operator new(size_t uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 16, true);
    }

    BSMultiBoundRoom* pMultiBoundRoom[2];
    NiPointer<BSPortalSharedNode> spSharedGeometry;
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual BSPortal* MakePortal() const;

    int iType;            // reasoned name
    NiPoint3 kHalfExtent; // reasoned name
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual BSPortal* MakePortal() const;
};

// src: PC_PDB_2019 0x1401bc4f0
BSPortal* BGSPrimitivePlane::MakePortal() const
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x1d), false, 0, 0);
    return new BSPortal(NiPoint3_ZERO, NiPoint2(kHalfExtent.x, kHalfExtent.z), NiMatrix3_IDENTITY);
}
}   // namespace ns_BGSPrimitivePlane_MakePortal

// @f4 0x1429af490  shared/misc/BGSPrimitive.cpp:34
namespace ns_init_fLinePrimitiveWidth {
// src: PC_PDB_2019 0x1429af490: fLinePrimitiveWidth. One definition, two functions: its dynamic initializer 0x1429af490 and its atexit
// destructor 0x142b59950.
SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);
}   // namespace ns_init_fLinePrimitiveWidth

// @f4 0x142b59950
// src: PC_PDB_2019 0x1429af490: fLinePrimitiveWidth. One definition, two functions: its dynamic initializer 0x1429af490 and its atexit
// destructor 0x142b59950.
SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);

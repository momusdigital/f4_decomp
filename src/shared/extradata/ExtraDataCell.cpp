// Functions of shared/extradata/ExtraDataCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSExtraData.h"
#include "types/bhkWorld.h"
#include "types/BGSGodRays.h"
#include "types/CellHfCollision.h"
#include "types/SeenData.h"

// @f4 0x14007f070  shared/extradata/ExtraDataCell.cpp:23
namespace ns_ExtraCell3D_ctor {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiRefObject* root);
    NiPointer<NiRefObject> root;
};

// src: RTTI for ExtraCell3D; retains the referenced scene object.
ExtraCell3D::ExtraCell3D(NiRefObject* root) : BSExtraData(2), root(root)
{}
}   // namespace ns_ExtraCell3D_ctor

// @f4 0x14007f0a0  shared/extradata/ExtraDataCell.cpp:28
namespace ns_ExtraCell3D_dtor {
extern "C" char ExtraCell3D_vftable[];
extern "C" char BSExtraData_vftable[];
struct RC { void** vtable; volatile long refs; };
struct ExtraCell3D { void* vtbl; char pad[0x10]; RC* field18; };
void* ExtraCell3D_dtor(ExtraCell3D* self)
{
    self->vtbl = ExtraCell3D_vftable;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = BSExtraData_vftable;
    return self->vtbl;
}
}   // namespace ns_ExtraCell3D_dtor

// @f4 0x14007f0e0  shared/extradata/ExtraDataCell.cpp:40
namespace ns_ExtraHavok_ctor_bhkWorld {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};


// src: RTTI
class bhkWorld : public NiRefObject
{
};


// src: RTTI
class ExtraHavok : public BSExtraData
{
public:
    ExtraHavok(bhkWorld* world);
    virtual ~ExtraHavok();

    NiPointer<bhkWorld> world;   // 18
    CellHfCollision* spCellHfCollision_m_pObject;                    // 20
};

ExtraHavok::ExtraHavok(bhkWorld* world) : BSExtraData(0x1), world(world), spCellHfCollision_m_pObject(0)
{
}
}   // namespace ns_ExtraHavok_ctor_bhkWorld

// @f4 0x14007f120  shared/extradata/ExtraDataCell.cpp:49
namespace ns_ExtraHavok_ctor_CellHfCollision {
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraHavok : public BSExtraData {
public:
    ExtraHavok(NiRefObject* world);
    bhkWorld* simulation;
    NiPointer<NiRefObject> world;
};

// src: RTTI for ExtraHavok; retains the referenced physics world.
ExtraHavok::ExtraHavok(NiRefObject* world) : BSExtraData(1), simulation(0), world(world)
{}
}   // namespace ns_ExtraHavok_ctor_CellHfCollision

// @f4 0x14007f200  shared/extradata/ExtraDataCell.cpp:114
namespace ns_ExtraRegionList_ctor {
// src: RTTI vtable ??_7ExtraRegionList@@6B@
class BSExtraData;
class TESRegionList;
struct ExtraRegionList {
    virtual ~ExtraRegionList();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char type;
    void* pList;
    ExtraRegionList() {}
};

ExtraRegionList* ExtraRegionList_ctor(ExtraRegionList* self, TESRegionList* apList)
{
    self->type = 4;
    self->pList = apList;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraRegionList::ExtraRegionList();
    return self;
}
}   // namespace ns_ExtraRegionList_ctor

// @f4 0x14007f230  shared/extradata/ExtraDataCell.cpp:193
namespace ns_ExtraProcessMiddleLow_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraProcessMiddleLow : BSExtraData { unsigned int m18; ExtraProcessMiddleLow(); virtual ~ExtraProcessMiddleLow(); };
ExtraProcessMiddleLow::ExtraProcessMiddleLow() : BSExtraData(9), m18(0) {}
}   // namespace ns_ExtraProcessMiddleLow_ctor

// @f4 0x14007f260  shared/extradata/ExtraDataCell.cpp:120
namespace ns_ExtraCellMusicType_ctor {
// src: RTTI vtable ??_7ExtraCellMusicType@@6B@
class BSExtraData;
class BGSMusicType;
struct ExtraCellMusicType {
    virtual ~ExtraCellMusicType();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char type;
    void* pType;
    ExtraCellMusicType() {}
};

ExtraCellMusicType* ExtraCellMusicType_ctor(ExtraCellMusicType* self, BGSMusicType* apType)
{
    self->type = 7;
    self->pType = apType;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraCellMusicType::ExtraCellMusicType();
    return self;
}
}   // namespace ns_ExtraCellMusicType_ctor

// @f4 0x14007f290  shared/extradata/ExtraDataCell.cpp:128
namespace ns_ExtraCellMusicType_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellMusicType_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellMusicType_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCellMusicType_CompareImpl

// @f4 0x14007f2b0  shared/extradata/ExtraDataCell.cpp:133
namespace ns_ExtraCellAcousticSpace_ctor {
// src: RTTI vtable ??_7ExtraCellAcousticSpace@@6B@
class BSExtraData;
class BGSAcousticSpace;
struct ExtraCellAcousticSpace {
    virtual ~ExtraCellAcousticSpace();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char type;
    void* pSpace;
    ExtraCellAcousticSpace() {}
};

ExtraCellAcousticSpace* ExtraCellAcousticSpace_ctor(ExtraCellAcousticSpace* self, BGSAcousticSpace* apSpace)
{
    self->type = 0x7d;
    self->pSpace = apSpace;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraCellAcousticSpace::ExtraCellAcousticSpace();
    return self;
}
}   // namespace ns_ExtraCellAcousticSpace_ctor

// @f4 0x14007f2e0  shared/extradata/ExtraDataCell.cpp:141
namespace ns_ExtraCellAcousticSpace_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellAcousticSpace_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellAcousticSpace_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCellAcousticSpace_CompareImpl

// @f4 0x14007f300  shared/extradata/ExtraDataCell.cpp:148
namespace ns_ExtraCellSkyRegion_ctor {
// src: RTTI vtable ??_7ExtraCellSkyRegion@@6B@
class BSExtraData;
class TESRegion;
struct ExtraCellSkyRegion {
    virtual ~ExtraCellSkyRegion();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char type;
    void* pSkyRegion;
    ExtraCellSkyRegion() {}
};

ExtraCellSkyRegion* ExtraCellSkyRegion_ctor(ExtraCellSkyRegion* self, TESRegion* apRegion)
{
    self->type = 8;
    self->pSkyRegion = apRegion;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraCellSkyRegion::ExtraCellSkyRegion();
    return self;
}
}   // namespace ns_ExtraCellSkyRegion_ctor

// @f4 0x14007f330  shared/extradata/ExtraDataCell.cpp:157
namespace ns_ExtraCellSkyRegion_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellSkyRegion_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellSkyRegion_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCellSkyRegion_CompareImpl

// @f4 0x14007f350  shared/extradata/ExtraDataCell.cpp:163
namespace ns_ExtraCellImageSpace_ctor {
// src: RTTI vtable ??_7ExtraCellImageSpace@@6B@
class BSExtraData;
class TESImageSpace;
struct ExtraCellImageSpace {
    virtual ~ExtraCellImageSpace();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char type;
    void* pImageSpace;
    ExtraCellImageSpace() {}
};

ExtraCellImageSpace* ExtraCellImageSpace_ctor(ExtraCellImageSpace* self, TESImageSpace* apImageSpace)
{
    self->type = 0x56;
    self->pImageSpace = apImageSpace;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraCellImageSpace::ExtraCellImageSpace();
    return self;
}
}   // namespace ns_ExtraCellImageSpace_ctor

// @f4 0x14007f380  shared/extradata/ExtraDataCell.cpp:172
namespace ns_ExtraCellImageSpace_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellImageSpace_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellImageSpace_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCellImageSpace_CompareImpl

// @f4 0x14007f3a0  shared/extradata/ExtraDataCell.cpp:178
extern void* const ExtraCellWaterType_vftable[];

// src: RTTI
struct ExtraCellWaterType {
    void* vfptr;
    uint64_t pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    uint64_t pWater;
};

ExtraCellWaterType* ExtraCellWaterType_ctor(ExtraCellWaterType* self) {
    self->pNext = 0;
    self->vfptr = (void*)ExtraCellWaterType_vftable;
    self->cEtype = 3;
    self->usFlags = 0;
    self->pWater = 0;
    return self;
}

// @f4 0x14007f3d0  shared/extradata/ExtraDataCell.cpp:187
namespace ns_ExtraCellWaterType_CompareImpl {

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCellWaterType_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCellWaterType_CompareImpl(const BSExtraData& arCompare) const
{
    return static_cast<const ExtraCellGodRays&>(arCompare).godRays != godRays;
}
}   // namespace ns_ExtraCellWaterType_CompareImpl

// @f4 0x14007f3f0  shared/extradata/ExtraDataCell.cpp:199
namespace ns_ExtraSeenData_ctor {
// src: RTTI ??_7ExtraSeenData@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    BSExtraData() : pNext(nullptr), usFlags(0), cEtype(5) {}
};

// src: RTTI ??_7ExtraSeenData@@6B@
struct ExtraSeenData : BSExtraData {
    uint64_t pSeenData;
    ExtraSeenData();
};

ExtraSeenData::ExtraSeenData() : pSeenData(0) {}

ExtraSeenData* ExtraSeenData_ctor(ExtraSeenData* self)
{
    self->ExtraSeenData::ExtraSeenData();
    return self;
}
}   // namespace ns_ExtraSeenData_ctor

// @f4 0x14007f420  shared/extradata/ExtraDataCell.cpp:205
namespace ns_ExtraSeenData_dtor {
extern "C" char ExtraSeenData_vftable[];
extern "C" char BSExtraData_vftable[];
struct RC { void** vtable; volatile long refs; };
struct ExtraSeenData { void* vtbl; char pad[0x10]; RC* field18; };
void* ExtraSeenData_dtor(ExtraSeenData* self)
{
    self->vtbl = ExtraSeenData_vftable;
    RC* p = self->field18;
    if (p)
        delete reinterpret_cast<SeenData*>(p);
    self->vtbl = BSExtraData_vftable;
    return self->vtbl;
}
}   // namespace ns_ExtraSeenData_dtor

// @f4 0x14007f460  shared/extradata/ExtraDataCell.cpp:213
namespace ns_ExtraNorthRotation_ctor {
// src: RTTI ??_7ExtraNorthRotation@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    BSExtraData() : pNext(nullptr), usFlags(0), cEtype(0x42) {}
};

// src: RTTI ??_7ExtraNorthRotation@@6B@
struct ExtraNorthRotation : BSExtraData {
    uint32_t fNorthRot;
    ExtraNorthRotation();
};

ExtraNorthRotation::ExtraNorthRotation() : fNorthRot(0) {}

ExtraNorthRotation* ExtraNorthRotation_ctor(ExtraNorthRotation* self)
{
    self->ExtraNorthRotation::ExtraNorthRotation();
    return self;
}
}   // namespace ns_ExtraNorthRotation_ctor

// @f4 0x14007f490  shared/extradata/ExtraDataCell.cpp:220
namespace ns_ExtraDetachTime_ctor {
// src: RTTI ??_7ExtraDetachTime@@6B@
struct BSExtraData {
    virtual ~BSExtraData() {}
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    BSExtraData() : pNext(nullptr), usFlags(0), cEtype(0xa) {}
};

// src: RTTI ??_7ExtraDetachTime@@6B@
struct ExtraDetachTime : BSExtraData {
    uint32_t iTime;
    ExtraDetachTime();
};

ExtraDetachTime::ExtraDetachTime() : iTime(0) {}

ExtraDetachTime* ExtraDetachTime_ctor(ExtraDetachTime* self)
{
    self->ExtraDetachTime::ExtraDetachTime();
    return self;
}
}   // namespace ns_ExtraDetachTime_ctor

// @f4 0x14007f4c0  shared/extradata/ExtraDataCell.cpp:227
namespace ns_ExtraCellGodRays_ctor {

// src: RTTI ??_7ExtraCellGodRays@@6B@
struct ExtraCellGodRays : BSExtraData {
    uint64_t pGodRays;
};

ExtraCellGodRays* ExtraCellGodRays_ctor(ExtraCellGodRays* self, uint64_t apGodRays)
{
    self->cEtype = 0x76;
    self->pGodRays = apGodRays;
    self->pNext = nullptr;
    self->usFlags = 0;
    self->ExtraCellGodRays::ExtraCellGodRays();
    return self;
}
}   // namespace ns_ExtraCellGodRays_ctor

// @f4 0x14007f4f0  shared/extradata/ExtraDataCell.cpp:236


class ExtraCellGodRays : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}

// @f4 0x14007f500  gamebryo/corelibs/nimain/nismartpointer.h:106
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_CellHfCollision_ctor_ExtraDataCell(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}

// @f4 0x14007f520  gamebryo/corelibs/nimain/nismartpointer.h:36
void* NiPointer_CellHfCollision_ctor_ExtraDataCell_2(void** self) { *self = NULL; return self; }

// @f4 0x14007f530  gamebryo/corelibs/nimain/nismartpointer.h:106
namespace ns_NiPointer_bhkWorld_ctor_ExtraDataCell {
struct bhkWorld {
    char pad08[8];
    long m_uiRefCount;
};

struct RefPtr {
    bhkWorld* ptr;
};

RefPtr* NiPointer_bhkWorld_ctor_ExtraDataCell(RefPtr* self, bhkWorld* apObject)
{
    self->ptr = apObject;
    if (apObject)
        _InterlockedIncrement(&apObject->m_uiRefCount);
    return self;
}
}   // namespace ns_NiPointer_bhkWorld_ctor_ExtraDataCell

// @f4 0x14007f550  gamebryo/corelibs/nimain/nismartpointer.h:36
void* NiPointer_bhkWorld_ctor_ExtraDataCell_2(void** self) { *self = NULL; return self; }

// @f4 0x14007f560  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_CellHfCollision_dtor {
struct CellHfCollision {
    virtual void slot0();
    virtual void destroy();
    long m_uiRefCount;
};

struct RefPtr {
    CellHfCollision* ptr;
};

void NiPointer_CellHfCollision_dtor(RefPtr* self)
{
    CellHfCollision* p = self->ptr;
    if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
        p->destroy();
}
}   // namespace ns_NiPointer_CellHfCollision_dtor

// @f4 0x14007f580  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_bhkWorld_dtor {
struct bhkWorld {
    virtual void slot0();
    virtual void destroy();
    long m_uiRefCount;
};

struct RefPtr {
    bhkWorld* ptr;
};

void NiPointer_bhkWorld_dtor(RefPtr* self)
{
    bhkWorld* p = self->ptr;
    if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
        p->destroy();
}
}   // namespace ns_NiPointer_bhkWorld_dtor

// @f4 0x14007f5a0
namespace ns_ExtraCellAcousticSpace_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellAcousticSpace_dtor

// @f4 0x14007f5b0
namespace ns_ExtraCellGodRays_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellGodRays_dtor

// @f4 0x14007f5c0
namespace ns_ExtraCellImageSpace_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellImageSpace_dtor

// @f4 0x14007f5d0
namespace ns_ExtraCellMusicType_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellMusicType_dtor

// @f4 0x14007f5e0
namespace ns_ExtraCellSkyRegion_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellSkyRegion_dtor

// @f4 0x14007f5f0
namespace ns_ExtraCellWaterType_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraCellWaterType_dtor

// @f4 0x14007f600
namespace ns_ExtraDetachTime_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraDetachTime_dtor

// @f4 0x14007f610
namespace ns_ExtraNorthRotation_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraNorthRotation_dtor

// @f4 0x14007f620
namespace ns_ExtraProcessMiddleLow_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraProcessMiddleLow_dtor

// @f4 0x14007f630
namespace ns_ExtraRegionList_dtor {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const BSExtraData_vftable[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData(BSExtraData* object)
{
    object->vtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraRegionList_dtor

// @f4 0x14007f640  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CellHfCollision_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_CellHfCollision_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CellHfCollision_operator_assign

// @f4 0x14007f680  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_bhkWorld_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkWorld_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_bhkWorld_operator_assign

// @f4 0x14007f6c0
namespace ns_ExtraCell3D_scalar_deleting_dtor {
extern "C" char ExtraCell3D_vftable[];
extern "C" char BSExtraData_vftable[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { void** vtable; volatile long refs; };
struct ExtraCell3D { void* vtbl; char pad[0x10]; RC* field18; };
ExtraCell3D* ExtraCell3D_scalar_deleting_dtor(ExtraCell3D* self, uint32_t flags)
{
    self->vtbl = ExtraCell3D_vftable;
    RC* p = self->field18;
    if (p && _InterlockedDecrement(&p->refs) == 0)
        ((void (*)(RC*))p->vtable[1])(p);
    self->vtbl = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, nullptr);
    }
    return self;
}
}   // namespace ns_ExtraCell3D_scalar_deleting_dtor

// @f4 0x14007f740
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellAcousticSpace_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellAcousticSpace_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellAcousticSpace_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f790
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellGodRays_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellGodRays_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellGodRays_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f7e0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellImageSpace_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellImageSpace_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellImageSpace_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f830
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellMusicType_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellMusicType_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellMusicType_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f880
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellSkyRegion_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellSkyRegion_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellSkyRegion_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f8d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCellWaterType_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCellWaterType_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCellWaterType_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f920
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraDetachTime_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDetachTime_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraDetachTime_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007f970
namespace ns_ExtraHavok_scalar_deleting_dtor {
class ExtraHavok {
public:
    void* ExtraHavok_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraHavok_dtor(void* object);

void* ExtraHavok::ExtraHavok_scalar_deleting_dtor(unsigned int flags)
{
    ExtraHavok_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraHavok_scalar_deleting_dtor

// @f4 0x14007f9d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraNorthRotation_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraNorthRotation_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraNorthRotation_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraProcessMiddleLow_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraProcessMiddleLow_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraProcessMiddleLow_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fa70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRegionList_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRegionList_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRegionList_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x14007fac0
extern "C" {
    extern void* ExtraSeenData_vftable;
    extern void* BSExtraData_vftable;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj { void* vtbl; char pad[0x10]; void* ptr; };

Obj* ExtraSeenData_scalar_deleting_dtor(Obj* self, uint32_t b)
{
    self->vtbl = &ExtraSeenData_vftable;
    if (self->ptr) {
        void** vt = *(void***)self->ptr;
        ((int(*)(void*, int))vt[0])(self->ptr, 1);
    }
    self->vtbl = &BSExtraData_vftable;
    if (b & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

// @f4 0x1429a5e40  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ExtraDataCell;
extern float fBS2HkScaleSC_ExtraDataCell;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ExtraDataCell()
{
    fBS2HkScaleSC_ExtraDataCell = 1.0f / fHk2BSScaleSC_ExtraDataCell;
}

// @f4 0x1429a5e60  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_ExtraDataCell;
extern "C" float vBS2HkScaleSC_ExtraDataCell;
extern "C" float vBS2HkScaleSC_m128_f32_1_ExtraDataCell;
extern "C" float vBS2HkScaleSC_m128_f32_2_ExtraDataCell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_ExtraDataCell()
{
    float v = fBS2HkScaleSC_ExtraDataCell;
    vBS2HkScaleSC_ExtraDataCell = v;
    vBS2HkScaleSC_m128_f32_1_ExtraDataCell = v;
    vBS2HkScaleSC_m128_f32_2_ExtraDataCell = v;
}

// @f4 0x1429a5e90  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_ExtraDataCell;
extern "C" float vHk2BSScaleSC_ExtraDataCell;
extern "C" float vHk2BSScaleSC_m128_f32_1_ExtraDataCell;
extern "C" float vHk2BSScaleSC_m128_f32_2_ExtraDataCell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_ExtraDataCell()
{
    float v = fHk2BSScaleSC_ExtraDataCell;
    vHk2BSScaleSC_ExtraDataCell = v;
    vHk2BSScaleSC_m128_f32_1_ExtraDataCell = v;
    vHk2BSScaleSC_m128_f32_2_ExtraDataCell = v;
}

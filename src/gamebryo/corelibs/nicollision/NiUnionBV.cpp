// Functions of gamebryo/corelibs/nicollision/NiUnionBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include "NiTransform.h"
#include "shared/NiBoundingVolume.h"
#include "shared/NiTMallocInterface.h"

// @f4 0x141bf1f50  gamebryo/corelibs/nicollision/NiUnionBV.cpp:355
namespace ns_NiUnionBV_LoadBinary {
struct NiBinaryStream{virtual void v0();virtual void v1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual size_t Read(void*,unsigned);size_t read;};struct NiStream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;void* field238;void* field240;void* field248;void* field250;void* field258;void* field260;void* field268;void* field270;void* field278;void* field280;void* field288;void* field290;void* field298;void* field2a0;void* field2a8;void* field2b0;void* field2b8;void* field2c0;void* field2c8;void* field2d0;void* field2d8;void* field2e0;void* field2e8;void* field2f0;void* field2f8;void* field300;void* field308;void* field310;void* field318;void* field320;void* field328;void* field330;void* field338;void* field340;void* field348;void* field350;void* field358;void* field360;void* field368;void* field370;void* field378;void* field380;void* field388;void* field390;NiBinaryStream* reader;void* NiBoundingVolume_CreateFromStream();};struct NiUnionBV{void NiBoundingVolume_LoadBinary(NiStream*);void NiUnionBV_AddBoundingVolume(void*);void NiUnionBV_LoadBinary(NiStream*);};void NiUnionBV::NiUnionBV_LoadBinary(NiStream* stream){NiBoundingVolume_LoadBinary(stream);unsigned uiSize;NiBinaryStream* reader=stream->reader;reader->read+=reader->Read(&uiSize,4);for(unsigned i=0;i<uiSize;++i)NiUnionBV_AddBoundingVolume(stream->NiBoundingVolume_CreateFromStream());}
}   // namespace ns_NiUnionBV_LoadBinary

// @f4 0x141bf1fd0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:368
namespace ns_NiUnionBV_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct NiStream {
    uint8_t unk000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
    NiBinaryStream* m_pkOstr;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStream* input = stream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(NiStream& stream, const T& value)
{
    NiBinaryStream* output = stream.m_pkOstr;
    output->m_uiAbsoluteCurrentPos += output->Write(&value, sizeof(T));
}



// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t m_kBoundingVolume_m_usMaxSize;
    uint16_t volumeCount;        // 1A
};

// src: modding community (Gamebryo NiBoundingVolume: slot 1 saves the volume to a stream)
class NiBoundingVolume {
public:
    virtual void LoadBinary();
    virtual void SaveBinary(NiStream& stream);  // slot 1
};

void NiBoundingVolume_SaveBinary(NiUnionBV* volume, NiStream& stream);  // NiBoundingVolume's version of this slot

// src: modding community (NiBoundingVolume::SaveBinary, slot 1, overridden by NiUnionBV) and RTTI. Saves the base
// part, the member count, and each member volume.
void SaveBinary(NiUnionBV* volume, NiStream& stream)
{
    NiBoundingVolume_SaveBinary(volume, stream);
    unsigned int count = volume->volumeCount;
    PairSaveBinary(stream, count);
    for (unsigned int i = 0; i < volume->volumeCount; ++i) {
        NiBoundingVolume* member = reinterpret_cast<NiBoundingVolume*>(volume->volumes[i]);
        if (member) {
            member->SaveBinary(stream);
        }
    }
}
}   // namespace ns_NiUnionBV_SaveBinary

// @f4 0x141bf20c0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:46
namespace ns_NiUnionBV_dtor {
extern "C" void* NiUnionBV_vftable;
extern "C" void* NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;
extern "C" void* NiBoundingVolume_vftable;
extern "C" void NiUnionBV_RemoveAllBoundingVolumes(void* self);
extern "C" void NiFree_NiMemoryDefines(void* self);

struct NiUnionBV {
    void* vtable;
    void* vtable08;
    void* m_kBoundingVolume_m_pBase;
};

extern "C" void NiUnionBV_dtor(NiUnionBV* self)
{
    self->vtable = &NiUnionBV_vftable;
    NiUnionBV_RemoveAllBoundingVolumes(self);
    void* p = self->m_kBoundingVolume_m_pBase;
    self->vtable08 = &NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;
    NiFree_NiMemoryDefines(p);
    self->vtable = &NiBoundingVolume_vftable;
}
}   // namespace ns_NiUnionBV_dtor

// @f4 0x141bf2110  gamebryo/corelibs/nicollision/NiUnionBV.cpp:51
namespace ns_NiUnionBV_AddBoundingVolume {
class NiBoundingVolume;
struct Array_NiUnionBV_AddBoundingVolume {void* vtable;void** data;unsigned short capacity,end,count,grow;void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned Add(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(n+grow);Set(n,value);return n;}};
struct NiUnionBV {void* first;Array_NiUnionBV_AddBoundingVolume array;void NiUnionBV_AddBoundingVolume(void*);};
void NiUnionBV::NiUnionBV_AddBoundingVolume(void* pkABV){if(!pkABV)return;for(unsigned i=0;i<array.end;++i)if(pkABV==array.data[i])return;array.Add(pkABV);}
}   // namespace ns_NiUnionBV_AddBoundingVolume

// @f4 0x141bf2270  gamebryo/corelibs/nicollision/NiUnionBV.cpp:81
namespace ns_NiUnionBV_RemoveAllBoundingVolumes {
struct NiUnionBV {
    uint8_t unk00[0x10];
    void** m_kBoundingVolume_m_pBase;
    uint8_t unk18[2];
    uint16_t m_kBoundingVolume_m_usSize;
    uint8_t unk1c[2];
};

extern "C" void NiUnionBV_RemoveAllBoundingVolumes(NiUnionBV* self)
{
    uint16_t si = 0;
    uint32_t di = si;
    if (si < self->m_kBoundingVolume_m_usSize) {
        do {
            void* rcx = self->m_kBoundingVolume_m_pBase[di];
            if (rcx != nullptr) {
                void** rax = *static_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(rax[2])(rcx, 1);
            }
            ++di;
        } while (di < self->m_kBoundingVolume_m_usSize);
    }
    uint16_t dx = si;
    if (si < self->m_kBoundingVolume_m_usSize) {
        do {
            uint16_t cx = dx;
            ++dx;
            self->m_kBoundingVolume_m_pBase[cx] = nullptr;
        } while (dx < self->m_kBoundingVolume_m_usSize);
    }
    *reinterpret_cast<uint32_t*>(&self->m_kBoundingVolume_m_usSize) = si;
}
}   // namespace ns_NiUnionBV_RemoveAllBoundingVolumes

// @f4 0x141bf22f0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:155
namespace ns_NiUnionBV_UpdateWorldData {

// src: modding community (Gamebryo NiBoundingVolume: UpdateWorldData is slot 5)
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void SaveBinary();
    virtual void Unk02();
    virtual void Type();
    virtual void WhichObjectIntersect();
    virtual void UpdateWorldData(const NiBoundingVolume& model, const NiTransform& world);
};

// src: RTTI (.?AVNiUnionBV@@); fields from this function, names from the modding community (Gamebryo)
class NiUnionBV {
public:
    virtual ~NiUnionBV();

    void* unk08;
    NiBoundingVolume** volumes;  // 10 (array storage)
    uint16_t m_kBoundingVolume_m_usMaxSize;
    uint16_t volumeCount;        // 1A
};

// src: modding community (NiBoundingVolume::UpdateWorldData, slot 5, here NiUnionBV's) and RTTI. Each member volume
// is moved into world space from the matching member of the model union.
void UpdateWorldData(NiUnionBV* bv, const NiUnionBV& kModelABV, const NiTransform& kWorld)
{
    for (uint32_t i = 0; i < bv->volumeCount; ++i) {
        bv->volumes[i]->UpdateWorldData(*kModelABV.volumes[i], kWorld);
    }
}
}   // namespace ns_NiUnionBV_UpdateWorldData

// @f4 0x141bf24c0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:104
namespace ns_NiUnionBV_Copy {
// NiUnionBV::Copy
// src: PDB 1.10.155 (Bethesda Fallout4.pdb) - NiUnionBV.obj; RTTI vtable slot 8 (+0x40).
// This function copies bounding volumes from another union bounding volume into this one.

// Forward declarations / class definitions matching PDB 1.10.155 layout

class NiBoundingVolume {
public:
    // vtable layout (src: PDB 1.10.155 NiBoundingVolume_vtbl)
    virtual void LoadBinary(void* kStream);                    // slot 0
    virtual void SaveBinary(void* kStream);                    // slot 1
    virtual ~NiBoundingVolume();                               // slot 2
    virtual int Type();                                        // slot 3  (+0x18)
    virtual unsigned int WhichObjectIntersect();               // slot 4
    virtual void UpdateWorldData(const NiBoundingVolume* kSource, const void* kXform); // slot 5
    virtual NiBoundingVolume* Create();                        // slot 6  (+0x30)
    virtual NiBoundingVolume* Clone();                         // slot 7
    virtual void Copy(NiBoundingVolume* kSource);        // slot 8  (+0x40)
    virtual bool operator==(const NiBoundingVolume* kSource);  // slot 9
    virtual bool operator!=(const NiBoundingVolume* kSource);  // slot 10
};

// NiTArray for NiBoundingVolume* - layout from PDB 1.10.155 NiTArray
// src: PDB 1.10.155
struct NiTArray_NiBoundingVolumePtr {
    void* vftable;                          // +0x00
    NiBoundingVolume** m_pBase;             // +0x08
    unsigned short m_usMaxSize;             // +0x10
    unsigned short m_usSize;                // +0x12
    unsigned short m_usESize;               // +0x14
    // padding to 0x18
};

class __declspec(align(8)) NiUnionBV : public NiBoundingVolume {
public:
    NiTArray_NiBoundingVolumePtr m_kBoundingVolume;   // +0x08
    unsigned int m_uiWhichObjectIntersect;            // +0x20

    // Explicitly redeclare Copy from base to ensure vtable resolution
    virtual void Copy(NiBoundingVolume* kSource);
};

// External functions (src: DECLS.txt / HINTS.txt)
void NiUnionBV_RemoveAllBoundingVolumes(void* thisPtr);  // NiUnionBV::RemoveAllBoundingVolumes
void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(void* arrayPtr, unsigned int count);  // NiTArray::SetSize

// Target function
void NiUnionBV::Copy(NiBoundingVolume* kABV)
{
    if (kABV->Type() == 4)  // Union type (src: PDB 1.10.155)
    {
        NiUnionBV* pkUnion = static_cast<NiUnionBV*>(kABV);

        // Remove existing bounding volumes
        NiUnionBV_RemoveAllBoundingVolumes(this);

        // Resize this's array to match source's size
        NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(&this->m_kBoundingVolume, pkUnion->m_kBoundingVolume.m_usSize);

        // Copy each bounding volume
        for (unsigned int i = 0; i < pkUnion->m_kBoundingVolume.m_usSize; ++i)
        {
            NiBoundingVolume* pkABV = pkUnion->m_kBoundingVolume.m_pBase[i];
            NiBoundingVolume* pkNew = pkABV->Create();
            pkNew->Copy(pkABV);

            // Inline SetAt logic from NiTArray::SetAt
            if (i >= this->m_kBoundingVolume.m_usSize)
            {
                this->m_kBoundingVolume.m_usESize++;
                this->m_kBoundingVolume.m_usSize = i + 1;
            }
            else if (this->m_kBoundingVolume.m_pBase[i] == nullptr)
            {
                this->m_kBoundingVolume.m_usESize++;
            }
            this->m_kBoundingVolume.m_pBase[i] = pkNew;
        }
    }
}
}   // namespace ns_NiUnionBV_Copy

// @f4 0x141bf25a0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:337
namespace ns_NiUnionBV_Clone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for NiUnionBV (src: RTTI); its copy constructor is NiUnionBV_ctor.
class NiUnionBV
{
public:
    NiUnionBV(const NiUnionBV& other) throw();
    virtual ~NiUnionBV();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

NiUnionBV* NiUnionBV_Clone(const NiUnionBV* source)
{
    return new NiUnionBV(*source);
}
}   // namespace ns_NiUnionBV_Clone

// @f4 0x141bf2600  gamebryo/corelibs/nicollision/NiUnionBV.cpp:127
namespace ns_NiUnionBV_operator_eq {
struct NiBoundingVolume
{
    virtual void LoadBinary();
    virtual void SaveBinary();
    virtual void unk08();
    virtual void Type();
    virtual void WhichObjectIntersect();
    virtual void UpdateWorldData();
    virtual void Create();
    virtual void Clone();
    virtual void Copy();
    virtual void unk24();
    virtual bool IsDifferent(NiBoundingVolume* pkOther);
};

struct BoundingVolumeList
{
    NiBoundingVolume** m_ppkBase;
    unsigned short m_usUnk04;
    unsigned short m_usSize;

    NiBoundingVolume*& GetAt(unsigned int ui)
    {
        return m_ppkBase[ui];
    }
    unsigned short GetSize() const
    {
        return m_usSize;
    }
};

class UnionBoundingVolume
{
  public:
    virtual void LoadBinary();
    virtual void SaveBinary();
    virtual void unk08();
    virtual int GetType();

    bool Equals(UnionBoundingVolume* pkOther);

  protected:
    int m_unk04;
    BoundingVolumeList m_kUnsortedGeometryList;
};

// src: New Vegas niunionbv array comparison twin.
bool UnionBoundingVolume::Equals(UnionBoundingVolume* kABV)
{
    if (kABV->GetType() != 4)
        return false;
    if (m_kUnsortedGeometryList.GetSize() != kABV->m_kUnsortedGeometryList.GetSize())
        return false;
    for (unsigned int ui = 0; ui < m_kUnsortedGeometryList.GetSize(); ui++)
    {
        if (m_kUnsortedGeometryList.GetAt(ui)->IsDifferent(kABV->m_kUnsortedGeometryList.GetAt(ui)))
            return false;
    }
    return true;
}
}   // namespace ns_NiUnionBV_operator_eq

// @f4 0x141bf26b0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:149
namespace ns_NiUnionBV_operator_ne {
class NiUnionBV {
public:
    virtual void LoadBinary();
    virtual void SaveBinary();
    virtual void Slot02();
    virtual void Type();
    virtual void WhichObjectIntersect();
    virtual void UpdateWorldData();
    virtual void Create();
    virtual void Clone();
    virtual void Copy();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9 (a third class). Name unknown.
bool NiUnionBV_operator_ne(NiUnionBV* object)
{
    return !object->Slot09();
}
}   // namespace ns_NiUnionBV_operator_ne

// @f4 0x141bf26d0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:177
namespace ns_NiUnionBV_UnionOtherTestIntersect {
struct PredicateSearch
{
    char prefix[16];
    void** m_pp;
    char reserved[2];
    unsigned short m_cnt;
    char tailReserved[4];
    int m_found;
};
bool __cdecl NiBoundingVolume_TestIntersect(float, void*, void*, void*, void*);
bool __cdecl NiUnionBV_UnionOtherTestIntersect(float fTime, PredicateSearch* kABV0, void* kV0, void* kABV1, void* kV1)

{

    unsigned int i = 0;

    for (; i < kABV0->m_cnt; ++i)

    {

        void* e = kABV0->m_pp[i];

        if (NiBoundingVolume_TestIntersect(fTime, e, kV0, kABV1, kV1))

        {

            kABV0->m_found = (int)i;

            return true;

        }

    }

    return false;

}
}   // namespace ns_NiUnionBV_UnionOtherTestIntersect

// @f4 0x141bf2770  gamebryo/corelibs/nicollision/NiUnionBV.cpp:198
namespace ns_NiUnionBV_UnionUnionTestIntersect {
struct Item;

struct List
{
    char pad0[0x10];
    Item** data;   // 0x10
    char pad1[2];
    uint16_t count;          // 0x1a
    char pad2[4];
    uint32_t index;          // 0x20
    Item* Get(uint32_t n) const { return data[n]; }
};

bool NiBoundingVolume_TestIntersect(float f, Item* a, void* c, Item* b, void* e);

bool NiUnionBV_UnionUnionTestIntersect(float fTime, List* kABV0, void* kV0, List* kABV1, void* kV1)
{
    for (uint32_t i = 0; i < kABV0->count; ++i)
    {
        Item* a = kABV0->Get(i);
        for (uint32_t j = 0; j < kABV1->count; ++j)
        {
            if (NiBoundingVolume_TestIntersect(fTime, a, kV0, kABV1->Get(j), kV1))
            {
                kABV0->index = i;
                kABV1->index = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_NiUnionBV_UnionUnionTestIntersect

// @f4 0x141bf2840  gamebryo/corelibs/nicollision/NiUnionBV.cpp:229
struct Container{void* field00;void* field08;void** children;unsigned short field18,count;unsigned field1c;unsigned found;void* At(unsigned i) const {return children[i];}};bool NiBoundingVolume_TestTriIntersect(float,void*,void*,void*,void*,void*,void*);bool NiUnionBV_UnionTriTestIntersect(float time,Container* object,void* a,void* b,void* c,void* d,void* e){for(unsigned i=0;i<object->count;++i){if(NiBoundingVolume_TestTriIntersect(time,object->At(i),a,b,c,d,e)){object->found=i;return true;}}return false;}

// @f4 0x141bf2900  gamebryo/corelibs/nicollision/NiUnionBV.cpp:257
namespace ns_NiUnionBV_UnionOtherFindIntersect {
class NiBoundingVolume{public:virtual void Delete();static bool FindIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
class NiUnionBV:public NiBoundingVolume{public:void* arrayVT;NiBoundingVolume** children;unsigned short capacity,count,used,grow;mutable unsigned found;NiBoundingVolume* At(unsigned i)const{return children[i];}static bool UnionOtherFindIntersect(float,const NiBoundingVolume&,const NiPoint3&,const NiBoundingVolume&,const NiPoint3&,float&,NiPoint3&,bool,NiPoint3&,NiPoint3&);};
// src: PC_PDB_2019 0x141bf2900
bool NiUnionBV::UnionOtherFindIntersect(float fTime,const NiBoundingVolume& kABV0,const NiPoint3& kV0,const NiBoundingVolume& kABV1,const NiPoint3& kV1,float& fIntrTime,NiPoint3& kIntrPt,bool bCalcNormals,NiPoint3& kNormal0,NiPoint3& kNormal1){const NiUnionBV& object=static_cast<const NiUnionBV&>(kABV0);for(unsigned i=0;i<object.count;++i){if(NiBoundingVolume::FindIntersect(fTime,*object.At(i),kV0,kABV1,kV1,fIntrTime,kIntrPt,bCalcNormals,kNormal0,kNormal1)){object.found=i;return true;}}return false;}
}   // namespace ns_NiUnionBV_UnionOtherFindIntersect

// @f4 0x141bf29e0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:281
namespace ns_NiUnionBV_UnionUnionFindIntersect {
class NiBoundingVolume {
public:
    virtual void LoadBinary();
    static bool FindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiBVArray {
public:
    virtual void Slot0();
    NiBoundingVolume** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usGrowBy;
};

class NiUnionBV : public NiBoundingVolume {
public:
    static bool UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
        const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1);
    NiBVArray m_kBoundingVolume;
    unsigned int m_uiWhichObjectIntersect;
};

bool NiUnionBV::UnionUnionFindIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
    const NiBoundingVolume& kABV1, const NiPoint3& kV1, float& fIntrTime, NiPoint3& kIntrPt,
    bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiUnionBV& kUnion0 = (NiUnionBV&)kABV0;
    NiUnionBV& kUnion1 = (NiUnionBV&)kABV1;
    for (unsigned int i = 0; i < kUnion0.m_kBoundingVolume.m_usSize; i++) {
        NiBoundingVolume* pkBV0 = kUnion0.m_kBoundingVolume.m_pBase[i];
        for (unsigned int j = 0; j < kUnion1.m_kBoundingVolume.m_usSize; j++) {
            NiBoundingVolume* pkBV1 = kUnion1.m_kBoundingVolume.m_pBase[j];
            if (NiBoundingVolume::FindIntersect(fTime, *pkBV0, kV0, *pkBV1, kV1, fIntrTime, kIntrPt,
                bCalcNormals, kNormal0, kNormal1)) {
                kUnion0.m_uiWhichObjectIntersect = i;
                kUnion1.m_uiWhichObjectIntersect = j;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_NiUnionBV_UnionUnionFindIntersect

// @f4 0x141bf2af0  gamebryo/corelibs/nicollision/NiUnionBV.cpp:312
struct SearchNode;

struct ChildArray
{
    void* vtable;
    SearchNode** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    uint16_t GetSize() const { return size; }
    SearchNode* GetAt(uint32_t index) const { return data[index]; }
};

struct SearchNode
{
    void* vtable;
    ChildArray children;
    uint32_t foundIndex;
};

bool NiBoundingVolume_FindTriIntersect(float value, SearchNode* node, void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8, void* arg9, bool arg10, void* arg11, void* arg12);

bool NiUnionBV_UnionTriFindIntersect(float value, SearchNode* node, void* kV0, void* kVert0, void* kVert1, void* kVert2, void* kV1,
                   void* fIntrTime, void* kIntrPt, bool bCalcNormals, void* kNormal0, void* kNormal1)
{
    for (uint32_t i = 0; i < node->children.GetSize(); ++i)
    {
        if (NiBoundingVolume_FindTriIntersect(value, node->children.GetAt(i), kV0, kVert0, kVert1, kVert2, kV1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1))
        {
            node->foundIndex = i;
            return true;
        }
    }
    return false;
}

// @f4 0x141bf2bf0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_ctor {
// NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte NiBoundingVolume* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (src: RTTI)
extern const void* const NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>>(maxSize, growBy)
NiTArray_NiBoundingVolume* ConstructNiTArray_NiBoundingVolume(NiTArray_NiBoundingVolume* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_ctor

// @f4 0x141bf2c40  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_NiBoundingVolume_ctor {
// NiTPrimitiveArray<NiBoundingVolume*>, a NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiBoundingVolume {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>> base and of NiTPrimitiveArray<NiBoundingVolume*> (src: RTTI)
extern const void* const NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable[];
extern const void* const NiTPrimitiveArray_NiBoundingVolume_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiBoundingVolume*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiBoundingVolume* ConstructNiTPrimitiveArray_NiBoundingVolume(NiTPrimitiveArray_NiBoundingVolume* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_NiBoundingVolume_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_NiBoundingVolume_ctor

// @f4 0x141bf2dd0
namespace ns_NiTArray_scalar_deleting_dtor_NiBoundingVolume {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_NiBoundingVolume(void** self, uint32_t flags) {
    self[0] = NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiBoundingVolume

// @f4 0x141bf2e40
namespace ns_NiTPrimitiveArray_NiBoundingVolume_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiFree_NiMemoryDefines(void* allocation) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);


template <class T, class Allocator>
class NiTArray
{
    T* elements;

public:
    virtual ~NiTArray() throw() { NiFree_NiMemoryDefines(elements); }
    NiTArray* NiTPrimitiveArray_NiBoundingVolume_scalar_deleting_dtor(uint32_t flags);
};

template <>
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >*
NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*> >::NiTPrimitiveArray_NiBoundingVolume_scalar_deleting_dtor(uint32_t flags)
{
    this->NiTArray::~NiTArray();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiTPrimitiveArray_NiBoundingVolume_scalar_deleting_dtor

// @f4 0x141bf2eb0
namespace ns_NiUnionBV_scalar_deleting_dtor {
// src: FNV hash-container lifetime reference; target vtable data and allocator bindings.
extern const unsigned char NiUnionBV_vftable[];
extern const unsigned char NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable[];
extern const unsigned char NiBoundingVolume_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);void NiFree_NiMemoryDefines(void*);
struct NiUnionBV{const void* vptr;const void* secondary;void* table;void NiUnionBV_RemoveAllBoundingVolumes();NiUnionBV* NiUnionBV_scalar_deleting_dtor(unsigned);};
NiUnionBV* NiUnionBV::NiUnionBV_scalar_deleting_dtor(unsigned flags){vptr=NiUnionBV_vftable;NiUnionBV_RemoveAllBoundingVolumes();void* data=table;secondary=NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_vftable;NiFree_NiMemoryDefines(data);vptr=NiBoundingVolume_vftable;if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_NiUnionBV_scalar_deleting_dtor

// @f4 0x141bf2f30  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_AddFirstEmpty_NiBoundingVolume {
struct Array{void* vtable;void** data;unsigned short capacity,end,count,grow;void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(unsigned);void Set(unsigned i,void* const& value){if(i>=end){end=(unsigned short)(i+1);if(value)++count;}else if(value){if(!data[i])++count;}else if(data[i])--count;data[i]=value;}unsigned NiTArray_AddFirstEmpty_NiBoundingVolume(void* const&);};
unsigned Array::NiTArray_AddFirstEmpty_NiBoundingVolume(void* const& value){void* element=value;if(!element)return 0xffffffffu;unsigned short i;for(i=0;i<end;++i){if(!data[i]){data[i]=element;++count;return i;}}unsigned n=end;if(n>=capacity)NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(n+grow);Set(n,value);return n;}
}   // namespace ns_NiTArray_AddFirstEmpty_NiBoundingVolume

// @f4 0x141bf30e0  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt {
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt(unsigned,void* const&);};
void Array::NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt(unsigned uiIndex,void* const& element){if(uiIndex>=size){size=(unsigned short)(uiIndex+1);if(element)++occupied;}else if(element){if(!data[uiIndex])++occupied;}else if(data[uiIndex])--occupied;data[uiIndex]=element;}
}   // namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt

// @f4 0x141bf3150  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAtGrow {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(Object* object, uint32_t index);
void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAtGrow(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(object, object->offset + uiIndex);
    }
    NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetAtGrow

// @f4 0x141bf31a0  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc_uint64(size_t size);
void NiFree_NiMemoryDefines(void* memory);

void NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize(PointerArray* array, uint16_t uiMaxSize)
{
    if (uiMaxSize == array->capacity)
        return;

    if (uiMaxSize < array->size)
    {
        for (uint16_t i = uiMaxSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = uiMaxSize;
    }

    void** oldData = array->data;
    array->capacity = uiMaxSize;

    if (uiMaxSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc_uint64(static_cast<size_t>(uiMaxSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_NiMemoryDefines(oldData);
}
}   // namespace ns_NiTArray_NiBoundingVolume_NiTMallocInterface_NiBoundingVolume_SetSize

// @f4 0x141bf3290  gamebryo/corelibs/nicollision/NiUnionBV.inl:17
class NiUnionBV;

unsigned int NiUnionBV_Type(const NiUnionBV*)
{
    return 4u;
}

// @f4 0x141bf32a0  gamebryo/corelibs/nicollision/NiUnionBV.inl:36
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int NiUnionBV_WhichObjectIntersect(const UnknownRecord* record)
{
    return record->unk20;
}

// src/f4staging/f4blk_140080000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14008c080
namespace f4m_14008c080 {
extern void* FUN_1400436a0(void*, uint8_t);

uint8_t FUN_14008c080(void* self)
{
    void* p = FUN_1400436a0(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 0) & 1;
    }
    return result;
}
}   // namespace f4m_14008c080

// @f4 0x14008c0b0
namespace f4m_14008c0b0 {
extern void* FUN_1400436a0(void*, uint8_t);

void FUN_14008c0b0(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = FUN_1400436a0(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x1;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfe;
    }
}
}   // namespace f4m_14008c0b0

// @f4 0x14008c0f0
namespace f4m_14008c0f0 {
extern void* FUN_1400436a0(void*, uint8_t);

uint8_t FUN_14008c0f0(void* self)
{
    void* p = FUN_1400436a0(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 1) & 1;
    }
    return result;
}
}   // namespace f4m_14008c0f0

// @f4 0x14008c120
namespace f4m_14008c120 {
extern void* FUN_1400436a0(void*, uint8_t);

void FUN_14008c120(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = FUN_1400436a0(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x2;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfd;
    }
}
}   // namespace f4m_14008c120

// @f4 0x14008c160
namespace f4m_14008c160 {
extern void* FUN_1400436a0(void*, uint8_t);

uint8_t FUN_14008c160(void* self)
{
    void* p = FUN_1400436a0(self, 0x36);
    uint8_t result = 0;
    if (p) {
        uint8_t v = *(uint8_t*)((char*)p + 0x18);
        result = (v >> 2) & 1;
    }
    return result;
}
}   // namespace f4m_14008c160

// @f4 0x14008c190
namespace f4m_14008c190 {
extern void* FUN_1400436a0(void*, uint8_t);

void FUN_14008c190(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = FUN_1400436a0(self, 0x36);
    if (p) {
        if (v)
            *(uint8_t*)((char*)p + 0x18) |= 0x4;
        else
            *(uint8_t*)((char*)p + 0x18) &= 0xfb;
    }
}
}   // namespace f4m_14008c190

// @f4 0x14008c1d0
namespace f4m_14008c1d0 {
extern void* FUN_1400436a0(void*, uint8_t);

void FUN_14008c1d0(void* self, uint8_t value)
{    uint8_t v = value;
    void* p = FUN_1400436a0(self, 0x36);
    if (p)
        *(uint8_t*)((char*)p + 0x18) = v;
}
}   // namespace f4m_14008c1d0

// @f4 0x14008c200
namespace f4m_14008c200 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008c200(void* a)
{
    void* p = FUN_1400436a0(a, 0x37);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace f4m_14008c200

// @f4 0x14008c480
namespace f4m_14008c480 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object*);
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x1b];
    int m34; // +0x34
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void* vf51();
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};


void* FUN_14000a3b0(Object*, void*);
void* FUN_14000ab60(void*, Object*);
unsigned char FUN_140023f30(void*, unsigned char);
Object4* FUN_1400436a0(void*, unsigned char);
Object5* FUN_140152c90(int);
Object6* FUN_140411410(void*, void*);

void FUN_14008c480(void* apThis, Object* arspOutRef)
{
    int tmp;
    if (arspOutRef->m0 != 0)
    {
        Object3* value = (Object3*)&arspOutRef->m0->m20;
        arspOutRef->m0 = 0;
        long result = _InterlockedExchangeAdd((long*)&value->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            value->vf1(arspOutRef);
        }
    }
    Object4* result3 = (Object4*)(FUN_1400436a0(apThis, 0xac));
    void* value19 = 0;
    if (result3 != 0)
    {
        FUN_14000ab60(&result3->m18, arspOutRef);
        void* value17 = 0;
        Object7* value18 = (Object7*)&result3->m18;
        if (arspOutRef->m0 == 0)
        {
            unsigned char result5 = FUN_140023f30(apThis, 0xb3);
            void* value15 = 0;
            Object7* value16 = (Object7*)&result3->m18;
            if (result5 != 0)
            {
                Object4* result6 = (Object4*)(FUN_1400436a0(apThis, 0xb3));
                Object5* result7 = (Object5*)FUN_140152c90(result6->m34);
                void* value10 = 0;
                if (result7 != 0)
                {
                    void* result8 = result7->vf51();
                    value10 = result8;
                }
                FUN_14000a3b0(arspOutRef, value10);
                Object7* value14 = (Object7*)&result3->m18;
                if (arspOutRef->m0 != 0)
                {
                    Object6* result10 = (Object6*)(FUN_140411410(arspOutRef->m0, &tmp));
                    Object7* sub = (Object7*)&result3->m18;
                    sub->m0 = result10->m0;
                    value14 = sub;
                }
                value15 = value10;
                value16 = value14;
            }
            value17 = value15;
            value18 = value16;
        }
        value19 = value17;
    }
}
}   // namespace f4m_14008c480

// @f4 0x14008c660
namespace f4m_14008c660 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008c660(void* a)
{
    void* p = FUN_1400436a0(a, 0xad);
    if (p)
        return (char*)p + 0x60;
    return nullptr;
}
}   // namespace f4m_14008c660

// @f4 0x14008c690
namespace f4m_14008c690 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// Extra data type 0xAD: the initial transform of an attach node. Its class name is not known; it holds one transform.
class ExtraAttachNodeTransform : public BSExtraData
{
public:
    NiTransform kTransform;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;
    bool GetAttachNodeInitialTransform(NiTransform& arOutTrans) const;
};

// src: PC_PDB_2019 0x14008c690
bool ExtraDataList::GetAttachNodeInitialTransform(NiTransform& arOutTrans) const
{
    ExtraAttachNodeTransform* pExtra = static_cast<ExtraAttachNodeTransform*>(GetExtraData(0xad));
    if (pExtra)
    {
        if (pExtra->kTransform.m_fScale <= 0.0f)
            return false;
        arOutTrans = pExtra->kTransform;
        return true;
    }
    return false;
}
}   // namespace f4m_14008c690

// @f4 0x14008ca60
namespace f4m_14008ca60 {
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* FUN_1400436a0(void* aList, unsigned char aType);
// BSSimpleList<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Remove  // src: PDB 1.10.155
extern void FUN_1400b4530(void* aList, void* aItem, void* aPos, void* aBefore);

struct BSUntypedPointerHandle_21_5
{
    unsigned int iBits;
};

struct BSPointerHandle_TESObjectREFR : BSUntypedPointerHandle_21_5
{
};

// Saves the thread-local marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x5e; }
};

// ExtraDataList::RemoveAttachRefChild  // src: PC_PDB_2019 0x14008ca60
void FUN_14008ca60(void* aThis, BSPointerHandle_TESObjectREFR* ahChild)
{
    Marker marker;

    if (ahChild->iBits != 0)
    {
        void* extra = FUN_1400436a0(aThis, 0xAD);
        if (extra != nullptr)
            FUN_1400b4530((char*)extra + 0x60, ahChild, nullptr, nullptr);
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_14008ca60

// @f4 0x14008cae0
namespace f4m_14008cae0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

struct Out { uint32_t v; };

Out* FUN_14008cae0(void* a, Out* out)
{
    out->v = 0;
    void* p = FUN_1400436a0(a, 0x38);
    if (p)
        out->v = *(uint32_t*)((char*)p + 0x18);
    return out;
}
}   // namespace f4m_14008cae0

// @f4 0x14008cc40
namespace f4m_14008cc40 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14008cc40(void* a)
{
    void* p = FUN_1400436a0(a, 0x39);
    if (p)
        return (char*)p + 0x18;
    return nullptr;
}
}   // namespace f4m_14008cc40

// @f4 0x14008cc70
namespace f4m_14008cc70 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kDroppedItemList type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveDroppedItemListExtraData(ExtraDataList* list)
{
    const unsigned char droppedItemListType = 0x39;
    return FUN_140043ea0(list, droppedItemListType);
}
}   // namespace f4m_14008cc70

// @f4 0x14008cc80
namespace f4m_14008cc80 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;

// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

struct BSUntypedPointerHandle {
    unsigned int iBits;
};

template <class T>
struct BSSimpleList {
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// Extra data record 0x39: the list of items this reference has dropped.  // src: PDB 1.10.155
struct ExtraDroppedItemList : BSExtraData {
    BSSimpleList<BSUntypedPointerHandle> DroppedItemList;
};

// ExtraDataList::GetExtraData  // src: PDB 1.10.155
extern void* FUN_1400436a0(void* aList, unsigned char aType);
// ExtraDataList::AddExtra  // src: PDB 1.10.155
extern void FUN_140042fa0(void* aList, void* aExtra);
// ExtraDroppedItemList::ExtraDroppedItemList  // src: PDB 1.10.155
extern void* FUN_1400bc9c0(void* aMemory);
// TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern BSUntypedPointerHandle* FUN_140411410(void* aRef, BSUntypedPointerHandle* aResult);
// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker {
    int saved;
    Marker()
        : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 0x5e;
    }
};

// FUN_14008cc80 - ExtraDataList::AddDroppedItem  // src: PDB 1.10.155
void FUN_14008cc80(void* aList, void* apItem)
{
    Marker marker;

    if (apItem != nullptr) {
        ExtraDroppedItemList* extra = (ExtraDroppedItemList*)FUN_1400436a0(aList, 0x39);
        if (extra == nullptr) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
            if (memory)
                extra = (ExtraDroppedItemList*)FUN_1400bc9c0(memory);
            else
                extra = nullptr;
            FUN_140042fa0(aList, extra);
        }

        BSUntypedPointerHandle handle;
        BSUntypedPointerHandle* pHandle = FUN_140411410(apItem, &handle);
        BSSimpleList<BSUntypedPointerHandle>* pList = &extra->DroppedItemList;

        for (BSSimpleList<BSUntypedPointerHandle>* pNode = pList; pNode != nullptr; pNode = pNode->m_pkNext) {
            if (pNode->m_item.iBits == pHandle->iBits)
                goto done;
        }

        pHandle = FUN_140411410(apItem, &handle);
        if (pHandle->iBits != 0) {
            if (pList->m_item.iBits != 0) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                void* memory10 = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                BSSimpleList<BSUntypedPointerHandle>* pNew;
                if (memory10 != nullptr) {
                    // The new node takes over the old head item; the link below sets its next pointer.
                    pNew = (BSSimpleList<BSUntypedPointerHandle>*)memory10;
                    BSUntypedPointerHandle& newItem = pNew->m_item;
                    BSSimpleList<BSUntypedPointerHandle>*& newNext = pNew->m_pkNext;
                    newItem = pList->m_item;
                    newNext = nullptr;
                } else {
                    pNew = nullptr;
                }
                pNew->m_pkNext = pList->m_pkNext;
                pList->m_pkNext = pNew;
                pList->m_item.iBits = pHandle->iBits;
            } else {
                pList->m_item.iBits = pHandle->iBits;
            }
        }
    }

done:
    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_14008cc80

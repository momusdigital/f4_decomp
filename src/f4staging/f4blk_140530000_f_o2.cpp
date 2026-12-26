// src/f4staging/f4blk_140530000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include "TESForm.h"

// @f4 0x14053f000
namespace f4m_14053f000 {
struct VisitedItem3f000;

// The visitor call for one element; it returns 1 to go on.
int FUN_140539240(void* a_visitor, VisitedItem3f000** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3f000
{
	void*               unk00;       // 00
	VisitedItem3f000**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3f000** begin() { return empty() ? 0 : m_data; }
	VisitedItem3f000** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_14053f000(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3f000::FUN_14053f000(void* a_visitor)
{
	int result = 1;
	for (VisitedItem3f000*& item : *this) {
		result = FUN_140539240(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_14053f000

// @f4 0x14053f070
namespace f4m_14053f070 {
int FUN_1405353a0(void* visitor, void* item);

struct ItemList_14053f070
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int FUN_14053f070(ItemList_14053f070* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1405353a0(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14053f070

// @f4 0x14053f0e0
namespace f4m_14053f0e0 {
struct Item_14053f0e0 {
    unsigned char pad00[0x8c];
    uint16_t usCount;
};

class Target_14053f0e0;

class Resolver_14053f0e0 {
public:
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30();
    virtual Target_14053f0e0* Get(uint32_t auiType, Item_14053f0e0* apItem);
};

class Source_14053f0e0 {
public:
    virtual ~Source_14053f0e0();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual Resolver_14053f0e0* GetResolver();
};

struct Context_14053f0e0 {
    Source_14053f0e0* pSource;
    void* pData;
};

struct ItemArray_14053f0e0 {
    Item_14053f0e0** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;

    Item_14053f0e0** begin() const
    {
        Item_14053f0e0** pFirst = 0;
        if (uiSize)
            pFirst = pData;
        return pFirst;
    }
    Item_14053f0e0** end() const
    {
        Item_14053f0e0** pLast = 0;
        if (uiSize)
            pLast = pData + uiSize;
        return pLast;
    }
};

void FUN_140544eb0(Target_14053f0e0* apTarget, Context_14053f0e0* apContext, void* apData, Item_14053f0e0*** apppItem);

// src: PC_PDB_2019 0x14053f0e0
int FUN_14053f0e0(ItemArray_14053f0e0* apArray, Context_14053f0e0* apContext)
{
    Item_14053f0e0** pIter = apArray->begin();
    Item_14053f0e0** pEnd = apArray->end();
    for (; pIter != pEnd; ++pIter) {
        Item_14053f0e0* pItem = *pIter;
        if (pItem && pItem->usCount) {
            Item_14053f0e0** pCurrent = pIter;
            Target_14053f0e0* pTarget = apContext->pSource->GetResolver()->Get(0xa3, *pIter);
            FUN_140544eb0(pTarget, apContext, apContext->pData, &pCurrent);
        }
    }
    return 1;
}
}   // namespace f4m_14053f0e0

// @f4 0x14053f180
namespace f4m_14053f180 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

void FUN_14053f0e0(Object* object);

void FUN_14053f180(Object* object)
{
    ++object->unknown018;
    FUN_14053f0e0(object);
    --object->unknown018;
}
}   // namespace f4m_14053f180

// @f4 0x14053f1b0
namespace f4m_14053f1b0 {
struct Target
{
    uint8_t unknown000[0x18];
    uint8_t counter;
};

struct Owner
{
    virtual void* unknown000() = 0;
    virtual void* unknown008() = 0;
    virtual void* unknown010() = 0;
    virtual void* unknown018() = 0;
    virtual void* unknown020() = 0;
    virtual void* unknown028() = 0;
    virtual void* unknown030() = 0;
    virtual Target* unknown038() = 0;
};

void FUN_14053f0e0(Target* target, void* context);

void FUN_14053f1b0(Owner* object, void* context)
{
    Target* target = object->unknown038();
    if (target != NULL)
    {
        ++target->counter;
        FUN_14053f0e0(target, context);
        --target->counter;
    }
}
}   // namespace f4m_14053f1b0

// @f4 0x14053f270
namespace f4m_14053f270 {
class Element;

extern "C" void FUN_140545fb0(Element* element, void* object);

class ObjectArray
{
public:
    uint32_t FUN_14053f270(void* const& object);

    uint8_t unknown000[0x58];
    Element** items;
    uint8_t unknown060[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_14053f270(void* const& object)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
        FUN_140545fb0(*element, object);
    return 1;
}
}   // namespace f4m_14053f270

// @f4 0x14053f2d0
namespace f4m_14053f2d0 {
struct GridEntry_14053f2d0
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_14053f2d0** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_140540230(GridEntry_14053f2d0* entry, void* target);

int FUN_14053f2d0(Grid* grid, void** target, GridEntry_14053f2d0* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_14053f2d0* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_140540230(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_14053f2d0

// @f4 0x14053f380
namespace f4m_14053f380 {
struct GridEntry_14053f380
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry_14053f380** FUN_1401d2d00(Grid* grid, unsigned int x, unsigned int y);
int FUN_1405402d0(GridEntry_14053f380* entry, void* target);

int FUN_14053f380(Grid* grid, void** target, GridEntry_14053f380* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry_14053f380* entry = *FUN_1401d2d00(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = FUN_1405402d0(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_14053f380

// @f4 0x14053f430
namespace f4m_14053f430 {
// FUN_14053f430: visits every attached cell of a square grid, row by row, until the visitor
// asks to stop. When a_start is given, cells before it are skipped. Returns the visitor's
// last answer, 1 meaning continue.

struct GridCell
{
    unsigned char pad00[0x44];
    unsigned char state;
};

struct CellGrid
{
    unsigned char pad00[0x10];
    unsigned int dimension;
};

GridCell** FUN_1401d2d00(CellGrid* a_grid, unsigned int a_x, unsigned int a_y);
int FUN_1405403c0(GridCell* a_cell, void* a_visitor);

int FUN_14053f430(CellGrid* a_grid, void** a_visitor, GridCell* a_start)
{
    int result = 1;
    for (unsigned int x = 0; x < a_grid->dimension && result == 1; ++x) {
        for (unsigned int y = 0; y < a_grid->dimension && result == 1; ++y) {
            GridCell* cell = *FUN_1401d2d00(a_grid, x, y);
            if (cell && cell->state == 8) {
                if (a_start) {
                    if (a_start != cell) {
                        continue;
                    }
                    a_start = 0;
                }
                result = FUN_1405403c0(cell, *a_visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14053f430

// @f4 0x14053f4e0
namespace f4m_14053f4e0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_14053f4e0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14053f4e0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14053f4e0

// @f4 0x14053f5d0
namespace f4m_14053f5d0 {
struct Triple_14053f5d0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Request_14053f5d0
{
    Request_14053f5d0(void** ref, const Triple_14053f5d0* t) throw()
        : firstRef(ref), a(t->a), b(t->b), c(t->c) {}
    void** firstRef;
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Node_14053f5d0
{
    char pad00[0x20];
    uint32_t value;             // 0x20
};

struct Target_14053f5d0
{
    void* first;                // 0x00
    Node_14053f5d0* node;       // 0x08
};

struct Entry_14053f5d0
{
    uint32_t count;             // 0x00
    uint32_t pad04;
    void* first;                // 0x08
};

struct Visitor_14053f5d0
{
    Target_14053f5d0* target;   // 0x00
    Triple_14053f5d0* triple;   // 0x08
};

void FUN_140540610(Target_14053f5d0* target, const Request_14053f5d0& request) throw();

struct List_14053f5d0
{
    uint32_t FUN_14053f5d0(Visitor_14053f5d0* visitor);

    void* pad00;
    Entry_14053f5d0** data;     // 0x08
    uint32_t size;              // 0x10
};

uint32_t List_14053f5d0::FUN_14053f5d0(Visitor_14053f5d0* visitor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < size; ++i)
    {
        Entry_14053f5d0* entry = data[i];
        if (!entry)
            continue;
        uint32_t count = entry->count;
        Target_14053f5d0* target = visitor->target;
        target->first = entry->first;
        Node_14053f5d0* node = target->node;
        if (node)
            node->value = count < 1 ? 1 : count;
        target = visitor->target;
        Triple_14053f5d0* triple = visitor->triple;
        void* first = target->first;
        if (!first)
            continue;
        FUN_140540610(target, Request_14053f5d0(&first, triple));
    }
    return result;
}
}   // namespace f4m_14053f5d0

// @f4 0x14053f6a0
namespace f4m_14053f6a0 {
void FUN_1405404a0(__int64, __int64, int);

int FUN_14053f6a0(__int64 a0, __int64 a1)
{
    struct { __int64 q[4]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1019;
    __int64 v1020;
    __int64 v1021;
    int v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1039;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (unsigned int)(v1007);
    if ((unsigned int)*(int*)((char*)((__int64)(a0)) + 16) > v1010) {
        v1011 = (unsigned int)(v1007 + (unsigned int)1);
        do {
            v1012 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            v1013 = (unsigned int)(v1010);
            v1014 = (__int64)(*(__int64*)((char*)(v1012) + (v1013)*8));
            if (v1014 != (__int64)0) {
                v1015 = (unsigned int)(*(int*)((char*)(v1014)));
                v1016 = (__int64)(*(__int64*)((char*)(v1008)));
                v1017 = (__int64)(*(__int64*)((char*)(v1014) + 8));
                *(__int64*)((char*)(v1016)) = (__int64)(v1017);
                v1018 = (__int64)(*(__int64*)((char*)(v1016) + 8));
                if (v1018 != (__int64)0) {
                    v1019 = (unsigned int)((v1015 < v1011) ? v1011 : v1015);
                    *(int*)((char*)(v1018) + 32) = (int)(v1019);
                }
                v1020 = (__int64)(*(__int64*)((char*)(v1008) + 8));
                v1021 = (__int64)(*(__int64*)((char*)(v1008)));
                v_lh0 = (int)(v1007);
                v1022 = (__int64)(*(__int64*)((char*)(v1020)));
                v1023 = (__int64)(*(__int64*)((char*)(v1020) + 8));
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1021);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1023);
                v1024 = (__int64)((__int64)&v_lh0);
                v1025 = (__int64)((__int64)&lframe);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1024);
                FUN_1405404a0((__int64)(v1021), (__int64)(v1025), (int)((int)(v1013)));
            }
            v1010 = (unsigned int)(v1010 + (unsigned int)1);
        } while (v1010 < (unsigned int)*(int*)((char*)(v1009) + 16));
        v1039 = (unsigned int)(v1011);
    } else {
        v1039 = (unsigned int)((int)1);
    }
    return (int)((int)(v1039));
}
}   // namespace f4m_14053f6a0

// @f4 0x14053f760
namespace f4m_14053f760 {
struct Object_14053f760
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual uint32_t GetType();
};

struct Bucket_14053f760
{
    Object_14053f760** data;   // 0x00
    uint32_t capacity;         // 0x08
    uint32_t pad0C;
    uint32_t size;             // 0x10
    uint32_t pad14;

    Object_14053f760** begin() { return size == 0 ? 0 : data; }
    Object_14053f760** end() { return size == 0 ? 0 : data + size; }
};

struct Table_14053f760
{
    char pad[0x68];
    Bucket_14053f760 buckets[1];

    void FUN_14053f760(int index, uint32_t* count);
};

struct Manager_14053f760
{
    bool FUN_140e10890(Object_14053f760* obj);
};
extern Manager_14053f760* DAT_145aa4388;

void Table_14053f760::FUN_14053f760(int index, uint32_t* count)
{
    Bucket_14053f760& bucket = buckets[index];
    Object_14053f760** it = bucket.begin();
    Object_14053f760** last = bucket.end();
    for (; it != last; ++it)
    {
        Object_14053f760* obj = *it;
        if (obj)
        {
            uint32_t type = obj->GetType();
            if ((type & 0xfffffffc) == 0 && type != 1)
            {
                if (DAT_145aa4388->FUN_140e10890(obj))
                    ++*count;
            }
        }
    }
}
}   // namespace f4m_14053f760

// @f4 0x14053f800
namespace f4m_14053f800 {
// src: PC_PDB_2019 declaration of ForEachFormOfType.
enum ENUM_FORM_ID : int;

class TESFile;
class TESObjectList;
class BaseFormComponent;
struct BGSHotloadCompletedEvent;

// src: modding community (form layout and editor ID accessor).
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void CopyComponent(BaseFormComponent* source);

    // Unidentified virtual methods preceding the editor ID accessor.
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual void UnknownVirtual0B();
    virtual void UnknownVirtual0C();
    virtual void UnknownVirtual0D();
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();

    virtual const char* GetFormEditorID() const;

private:
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: reasoned names for the global's editor ID storage and numeric value.
class TESGlobal : public TESForm
{
public:
    struct EditorID
    {
        const char* text;
        uint16_t length;
        uint16_t capacity;
    };

    EditorID editorID;
    float value;
};

// src: PC_PDB_2019 callee and singleton.
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
const char* BSstristr(const char* text, const char* search); // src: PC_PDB_2019 callee.

// src: modding community (array layout).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    // src: reasoned name for traversal over the contiguous array.
    class const_iterator
    {
    public:
        explicit const_iterator(const T* current = nullptr) : current(current) {}

        const T& operator*() const { return *current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const_iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        const T* current;
    };

    const_iterator begin() const
    {
        const T* first = nullptr;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last = nullptr;
        if (size)
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }
};

// src: modding community (event source layout).
template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource
{
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

// src: RTTI (static-buffer singleton base hierarchy).
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Operations>
struct BSTSDMTraits : Operations
{
};

template <class Traits>
struct BSTSingletonSDMBase : Traits
{
};

template <class T, template <class> class Operations>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Operations<T>>>
{
};

// src: PC_PDB_2019 class layout.
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
public:
    template <class Function>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Function& arFunc);

private:
    // The singleton base has a distinct address after the event source.
    BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> singleton;
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

namespace
{
    // src: PC_PDB_2019 (functor name), reasoned name for the search filter.
    struct ShowGlobalHelp
    {
        const char* filter;

        void operator()(TESForm* form) const
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && filter && BSstristr(global->GetFormEditorID(), filter))
            {
                ConsoleLog* console = DAT_1458e0ae0;
                console->PrintLine("%s = %0.2f", global->GetFormEditorID(), global->value);
            }
        }
    };
}

// src: PC_PDB_2019 0x14053f800
template <>
void TESDataHandler::ForEachFormOfType<ShowGlobalHelp>(ENUM_FORM_ID aeType, ShowGlobalHelp& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
        arFunc(form);
}
}   // namespace f4m_14053f800

// @f4 0x14053f8e0
namespace f4m_14053f8e0 {
// src: PC_PDB_2019 0x14053f8e0
class TESForm;
struct ConsoleLog;

extern ConsoleLog* DAT_1458e0ae0;

class TESForm {
public:
    void** vtable;
    unsigned char reserved[0xc];
    unsigned int formID;
    static TESForm* GetFormByNumericID(unsigned int id);
};

struct ConsoleLog {
    void PrintLine(const char* format, ...);
};

int FormatTextBuffer(char* buffer, size_t size, const char* text, ...);

int FUN_140535f90(void* functor, unsigned int id, TESForm* form);

struct FormList {
    TESForm** data;
    unsigned __int64 reserved;
    unsigned int count;
};

struct TempFormList {
    unsigned int* data;
    unsigned __int64 reserved;
    unsigned int count;
};

struct lambda_b95d244fdf0a456e475bd4fd742e1768 {};

struct BGSListForm {
    unsigned char reserved[0x20];
    FormList ArrayOfForms;
    TempFormList* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;

    template <class Func>
    void ForEachIDAndItemInList(const Func& arFunc) const;
};

// src: PC_PDB_2019 0x14053f8e0
template <class Func>
void BGSListForm::ForEachIDAndItemInList(const Func& arFunc) const {
    int keepGoing = 1;
    for (unsigned int i = 0; i < ArrayOfForms.count && keepGoing == 1; ++i) {
        TESForm* form = ArrayOfForms.data[i];
        keepGoing = FUN_140535f90(const_cast<void*>(static_cast<const void*>(&arFunc)), form ? form->formID : 0, form);
    }
    if (pScriptAddedTempFormA && keepGoing == 1) {
        for (unsigned int j = 0; j < pScriptAddedTempFormA->count; ++j) {
            const unsigned int id = pScriptAddedTempFormA->data[j];
            TESForm* form = TESForm::GetFormByNumericID(id);
            char name[260];
            memset(name, 0, sizeof(name));
            if (form) {
                typedef void (__fastcall* GetNameFn)(TESForm*, char*, size_t);
                ((GetNameFn)form->vtable[0x1a])(form, name, sizeof(name));
            } else {
                FormatTextBuffer(name, sizeof(name), "<UNKNOWN TEMP FORM>");
            }
            DAT_1458e0ae0->PrintLine("-(%08X) : %s", id, name);
        }
    }
}

template void BGSListForm::ForEachIDAndItemInList<lambda_b95d244fdf0a456e475bd4fd742e1768>(
    const lambda_b95d244fdf0a456e475bd4fd742e1768&) const;
}   // namespace f4m_14053f8e0

// @f4 0x14053fa00
namespace f4m_14053fa00 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (NiBinaryStream)
class NiBinaryStream
{
public:
    unsigned __int64 PutS(const char* apString);   // 0x141b3f290
};

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);   // 0x1400431d0

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The face model an entry holds (only the index the dump prints is named).
struct FaceGenModelData
{
    void* pVTable;           // 0x00
    unsigned int uiIndex;    // 0x08
};

// src: PC_PDB_2019 (BSFaceGenModelMap::Entry); only the field this function reads is named
class BSFaceGenModelMap
{
public:
    class Entry
    {
    public:
        void* pVTable;                  // 0x00
        unsigned int uiRefCount;        // 0x08
        FaceGenModelData* pModelData;   // 0x10
    };
};

extern const char DAT_142c9e550[];   // the dump's line format (index, model name)

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 0x00
    Value value;                    // 0x08
    BSTScatterTableEntry* pNext;    // 0x10 (null for an empty slot)
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // Calls the functor on every key and value until it says stop.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            eResult = aFunctor(curr->key, curr->value);
            ++curr;
        }
    }

public:
    unsigned int uiPad00;     // 0x00
    unsigned int uiCapacity;  // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiGood;      // 0x0c
    Entry* pSentinel;         // 0x10
    void* pAllocatorPad;      // 0x18
    Entry* pEntries;          // 0x20
};

typedef NiPointer<BSFaceGenModelMap::Entry> FaceGenEntryPtr;
typedef BSTScatterTableTraits<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage> >, 8>
    FaceGenModelTraits;

namespace
{
// Writes one line per cached face model (its index and name) to the dump stream.
// src: PC_PDB_2019 (`anonymous namespace'::OutputFaceGenModelsToFile: a 0x208-byte line buffer, then the stream)
struct OutputFaceGenModelsToFile
{
    BSContainer::ForEachResult operator()(const BSFixedString& akName, const FaceGenEntryPtr& aspEntry)
    {
        BSContainer::ForEachResult eResult = BSContainer::kStop;
        if (pStream)
        {
            if (aspEntry)
            {
                const char* pName = akName.QString();
                FormatTextBuffer(cBuffer, sizeof(cBuffer), DAT_142c9e550, aspEntry->pModelData->uiIndex - 1, pName);
                pStream->PutS(cBuffer);
            }
            eResult = BSContainer::kContinue;
        }
        return eResult;
    }

    char cBuffer[0x208];        // 0x000
    NiBinaryStream* pStream;    // 0x208
};
}

// src: PC_PDB_2019 0x14053fa00
template void BSTScatterTableBase<FaceGenModelTraits>::ForEachImpl<OutputFaceGenModelsToFile>(OutputFaceGenModelsToFile& aFunctor) const;
}   // namespace f4m_14053fa00

// @f4 0x14053faf0
namespace f4m_14053faf0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A string from the global string pool.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    // BSFixedString::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b41fe0();

    const char* data;
};

// The console's log.  src: modding community (Buffout 4 PDB, name)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void FUN_141262e90(const char* format, ...);
};

// The ConsoleLog singleton.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;

// A hash table: ids to names.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class NameTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1dc2a7e0a2806cf93e72566535ff9082_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14053faf0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1dc2a7e0a2806cf93e72566535ff9082_: prints each id with its name to the console (its type has no name in C++).
struct PrintNames {
    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& name)
    {
        uint64_t id = key;
        DAT_1458e0ae0->FUN_141262e90("%08X%08X - '%s'", uint32_t(id >> 32), uint32_t(id), name.FUN_141b41fe0());
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void NameTable::FUN_14053faf0<PrintNames>(PrintNames& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14053faf0

// @f4 0x14053fbb0
namespace f4m_14053fbb0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_14054c1a0(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_14053fbb0(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_14054c1a0(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_14053fbb0

// @f4 0x14053fce0
namespace f4m_14053fce0 {
struct Actor;
struct ItemVisitor;
struct InventoryList;
struct InventoryObject;
struct VisitContext;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readerCount;
};

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);
void FUN_14053ed50(InventoryList* list, ItemVisitor* visitor);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock* source) : lock(source)
    {
        FUN_141b10930(lock);
    }

    void Release()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct Inventory
{
    std::aligned_storage<0x58, 8>::type ownerState;
    std::aligned_storage<0x20, 8>::type list;
    ReadLock lock;
};

struct Actor
{
    std::aligned_storage<0xf8, 8>::type referenceState;
    Inventory* inventory;

    void FUN_14053fce0(ItemVisitor* visitor, bool loadedOnly);
};

struct DeferredVisitor
{
    VisitContext* context;
    ItemVisitor* visitor;
};

InventoryObject* FUN_1404011f0(Actor* actor);
VisitContext* FUN_1401a5f80();
void FUN_14053f6a0(InventoryObject* inventory, const DeferredVisitor& visitor);

void Actor::FUN_14053fce0(ItemVisitor* visitor, bool loadedOnly)
{
    Inventory* current = inventory;
    if (current)
    {
        ReadAccess access(&current->lock);
        FUN_14053ed50(reinterpret_cast<InventoryList*>(&current->list), visitor);
        return access.Release();
    }

    if (!loadedOnly)
    {
        InventoryObject* deferred = FUN_1404011f0(this);
        if (deferred)
        {
            DeferredVisitor visit = { FUN_1401a5f80(), visitor };
            FUN_14053f6a0(deferred, visit);
        }
    }
}
}   // namespace f4m_14053fce0

// @f4 0x14053fd70
namespace f4m_14053fd70 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_14053f2d0(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_140540230(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_14053fd70(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_140540230(pInterior, arFunc);
    } else {
        iResult = FUN_14053f2d0(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_140540230(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14053fd70

// @f4 0x14053fe00
namespace f4m_14053fe00 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_14053f380(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_1405402d0(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_14053fe00(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_1405402d0(pInterior, arFunc);
    } else {
        iResult = FUN_14053f380(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_1405402d0(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14053fe00

// @f4 0x14053fe90
namespace f4m_14053fe90 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL_14053fd70 {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc_14053fd70 {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* DAT_145aa4288;
extern "C" int FUN_14053f430(void* apGrid, ForEachReferenceFunc_14053fd70& arFunc);
extern "C" TESObjectCELL_14053fd70* FUN_1400f5350(const TES_14053fd70* apTES);
extern "C" int FUN_1405403c0(TESObjectCELL_14053fd70* apCell, ForEachReferenceFunc_14053fd70 aFunc);

int FUN_14053fe90(TES_14053fd70* self, ForEachReferenceFunc_14053fd70& arFunc) {
    int iResult;
    TESObjectCELL_14053fd70* pInterior = *(TESObjectCELL_14053fd70**)((char*)DAT_145aa4288 + 0x58);
    if (pInterior) {
        iResult = FUN_1405403c0(pInterior, arFunc);
    } else {
        iResult = FUN_14053f430(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL_14053fd70* pSky = FUN_1400f5350(self);
            if (pSky && pSky->cCellState == 8)
                iResult = FUN_1405403c0(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace f4m_14053fe90

// @f4 0x14053ff20
namespace f4m_14053ff20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_0b13e2fc870e20977d913b718b1b5503;
typedef lambda_0b13e2fc870e20977d913b718b1b5503 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_14053f2d0(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_140540230(const lambda_0b13e2fc870e20977d913b718b1b5503& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x14053ff20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_14053f2d0(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_140540230(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_140540230(arFunc);
done:
    return result;
}
}   // namespace f4m_14053ff20

// @f4 0x14053ffb0
namespace f4m_14053ffb0 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_573b147980e6b4fe02499c59704fb00a;
typedef lambda_573b147980e6b4fe02499c59704fb00a LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_14053f380(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_1405402d0(const lambda_573b147980e6b4fe02499c59704fb00a& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x14053ffb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_14053f380(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_1405402d0(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_1405402d0(arFunc);
done:
    return result;
}
}   // namespace f4m_14053ffb0

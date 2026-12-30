// Functions of game/interface/menus/TutorialMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/ManagedObject.h"

// @f4 0x1412b5260  game/interface/menus/TutorialMenu.cpp:35
namespace ns_TutorialMenu_ctor {
struct UI;
struct MovieView;
struct MovieObjectInterface;

struct Value
{
    MovieObjectInterface* pObjectInterface;
    uint32_t Type;
    uint64_t mValue;
    void* DataAux;
};

struct TutorialMenu
{
    const void* vtable;
    uint32_t referenceCount;
    const void* inputVtable;
    bool inputEnabled;
    Value menuObject;
    MovieView* movie;
    const char* customRendererName;
    void* shaderEffectTarget;
    uint32_t menuFlags;
    uint32_t inputContext;
    uint32_t advanceCount;
    uint8_t depthPriority;
};

extern const void* TutorialMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* TutorialMenu_vftable_BSInputEventUser[];
extern UI* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

void GameMenuBase_ctor(TutorialMenu* menu);
bool BSScaleformManager_LoadMovie(UI* ui, TutorialMenu* menu, MovieView** movie, const char* movieName,
                  const char* rootName, uint32_t scaleMode, float backgroundAlpha);

TutorialMenu* TutorialMenu_ctor(TutorialMenu* menu)
{
    GameMenuBase_ctor(menu);
    menu->vtable = TutorialMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputVtable = TutorialMenu_vftable_BSInputEventUser;
    menu->menuFlags |= 0x400439;
    if (BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, menu, &menu->movie, "TutorialMenu", "Menu_mc", 1, 0.0f))
    {
        menu->depthPriority = 15;
    }
    return menu;
}
}   // namespace ns_TutorialMenu_ctor

// @f4 0x1412b5640  game/interface/menus/TutorialMenu.cpp:127
// Does nothing (an empty override or callback).
void TutorialMenu_OpenTutorialMenu()
{
}

// @f4 0x1412b5650  game/interface/menus/TutorialMenu.cpp:144
namespace ns_TutorialMenu_SaveGame {
// src: PC_PDB_2019 0x1412b5650 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
enum DEFAULT_OBJECT
{
};

// TutorialMenu::TutorialsShownA (src: PDB 1.10.155), the menu's static list of the tutorials already shown, not named
// in the shared map
extern BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> TutorialMenu_TutorialsShownA;

// src: PDB 1.10.155 (SaveGame, a static member)
class TutorialMenu
{
public:
    static void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// Saves the number of tutorials already shown, then each of them. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void TutorialMenu::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned int uipage = 0;
    unsigned int uiNumTutorialsShown = TutorialMenu_TutorialsShownA.GetSize();
    apSaveGameBuffer->SaveData(&uiNumTutorialsShown, sizeof(uiNumTutorialsShown), 0);
    for (unsigned int i = 0; i < uiNumTutorialsShown; ++i)
    {
        uipage = TutorialMenu_TutorialsShownA[i];
        apSaveGameBuffer->SaveData(&uipage, sizeof(uipage), 0);
    }
}
}   // namespace ns_TutorialMenu_SaveGame

// @f4 0x1412b5860  game/interface/menus/TutorialMenu.cpp:174
extern "C" {
    void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
}

extern "C" {
    extern BSTArrayHeapAllocator TutorialMenu_TutorialsShownA;
    extern uint32_t TutorialMenu_TutorialsShownA_iSize;
}

void TutorialMenu_Revert()
{
    if (TutorialMenu_TutorialsShownA.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&TutorialMenu_TutorialsShownA);
        TutorialMenu_TutorialsShownA_iSize = 0;
    }
}

// @f4 0x1412b58a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TutorialMenu_lambda_f9f26677_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TutorialMenu_lambda_f9f26677_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TutorialMenu_lambda_f9f26677_operator_call

// @f4 0x1412b5920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TutorialMenu_lambda_6777d0fd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TutorialMenu_lambda_6777d0fd_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TutorialMenu_lambda_6777d0fd_operator_call

// @f4 0x1412b59b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TutorialMenu_lambda_321f06f0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TutorialMenu_lambda_321f06f0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TutorialMenu_lambda_321f06f0_operator_call

// @f4 0x1412b5a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TutorialMenu_lambda_321f06f0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TutorialMenu_lambda_321f06f0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TutorialMenu_lambda_321f06f0_helper_func_cdecl

// @f4 0x1412b5a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TutorialMenu_lambda_26d5463f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TutorialMenu_lambda_26d5463f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TutorialMenu_lambda_26d5463f_operator_call

// @f4 0x1412b5aa0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool TutorialMenu_lambda_26d5463f_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1412b5b00  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_DEFAULT_OBJECT {
enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_COUNT = 0x7FFFFFFF
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

// src: PC_PDB_2019 0x1412b5b00
template <>
unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(const BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>& arArray, const DEFAULT_OBJECT& arKey, const ArrayQuickSortFunctor<DEFAULT_OBJECT>& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size)
    {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh)
        {
            if (iFound != -1)
                return iFound;
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arKey, arArray[iMid]);
            if (iResult < 0)
                iHigh = iMid - 1;
            else if (iResult > 0)
                iLow = iMid + 1;
            else
                iFound = iMid;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace ns_FindFirstGreaterEqualSorted_DEFAULT_OBJECT

// @f4 0x1412b5b80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_DEFAULT_OBJECT_ArrayQuickSortFunctor_bool {
// The game's default-object identifiers (an enum; its enumerators are not needed here).  src: PC_PDB_2019 (name)
enum DEFAULT_OBJECT {
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return this->data[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when b > a, else 0
// (both tests use operator>, so an integer key is compared twice).
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (b > a) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x1412b5b80
template <>
unsigned int FindFirstGreaterEqualSorted<DEFAULT_OBJECT, ArrayQuickSortFunctor<DEFAULT_OBJECT>, BSTArrayHeapAllocator, DEFAULT_OBJECT>(
    const BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>& arArray, const DEFAULT_OBJECT& arValue,
    const ArrayQuickSortFunctor<DEFAULT_OBJECT>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = (unsigned int)-1;
    int iLow = 0;
    unsigned int uiResult = 0;
    if (arArray.GetSize() != 0) {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiFound == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiFound = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiFound != (unsigned int)-1) {
            uiResult = uiFound;
        } else {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_DEFAULT_OBJECT_ArrayQuickSortFunctor_bool

// @f4 0x1412b5c20  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_DEFAULT_OBJECT {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_DEFAULT_OBJECT(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_DEFAULT_OBJECT(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_DEFAULT_OBJECT(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_DEFAULT_OBJECT

// @f4 0x1412b5c60  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_DEFAULT_OBJECT_BSTArrayHeapAllocator {
struct SortedIntArray_X {
    int* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert(SortedIntArray_X* self, int index, const int* key);

int SortedInsert_DEFAULT_OBJECT_BSTArrayHeapAllocator(SortedIntArray_X* arArray, const int* arValue)
{
    int found = -1;
    int lo = 0;
    if (arArray->size == 0) {
        found = lo;
    } else {
        int hi = arArray->size - 1;
        if (hi >= 0) {
            do {
                if (found != -1)
                    break;
                uint32_t mid = lo + ((hi - lo) >> 1);
                int* data = arArray->data;
                int k = *arValue;
                int v = data[mid];
                if (k <= v) {
                    if (v > k)
                        hi = mid - 1;
                    else
                        found = mid;
                } else {
                    lo = mid + 1;
                }
            } while (lo <= hi);
        }
        if (found == -1)
            found = lo;
    }
    if (found != -1)
        BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert(arArray, found, arValue);
    return found;
}
}   // namespace ns_SortedInsert_DEFAULT_OBJECT_BSTArrayHeapAllocator

// @f4 0x1412b5d00  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412b5d20  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TutorialMenu creator with the UI, creating the UI on first use.  src: STRING "TutorialMenu"
Registration* TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TutorialMenu", TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_ctor

// @f4 0x1412b5d80  bscore/BSTArray.inl:155
namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_dtor {
struct DEFAULT_OBJECT;  // DEFAULT_OBJECT
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>
struct DEFAULT_OBJECTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DEFAULT_OBJECTArray::BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_dtor

// @f4 0x1412b5e10
namespace ns_TutorialMenu_scalar_deleting_dtor {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// TutorialMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct TutorialMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of TutorialMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const TutorialMenu_vftable_SWFToCodeFunctionHandler[];
extern const void* const TutorialMenu_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(TutorialMenu* menu);

// src: RTTI: scalar deleting destructor of TutorialMenu (vtable slot 0)
TutorialMenu* TutorialMenu_ScalarDeletingDestructor(TutorialMenu* menu, uint32_t flags)
{
    menu->vtable = TutorialMenu_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = TutorialMenu_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_TutorialMenu_scalar_deleting_dtor

// @f4 0x1412b5e60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Clear {
struct DEFAULT_OBJECT;  // DEFAULT_OBJECT

// BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator>
struct DEFAULT_OBJECTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DEFAULT_OBJECTArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Clear

// @f4 0x1412b5e90  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu {
// Allocates a 0xE0-byte object from the heap at Scaleform_Memory_pGlobalHeap and initializes it from a_source, with the TLS
// allocation context set to 66 for the duration (saved and restored by an AllocContext helper).

extern __declspec(thread) int32_t etMemContextS;

class IMemoryHeap
{
public:
	virtual void Unk00() throw();
	virtual void Size() throw();
	virtual void GetMemoryStats() throw();
	virtual void ContainsBlockImpl() throw();
	virtual void AllocateAlignImpl() throw();
	virtual void DeallocateAlignImpl() throw();
	virtual void TryAllocateImpl() throw();
	virtual void GetName() throw();
	virtual void Release() throw();
	virtual void Deallocate() throw();
	virtual void* Allocate(uint64_t a_size, uint32_t a_alignment) throw();  // 50
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

struct IMenu
{
	IMenu* TutorialMenu_ctor(void* a_source) throw();
};

IMenu* TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu(void* arMessage)
{
	AllocContext context(66);
	void* mem = Scaleform_Memory_pGlobalHeap->Allocate(0xE0, 0);
	IMenu* result = mem ? static_cast<IMenu*>(mem)->TutorialMenu_ctor(arMessage) : 0;
	context.Restore();
	return result;
}
}   // namespace ns_TMenuFactory_TutorialMenu_g_pTutorialMenuNameA_CreateMenu

// @f4 0x1412b5f10  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1412b5f20  bscore/BSTArray.inl:745
namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert(BSTArrayInt* array, uint32_t aiIndex, const int* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, aiIndex, sizeof(int));
    if (inserted) {
        new (&array->Items()[aiIndex]) int(*aValue);
    }
    return inserted;
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_Insert

// @f4 0x1412b5f90  bscore/BSTArray.inl:1024
namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 4);
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTArrayHeapAllocator_InsertUninitialized

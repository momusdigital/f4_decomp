// Functions of lib/TheGame/AppPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/TwoPointers.h"

// @f4 0x140d0c500  bsmain/BSModelDB.h:365
TwoPointers* AppPCH_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140d0c520  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool AppPCH_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::AppPCH_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140d0c560  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* AppPCH_lambda_74cec5b6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140d0c570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppPCH_lambda_74cec5b6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool AppPCH_lambda_74cec5b6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppPCH_lambda_74cec5b6_operator_call

// @f4 0x140d0c5f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppPCH_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AppPCH_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppPCH_lambda_3917b636_operator_call

// @f4 0x140d0c670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AppPCH_lambda_ac7c2f03_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool AppPCH_lambda_ac7c2f03_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AppPCH_lambda_ac7c2f03_operator_call

// @f4 0x140d0c700  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_1b9035d8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool AppPCH_lambda_1b9035d8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_AppPCH_lambda_1b9035d8_operator_call

// @f4 0x140d0c720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_1b9035d8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool AppPCH_lambda_1b9035d8_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_AppPCH_lambda_1b9035d8_helper_func_cdecl

// @f4 0x140d0c770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppPCH_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AppPCH_lambda_4b841932_operator_call

// @f4 0x140d0c7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_4b841932_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AppPCH_lambda_4b841932_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AppPCH_lambda_4b841932_helper_func_cdecl

// @f4 0x140d0c840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_32d87dde_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool AppPCH_lambda_32d87dde_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_AppPCH_lambda_32d87dde_operator_call

// @f4 0x140d0c860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AppPCH_lambda_32d87dde_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool AppPCH_lambda_32d87dde_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_AppPCH_lambda_32d87dde_helper_func_cdecl

// @f4 0x140d0c8b0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int AppPCH_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140d0c910  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int AppPCH_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140d0c9a0
namespace ns_NiPointer_NiNode_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiNode_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiNode_vector_deleting_dtor

// @f4 0x140d0ca90
namespace ns_std_System_error_category_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVerror_category@std@@)
namespace std {
    class error_category {
    public:
        virtual ~error_category() {}
    };
}

// src: RTTI (.?AV_Generic_error_category@std@@)
namespace std {
    class _Generic_error_category : public std::error_category {
    public:
        virtual ~_Generic_error_category() {}
    };
}

// src: RTTI (.?AV_System_error_category@std@@)
namespace std {
    class _System_error_category : public std::_Generic_error_category {
    public:
        virtual ~_System_error_category() {}
    };
}

// src: RTTI (slot 0 of std::_System_error_category's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(std::_System_error_category* object, unsigned int flags)
{
    object->std::_System_error_category::~_System_error_category();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_std_System_error_category_scalar_deleting_dtor

// @f4 0x140d0cae0  VC/system_error:641
namespace ns_std_System_error_category_default_error_condition {
extern const char* (__cdecl *imp_Syserror_map_std_YAPEBDH_Z)(int);
extern "C" const char std_Error_objects_int_Generic_object[];
extern "C" const char std_Error_objects_int_System_object[];

void* std_System_error_category_default_error_condition(void* apArg1, void* apArg2, int _Errval)
{
    if (imp_Syserror_map_std_YAPEBDH_Z(_Errval) != 0)
    {
        *(int*)apArg2 = _Errval;
        *(const char**)((char*)apArg2 + 8) = std_Error_objects_int_Generic_object;
    }
    else
    {
        *(int*)apArg2 = _Errval;
        *(const char**)((char*)apArg2 + 8) = std_Error_objects_int_System_object;
    }
    return apArg2;
}
}   // namespace ns_std_System_error_category_default_error_condition

// @f4 0x140d0cb90  VC/system_error:629
// src: reasoned name

extern unsigned char str_system[];

void* std_System_error_category_name()
{
    return str_system;
}

// @f4 0x140d0cba0  VC/system_error:679
namespace ns_std_system_category {
extern char std_Error_objects_int_System_object;

class BGSProcedureRangeExecState
{
public:
    const void* std_system_category() const;
};

const void* BGSProcedureRangeExecState::std_system_category() const
{
    return &std_Error_objects_int_System_object;
}
}   // namespace ns_std_system_category

// @f4 0x142a9de00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH

// @f4 0x142a9de10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH

// @f4 0x142a9de20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH);
}

// @f4 0x142a9de30  bsresource/BSResourceEntryDB.h:534
namespace ns_init_std_Error_objects_int_Generic_object_AppPCH {
void atexit_std_Error_objects_int_Generic_object_AppPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_AppPCH);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_AppPCH

// @f4 0x142a9de40  bsresource/BSResourceEntryDB.h:534
namespace ns_init_std_Error_objects_int_Iostream_object_AppPCH {
void atexit_std_Error_objects_int_Iostream_object_AppPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_AppPCH);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_AppPCH

// @f4 0x142a9de50  bsresource/BSResourceEntryDB.h:534
namespace ns_init_std_Error_objects_int_System_object_AppPCH {
void atexit_std_Error_objects_int_System_object_AppPCH();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_AppPCH);
}
}   // namespace ns_init_std_Error_objects_int_System_object_AppPCH

// @f4 0x142a9de60  VC/xmemory0:627
// Calls the function pointer at imp_0id_locale_std_QEAA_K_Z with the global object at std_num_put_id_char and a zero
// second argument, then returns its result.
// src: reasoned name

extern "C" char std_num_put_id_char;
extern "C" void (*imp_0id_locale_std_QEAA_K_Z)(void*, int);

void init_std_num_put_id_char_AppPCH()
{
    imp_0id_locale_std_QEAA_K_Z(&std_num_put_id_char, 0);
}

// @f4 0x142a9de80  bscore/bscoremath.h:46
namespace ns_init_DEG_10_AppPCH {
extern float DEG_1_AppPCH;
extern float real_41200000;
extern float DEG_10_AppPCH;

void init_DEG_10_AppPCH()
{
	DEG_10_AppPCH = real_41200000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_10_AppPCH

// @f4 0x142a9dea0  bscore/bscoremath.h:53
namespace ns_init_DEG_120_AppPCH {
extern float DEG_1_AppPCH;
extern float real_42f00000;
extern float DEG_120_AppPCH;

void init_DEG_120_AppPCH()
{
	DEG_120_AppPCH = real_42f00000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_120_AppPCH

// @f4 0x142a9dec0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_AppPCH {
extern float DEG_1_AppPCH;
extern float real_43070000;
extern float DEG_135_AppPCH;

void init_DEG_135_AppPCH()
{
	DEG_135_AppPCH = real_43070000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_135_AppPCH

// @f4 0x142a9dee0  bscore/bscoremath.h:55
extern float DEG_1_AppPCH;
extern float real_43160000;
extern float DEG_150_AppPCH;

void init_DEG_150_AppPCH()
{
	DEG_150_AppPCH = real_43160000 * DEG_1_AppPCH;
}

// @f4 0x142a9df00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AppPCH {
extern float DEG_1_AppPCH;
extern float real_41700000;
extern float DEG_15_AppPCH;

void init_DEG_15_AppPCH()
{
	DEG_15_AppPCH = real_41700000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_15_AppPCH

// @f4 0x142a9df20  bscore/bscoremath.h:56
namespace ns_init_DEG_180_AppPCH {
extern float DEG_1_AppPCH;
extern float real_43340000;
extern float DEG_180_AppPCH;

void init_DEG_180_AppPCH()
{
	DEG_180_AppPCH = real_43340000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_180_AppPCH

// @f4 0x142a9df40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AppPCH {
extern float DEG_TO_RAD_AppPCH;
extern float DEG_1_AppPCH;

void init_DEG_1_AppPCH()
{
    DEG_1_AppPCH = DEG_TO_RAD_AppPCH;
}
}   // namespace ns_init_DEG_1_AppPCH

// @f4 0x142a9df60  bscore/bscoremath.h:57
namespace ns_init_DEG_270_AppPCH {
extern float DEG_1_AppPCH;
extern float real_43870000;
extern float DEG_270_AppPCH;

void init_DEG_270_AppPCH()
{
	DEG_270_AppPCH = real_43870000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_270_AppPCH

// @f4 0x142a9df80  bscore/bscoremath.h:48
namespace ns_init_DEG_30_AppPCH {
extern float DEG_1_AppPCH;
extern float real_41f00000;
extern float DEG_30_AppPCH;

void init_DEG_30_AppPCH()
{
	DEG_30_AppPCH = real_41f00000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_30_AppPCH

// @f4 0x142a9dfa0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_AppPCH {
extern float DEG_1_AppPCH;
extern float real_43b40000;
extern float DEG_360_AppPCH;

void init_DEG_360_AppPCH()
{
	DEG_360_AppPCH = real_43b40000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_360_AppPCH

// @f4 0x142a9dfc0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_AppPCH {
extern float DEG_1_AppPCH;
extern float real_42340000;
extern float DEG_45_AppPCH;

void init_DEG_45_AppPCH()
{
	DEG_45_AppPCH = real_42340000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_45_AppPCH

// @f4 0x142a9dfe0  bscore/bscoremath.h:45
extern float DEG_1_AppPCH;
extern float real_40a00000;
extern float DEG_5_AppPCH;

void init_DEG_5_AppPCH()
{
	DEG_5_AppPCH = real_40a00000 * DEG_1_AppPCH;
}

// @f4 0x142a9e000  bscore/bscoremath.h:50
namespace ns_init_DEG_60_AppPCH {
extern float DEG_1_AppPCH;
extern float real_42700000;
extern float DEG_60_AppPCH;

void init_DEG_60_AppPCH()
{
	DEG_60_AppPCH = real_42700000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_60_AppPCH

// @f4 0x142a9e020  bscore/bscoremath.h:51
namespace ns_init_DEG_75_AppPCH {
extern float DEG_1_AppPCH;
extern float real_42960000;
extern float DEG_75_AppPCH;

void init_DEG_75_AppPCH()
{
	DEG_75_AppPCH = real_42960000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_75_AppPCH

// @f4 0x142a9e040  bscore/bscoremath.h:52
namespace ns_init_DEG_90_AppPCH {
extern float DEG_1_AppPCH;
extern float real_42b40000;
extern float DEG_90_AppPCH;

void init_DEG_90_AppPCH()
{
	DEG_90_AppPCH = real_42b40000 * DEG_1_AppPCH;
}
}   // namespace ns_init_DEG_90_AppPCH

// @f4 0x142bd8be0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_AppPCH

// @f4 0x142bd8bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_AppPCH

// @f4 0x142bd8c00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_AppPCH

// @f4 0x142bd8c10
namespace ns_atexit_std_Error_objects_int_Generic_object_AppPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_AppPCH()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_AppPCH

// @f4 0x142bd8c20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_AppPCH()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142bd8c30
namespace ns_atexit_std_Error_objects_int_System_object_AppPCH {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_AppPCH()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_AppPCH

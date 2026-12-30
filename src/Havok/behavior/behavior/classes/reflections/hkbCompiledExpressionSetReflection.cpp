// Functions of Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0fd0  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:142
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbCompiledExpressionSetToken() {
}

// @f4 0x141de0fe0  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:148
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbCompiledExpressionSetToken() {
}

// @f4 0x141de0ff0  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:198
namespace ns_finishLoadedObjecthkbCompiledExpressionSet {
extern uint8_t hkbCompiledExpressionSet_vftable;

void finishLoadedObjecthkbCompiledExpressionSet(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCompiledExpressionSet_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCompiledExpressionSet

// @f4 0x141de1010  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:204
namespace ns_cleanupLoadedObjecthkbCompiledExpressionSet {
struct hkbCompiledExpressionSet;

struct hkbCompiledExpressionSet
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCompiledExpressionSet(hkbCompiledExpressionSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCompiledExpressionSet

// @f4 0x141de1020  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:208
extern unsigned char hkbCompiledExpressionSet_vftable[];

void* getVtablehkbCompiledExpressionSet()
{
    return hkbCompiledExpressionSet_vftable;
}

// @f4 0x141de1030  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141de1030  hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>::hkEnum<hkbCompiledExpressionSet::Token::Operator,signed char>()
struct hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag
{
    hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag();
};

hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag::hkArray_hkbCompiledExpressionSet_Token_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141de1040  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141de1040  hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase<hkbCompiledExpressionSet::Token>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbCompiledExpressionSet_Token_ctor_hkFinishLoadedObjectFlag
{
    hkArrayBase_hkbCompiledExpressionSet_Token_ctor_hkFinishLoadedObjectFlag();
};

hkArrayBase_hkbCompiledExpressionSet_Token_ctor_hkFinishLoadedObjectFlag::hkArrayBase_hkbCompiledExpressionSet_Token_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141de1050  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141de1050  hkbCompiledExpressionSet::Token::Token(hkFinishLoadedObjectFlag)
struct hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor
{
    hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor();
};

hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor::hkEnum_hkbCompiledExpressionSet_Token_Operator_signed_char_ctor()
{
}

// @f4 0x141de1060  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141de1060  hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>::hkEnum<hkbCompiledExpressionSet::Token::TokenType,signed char>()
struct hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor_hkbCompiledExpressionSetReflection
{
    hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor_hkbCompiledExpressionSetReflection();
};

hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor_hkbCompiledExpressionSetReflection::hkEnum_hkbCompiledExpressionSet_Token_TokenType_signed_char_ctor_hkbCompiledExpressionSetReflection()
{
}

// @f4 0x141de1070  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:147
// src: PC_PDB_2019 0x141de1070
struct hkbCompiledExpressionSet_Token_ctor
{
    hkbCompiledExpressionSet_Token_ctor();
};

hkbCompiledExpressionSet_Token_ctor::hkbCompiledExpressionSet_Token_ctor()
{
}

// @f4 0x141de1080  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:219
namespace ns_hkbCompiledExpressionSet_ctor_hkFinishLoadedObjectFlag {
struct hkbCompiledExpressionSet;

struct hkbCompiledExpressionSet
{
    void* m0; // +0x0
};

extern unsigned char hkbCompiledExpressionSet_vftable[];

hkbCompiledExpressionSet* hkbCompiledExpressionSet_ctor(hkbCompiledExpressionSet* apArg1)
{
    apArg1->m0 = hkbCompiledExpressionSet_vftable;
    return apArg1;
}
}   // namespace ns_hkbCompiledExpressionSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1090  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:58
// src: PC_PDB_2019 0x141de1090  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* hkbCompiledExpressionSet_Token_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141de10a0  Havok/behavior/behavior/utils/hkbCompiledExpressionSet.h:32
// src: PC_PDB_2019 0x141de10a0  static void* hkbCompiledExpressionSet::operator new(unsigned __int64, void* p)
void* hkbCompiledExpressionSet_operator_new_hkbCompiledExpressionSetReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142afa860  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:188
namespace ns_init_hkbCompiledExpressionSetClass {
extern unsigned char hkbCompiledExpressionSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCompiledExpressionSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCompiledExpressionSetClass()
{
    hkClass_ctor(hkbCompiledExpressionSetClass, "hkbCompiledExpressionSet", hkReferencedObjectClass_2, 56, 0, 0, 0, 0, hkbCompiledExpressionSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbCompiledExpressionSetClass

// @f4 0x142afa8d0  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:132
extern unsigned char hkbCompiledExpressionSetTokenEnums[];
extern unsigned char hkbCompiledExpressionSet_TokenClass_Members[];
extern unsigned char hkbCompiledExpressionSetTokenClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCompiledExpressionSetTokenClass()
{
    hkClass_ctor(hkbCompiledExpressionSetTokenClass, "hkbCompiledExpressionSetToken", 0, 8, 0, 0, hkbCompiledExpressionSetTokenEnums, 2, hkbCompiledExpressionSet_TokenClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afa940  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:230
namespace ns_init_hkbCompiledExpressionSetTypeInfo {
extern const void* hkbCompiledExpressionSetTypeInfo;
extern const void* hkbCompiledExpressionSetTypeInfo_m_scopedName;
extern void (*hkbCompiledExpressionSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCompiledExpressionSetTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCompiledExpressionSetTypeInfo_m_vtable;
extern unsigned __int64 hkbCompiledExpressionSetTypeInfo_m_size;
extern char str_hkbCompiledExpressionSet[];
extern char str_hkbCompiledExpressionSet_2[];
void* getVtablehkbCompiledExpressionSet();
void finishLoadedObjecthkbCompiledExpressionSet();
void cleanupLoadedObjecthkbCompiledExpressionSet();

void init_hkbCompiledExpressionSetTypeInfo()
{
	void* pResult = getVtablehkbCompiledExpressionSet();
	hkbCompiledExpressionSetTypeInfo = str_hkbCompiledExpressionSet;
	hkbCompiledExpressionSetTypeInfo_m_scopedName = str_hkbCompiledExpressionSet_2;
	hkbCompiledExpressionSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCompiledExpressionSet;
	hkbCompiledExpressionSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCompiledExpressionSet;
	hkbCompiledExpressionSetTypeInfo_m_vtable = pResult;
	hkbCompiledExpressionSetTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkbCompiledExpressionSetTypeInfo

// @f4 0x142afa9a0  Havok/behavior/behavior/classes/reflections/hkbCompiledExpressionSetReflection.cpp:115
extern uint64_t hkbCompiledExpressionSetTokenTokenTypeEnum;
extern uint64_t hkbCompiledExpressionSet_TokenClass_Members_1_m_enum;
extern uint64_t hkbCompiledExpressionSetTokenOperatorEnum;
extern uint64_t hkbCompiledExpressionSet_TokenClass_Members_2_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbCompiledExpressionSet_TokenClass_Members() {
    hkbCompiledExpressionSet_TokenClass_Members_1_m_enum = hkbCompiledExpressionSetTokenTokenTypeEnum;
    hkbCompiledExpressionSet_TokenClass_Members_2_m_enum = hkbCompiledExpressionSetTokenOperatorEnum;
}

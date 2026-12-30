// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/FixedString.h"

// @f4 0x14136f900  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_6[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10()
{
    return GameScript_StoryEventArguments_6;
}

// @f4 0x14136f910  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11()
{
    return GameScript_StoryEventArguments;
}

// @f4 0x14136f920  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_2[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12()
{
    return GameScript_StoryEventArguments_2;
}

// @f4 0x14136f930  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_10[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13()
{
    return GameScript_StoryEventArguments_10;
}

// @f4 0x14136f940  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_RefStoryEventArgConverter_BoolStoryEventArgConverter[];

void* std_Func_impl_Target_type_RefStoryEventArgConverter_BoolStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_RefStoryEventArgConverter_BoolStoryEventArgConverter;
}

// @f4 0x14136f950  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_11[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14()
{
    return GameScript_StoryEventArguments_11;
}

// @f4 0x14136f960  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_RefStoryEventArgConverter_FormStoryEventArgConverter[];

void* std_Func_impl_Target_type_RefStoryEventArgConverter_FormStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_RefStoryEventArgConverter_FormStoryEventArgConverter;
}

// @f4 0x14136f970  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15()
{
    return GameScript_StoryEventArguments_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter;
}

// @f4 0x14136f980  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_3[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16()
{
    return GameScript_StoryEventArguments_3;
}

// @f4 0x14136f990  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_16[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17()
{
    return GameScript_StoryEventArguments_16;
}

// @f4 0x14136f9a0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_7[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18()
{
    return GameScript_StoryEventArguments_7;
}

// @f4 0x14136f9b0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_12[];

void* std_Func_impl_Target_type_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19()
{
    return GameScript_StoryEventArguments_12;
}

// @f4 0x14136f9c0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_UIntStoryEventArgConverter_EmptyStoryEventArgConverter[];

void* std_Func_impl_Target_type_UIntStoryEventArgConverter_EmptyStoryEventArgConverter()
{
    return GameScript_StoryEventArguments_UIntStoryEventArgConverter_EmptyStoryEventArgConverter;
}

// @f4 0x14136f9d0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136fa20  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_KeywordStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_KeywordStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_KeywordStoryEventArgConverter

// @f4 0x14136fa70  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x14136fac0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x14136fb10  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x14136fb60  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x14136fbb0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x14136fc00  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x14136fc50  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x14136fca0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x14136fcf0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136fd40  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x14136fd90  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x14136fde0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x14136fe30  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x14136fe80  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x14136fed0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
// Memory manager state: the per-thread buffer (first byte = bInitialized) and the init fence.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void *buffer, unsigned *fence);
extern void *MemoryManager_GetThreadScrapHeap(void *buffer);
extern void *ScrapHeap_Allocate(void *heap, unsigned __int64 size, unsigned alignment);

// BSTThreadScrapSTLAllocator<...>::allocate  // src: PDB 1.10.155
// Allocates aiCount objects of 64 bytes each from the calling thread's scrap heap.
void *BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(void *self, unsigned __int64 aiCount, const void *formal) {
  unsigned __int64 size = aiCount << 6;
  void *threadScrapHeap;

  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  threadScrapHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
  return ScrapHeap_Allocate(threadScrapHeap, size, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x14136ff20  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_RefStoryEventArgConverter_BoolStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_RefStoryEventArgConverter_BoolStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x14136ff70  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x14136ffc0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_RefStoryEventArgConverter_FormStoryEventArgConverter(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x141370010  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x141370060  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x1413700b0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x141370100  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18

// @f4 0x141370150  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x1413701a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_UIntStoryEventArgConverter_EmptyStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_UIntStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141370210  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141370260  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_KeywordStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_KeywordStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_KeywordStoryEventArgConverter

// @f4 0x1413702b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x141370300  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils

// @f4 0x141370350  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_2

// @f4 0x1413703a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_3

// @f4 0x1413703f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4 {
struct ScriptAllocator;
struct MemoryManager;
struct ThreadHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadHeap* heap, void* allocation);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4(ScriptAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_4

// @f4 0x141370440  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_5

// @f4 0x141370490  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_6

// @f4 0x1413704e0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7 {
struct MemoryManager;
struct ScratchHeap;
struct ScratchAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ScratchHeap* heap, void* allocation);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7(ScratchAllocator* allocator, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScratchHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_7

// @f4 0x141370530  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_LocationStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x141370580  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_8

// @f4 0x1413705d0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_9

// @f4 0x141370620  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10

// @f4 0x141370670  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_11

// @f4 0x1413706c0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_12

// @f4 0x141370710  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13

// @f4 0x141370760  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_BoolStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_BoolStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_BoolStoryEventArgConverter

// @f4 0x1413707b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_14

// @f4 0x141370800  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_FormStoryEventArgConverter {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_FormStoryEventArgConverter(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x141370850  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_15

// @f4 0x1413708a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_16

// @f4 0x1413708f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_17

// @f4 0x141370940  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_18

// @f4 0x141370990  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_19

// @f4 0x1413709e0  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_UIntStoryEventArgConverter_EmptyStoryEventArgConverter(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x142ad4960  game/script/BGSGameScriptUtils.cpp:1082
extern uint32_t GameScript_ConverterLock_uiLockCount;

void init_GameScript_ConverterLock()
{
    GameScript_ConverterLock_uiLockCount = 0;
}

// @f4 0x142ad4970  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptUtils {
extern float DEG_1_BGSGameScriptUtils;
extern float DEG_15_BGSGameScriptUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptUtils()
{
    DEG_15_BGSGameScriptUtils = DEG_1_BGSGameScriptUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptUtils

// @f4 0x142ad4990  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptUtils {
extern float DEG_TO_RAD_BGSGameScriptUtils;
extern float DEG_1_BGSGameScriptUtils;

void init_DEG_1_BGSGameScriptUtils()
{
    DEG_1_BGSGameScriptUtils = DEG_TO_RAD_BGSGameScriptUtils;
}
}   // namespace ns_init_DEG_1_BGSGameScriptUtils

// @f4 0x142ad49b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptUtils, 0);
}

// @f4 0x142ad49c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSGameScriptUtils;
extern float fBS2HkScaleSC_BGSGameScriptUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptUtils()
{
    fBS2HkScaleSC_BGSGameScriptUtils = 1.0f / fHk2BSScaleSC_BGSGameScriptUtils;
}

// @f4 0x142ad49e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptUtils {
extern float DEG_15_BGSGameScriptUtils;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptUtils()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptUtils = DEG_15_BGSGameScriptUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptUtils

// @f4 0x142ad4a00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptUtils {
extern float DEG_1_BGSGameScriptUtils;
extern float fSmallAngleS_BGSGameScriptUtils;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptUtils()
{
    fSmallAngleS_BGSGameScriptUtils = DEG_1_BGSGameScriptUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptUtils

// @f4 0x142ad4a20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptUtils {
extern float DEG_1_BGSGameScriptUtils;
extern float fSmallAngleSpeedS_BGSGameScriptUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptUtils()
{
    fSmallAngleSpeedS_BGSGameScriptUtils = DEG_1_BGSGameScriptUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptUtils

// @f4 0x142ad4a40  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptUtils;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptUtils, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils

// @f4 0x142ad4a70  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptUtils[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptUtils, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils

// @f4 0x142ad4aa0  game/script/BGSGameScriptUtils.cpp:40
namespace ns_init_GameScript_sNoneObjNameC {
class BSFixedString;
extern BSFixedString sNoneObjNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sNoneObjNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sNoneObjNameC()
{
    BSFixedString_ctor_char(&sNoneObjNameC, "None");
    atexit_atonexit(atexit_GameScript_sNoneObjNameC);
}
}   // namespace ns_init_GameScript_sNoneObjNameC

// @f4 0x142ad4ad0  game/script/BGSGameScriptUtils.cpp:595
namespace ns_init_GameScript_sOnStoryActivateActorEventNameC {

extern FixedString sOnStoryActivateActorEventNameC;
extern void BSFixedString_ctor_char(FixedString*, const char*);
extern void atexit_GameScript_sOnStoryActivateActorEventNameC();
extern int atexit_atonexit(void (*)());

int init_GameScript_sOnStoryActivateActorEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryActivateActorEventNameC, "OnStoryActivateActor");
    return atexit_atonexit(&atexit_GameScript_sOnStoryActivateActorEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryActivateActorEventNameC

// @f4 0x142ad4b00  game/script/BGSGameScriptUtils.cpp:618
namespace ns_init_GameScript_sOnStoryActorAttachEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryActorAttachEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryActorAttachEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryActorAttachEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryActorAttachEventNameC, "OnStoryActorAttach");
    atexit_atonexit(atexit_GameScript_sOnStoryActorAttachEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryActorAttachEventNameC

// @f4 0x142ad4b30  game/script/BGSGameScriptUtils.cpp:596
namespace ns_init_GameScript_sOnStoryAddToPlayerEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryAddToPlayerEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryAddToPlayerEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryAddToPlayerEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryAddToPlayerEventNameC, "OnStoryAddToPlayer");
    atexit_atonexit(atexit_GameScript_sOnStoryAddToPlayerEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryAddToPlayerEventNameC

// @f4 0x142ad4b60  game/script/BGSGameScriptUtils.cpp:616
namespace ns_init_GameScript_sOnStoryArrestEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryArrestEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryArrestEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryArrestEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryArrestEventNameC, "OnStoryArrest");
    atexit_atonexit(atexit_GameScript_sOnStoryArrestEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryArrestEventNameC

// @f4 0x142ad4b90  game/script/BGSGameScriptUtils.cpp:589
namespace ns_init_GameScript_sOnStoryAssaultActorEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryAssaultActorEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryAssaultActorEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryAssaultActorEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryAssaultActorEventNameC, "OnStoryAssaultActor");
    atexit_atonexit(atexit_GameScript_sOnStoryAssaultActorEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryAssaultActorEventNameC

// @f4 0x142ad4bc0  game/script/BGSGameScriptUtils.cpp:620
namespace ns_init_GameScript_sOnStoryAttractionObjectEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryAttractionObjectEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryAttractionObjectEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryAttractionObjectEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryAttractionObjectEventNameC, "OnStoryAttractionObject");
    atexit_atonexit(atexit_GameScript_sOnStoryAttractionObjectEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryAttractionObjectEventNameC

// @f4 0x142ad4bf0  game/script/BGSGameScriptUtils.cpp:607
namespace ns_init_GameScript_sOnStoryBribeNPCEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryBribeNPCEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryBribeNPCEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryBribeNPCEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryBribeNPCEventNameC, "OnStoryBribeNPC");
    atexit_atonexit(atexit_GameScript_sOnStoryBribeNPCEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryBribeNPCEventNameC

// @f4 0x142ad4c20  game/script/BGSGameScriptUtils.cpp:617
namespace ns_init_GameScript_sOnStoryCastMagicEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryCastMagicEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryCastMagicEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryCastMagicEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryCastMagicEventNameC, "OnStoryCastMagic");
    atexit_atonexit(atexit_GameScript_sOnStoryCastMagicEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryCastMagicEventNameC

// @f4 0x142ad4c50  game/script/BGSGameScriptUtils.cpp:590
namespace ns_init_GameScript_sOnStoryChangeLocationEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryChangeLocationEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryChangeLocationEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryChangeLocationEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryChangeLocationEventNameC, "OnStoryChangeLocation");
    atexit_atonexit(atexit_GameScript_sOnStoryChangeLocationEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryChangeLocationEventNameC

// @f4 0x142ad4c80  game/script/BGSGameScriptUtils.cpp:591
namespace ns_init_GameScript_sOnStoryClearLocationEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryClearLocationEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryClearLocationEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryClearLocationEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryClearLocationEventNameC, "OnStoryClearLocation");
    atexit_atonexit(atexit_GameScript_sOnStoryClearLocationEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryClearLocationEventNameC

// @f4 0x142ad4cb0  game/script/BGSGameScriptUtils.cpp:598
namespace ns_init_GameScript_sOnStoryCraftItemEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryCraftItemEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryCraftItemEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryCraftItemEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryCraftItemEventNameC, "OnStoryCraftItem");
    atexit_atonexit(atexit_GameScript_sOnStoryCraftItemEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryCraftItemEventNameC

// @f4 0x142ad4ce0  game/script/BGSGameScriptUtils.cpp:615
namespace ns_init_GameScript_sOnStoryCrimeGoldEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryCrimeGoldEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryCrimeGoldEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryCrimeGoldEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryCrimeGoldEventNameC, "OnStoryCrimeGold");
    atexit_atonexit(atexit_GameScript_sOnStoryCrimeGoldEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryCrimeGoldEventNameC

// @f4 0x142ad4d10  game/script/BGSGameScriptUtils.cpp:601
namespace ns_init_GameScript_sOnStoryCureEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryCureEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryCureEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryCureEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryCureEventNameC, "OnStoryCure");
    atexit_atonexit(atexit_GameScript_sOnStoryCureEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryCureEventNameC

// @f4 0x142ad4d40  game/script/BGSGameScriptUtils.cpp:593
namespace ns_init_GameScript_sOnStoryDialogueEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryDialogueEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryDialogueEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryDialogueEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryDialogueEventNameC, "OnStoryDialogue");
    atexit_atonexit(atexit_GameScript_sOnStoryDialogueEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryDialogueEventNameC

// @f4 0x142ad4d70  game/script/BGSGameScriptUtils.cpp:603
namespace ns_init_GameScript_sOnStoryDiscoverDeadBodyEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryDiscoverDeadBodyEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryDiscoverDeadBodyEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryDiscoverDeadBodyEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryDiscoverDeadBodyEventNameC, "OnStoryDiscoverDeadBody");
    atexit_atonexit(atexit_GameScript_sOnStoryDiscoverDeadBodyEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryDiscoverDeadBodyEventNameC

// @f4 0x142ad4da0  game/script/BGSGameScriptUtils.cpp:613
namespace ns_init_GameScript_sOnStoryEscapeJailEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryEscapeJailEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryEscapeJailEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryEscapeJailEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryEscapeJailEventNameC, "OnStoryEscapeJail");
    atexit_atonexit(atexit_GameScript_sOnStoryEscapeJailEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryEscapeJailEventNameC

// @f4 0x142ad4dd0  game/script/BGSGameScriptUtils.cpp:608
namespace ns_init_GameScript_sOnStoryFlatterNPCEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryFlatterNPCEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryFlatterNPCEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryFlatterNPCEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryFlatterNPCEventNameC, "OnStoryFlatterNPC");
    atexit_atonexit(atexit_GameScript_sOnStoryFlatterNPCEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryFlatterNPCEventNameC

// @f4 0x142ad4e00  game/script/BGSGameScriptUtils.cpp:622
namespace ns_init_GameScript_sOnStoryHackTerminalEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryHackTerminalEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryHackTerminalEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryHackTerminalEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryHackTerminalEventNameC, "OnStoryHackTerminal");
    atexit_atonexit(atexit_GameScript_sOnStoryHackTerminalEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryHackTerminalEventNameC

// @f4 0x142ad4e30  game/script/BGSGameScriptUtils.cpp:594
namespace ns_init_GameScript_sOnStoryHelloEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryHelloEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryHelloEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryHelloEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryHelloEventNameC, "OnStoryHello");
    atexit_atonexit(atexit_GameScript_sOnStoryHelloEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryHelloEventNameC

// @f4 0x142ad4e60  game/script/BGSGameScriptUtils.cpp:604
namespace ns_init_GameScript_sOnStoryIncreaseLevelEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryIncreaseLevelEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryIncreaseLevelEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryIncreaseLevelEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryIncreaseLevelEventNameC, "OnStoryIncreaseLevel");
    atexit_atonexit(atexit_GameScript_sOnStoryIncreaseLevelEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryIncreaseLevelEventNameC

// @f4 0x142ad4e90  game/script/BGSGameScriptUtils.cpp:606
class BSFixedString;
extern BSFixedString sOnStoryIntimidateNPCEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryIntimidateNPCEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryIntimidateNPCEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryIntimidateNPCEventNameC, "OnStoryIntimidateNPC");
    atexit_atonexit(atexit_GameScript_sOnStoryIntimidateNPCEventNameC);
}

// @f4 0x142ad4ec0  game/script/BGSGameScriptUtils.cpp:621
namespace ns_init_GameScript_sOnStoryIronSightsEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryIronSightsEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryIronSightsEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryIronSightsEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryIronSightsEventNameC, "OnStoryIronSights");
    atexit_atonexit(atexit_GameScript_sOnStoryIronSightsEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryIronSightsEventNameC

// @f4 0x142ad4ef0  game/script/BGSGameScriptUtils.cpp:611
namespace ns_init_GameScript_sOnStoryJailEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryJailEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryJailEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryJailEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryJailEventNameC, "OnStoryJail");
    atexit_atonexit(atexit_GameScript_sOnStoryJailEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryJailEventNameC

// @f4 0x142ad4f20  game/script/BGSGameScriptUtils.cpp:588
namespace ns_init_GameScript_sOnStoryKillActorEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryKillActorEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryKillActorEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryKillActorEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryKillActorEventNameC, "OnStoryKillActor");
    atexit_atonexit(atexit_GameScript_sOnStoryKillActorEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryKillActorEventNameC

// @f4 0x142ad4f50  game/script/BGSGameScriptUtils.cpp:619
namespace ns_init_GameScript_sOnStoryLocationLoadedEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryLocationLoadedEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryLocationLoadedEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryLocationLoadedEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryLocationLoadedEventNameC, "OnStoryLocationLoaded");
    atexit_atonexit(atexit_GameScript_sOnStoryLocationLoadedEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryLocationLoadedEventNameC

// @f4 0x142ad4f80  game/script/BGSGameScriptUtils.cpp:623
namespace ns_init_GameScript_sOnStoryMineExplosionEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryMineExplosionEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryMineExplosionEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryMineExplosionEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryMineExplosionEventNameC, "OnStoryMineExplosion");
    atexit_atonexit(atexit_GameScript_sOnStoryMineExplosionEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryMineExplosionEventNameC

// @f4 0x142ad4fb0  game/script/BGSGameScriptUtils.cpp:602
namespace ns_init_GameScript_sOnStoryNewVoicePowerEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryNewVoicePowerEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryNewVoicePowerEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryNewVoicePowerEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryNewVoicePowerEventNameC, "OnStoryNewVoicePower");
    atexit_atonexit(atexit_GameScript_sOnStoryNewVoicePowerEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryNewVoicePowerEventNameC

// @f4 0x142ad4fe0  game/script/BGSGameScriptUtils.cpp:610
namespace ns_init_GameScript_sOnStoryPayFineEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryPayFineEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryPayFineEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryPayFineEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryPayFineEventNameC, "OnStoryPayFine");
    atexit_atonexit(atexit_GameScript_sOnStoryPayFineEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryPayFineEventNameC

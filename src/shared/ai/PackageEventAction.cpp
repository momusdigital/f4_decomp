// Functions of shared/ai/PackageEventAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/TESTopic.h"
#include "types/BGSTopicSubtypeUnion.h"
#include "types/PackageEventAction.h"
#include "enums/PACK_EVENT_ACTION_TYPE.h"

// @f4 0x140725120  shared/ai/PackageEventAction.cpp:55
namespace ns_PackageEventAction_ctor {
struct BGSTopicSubtypeUnion
{
	char data[0x8];
};

struct PackageEventAction
{
	unsigned __int64 pIdle;
	unsigned int eType;
	BGSTopicSubtypeUnion TopicSubtypeUnion;
};
void BGSTopicSubtypeUnion_ctor(void* apThis);

PackageEventAction* PackageEventAction_ctor(PackageEventAction* apThis)
{
	BGSTopicSubtypeUnion_ctor(&apThis->TopicSubtypeUnion);
	apThis->pIdle = 0;
	apThis->eType = PEAT_BEGIN;
	return apThis;
}
}   // namespace ns_PackageEventAction_ctor

// @f4 0x140725150  shared/ai/PackageEventAction.cpp:62
namespace ns_PackageEventAction_dtor {



void BGSTopicSubtypeUnion_SetTopic(void*, unsigned int);
void BGSTopicSubtypeUnion_dtor(void*);

void PackageEventAction_dtor(PackageEventAction* apThis)
{
	apThis->pIdle = 0;
	BGSTopicSubtypeUnion_SetTopic(&apThis->TopicSubtypeUnion, 0);
	BGSTopicSubtypeUnion_dtor(&apThis->TopicSubtypeUnion);
}
}   // namespace ns_PackageEventAction_dtor

// @f4 0x140725180  shared/ai/PackageEventAction.cpp:72
extern "C" void BGSTopicSubtypeUnion_GetTopicInfo(void* param_rcx, void* param_rdx, uint32_t param_r8, void* param_r9);

void PackageEventAction_GetTopicInfo(void* self, void* apSpeaker)
{
    void* stack_buffer_r9;
    BGSTopicSubtypeUnion_GetTopicInfo((uint8_t*)self + 0xC, apSpeaker, 0, &stack_buffer_r9);
}

// @f4 0x1407251b0  shared/ai/PackageEventAction.cpp:118
namespace ns_PackageEventAction_Load {
struct TESFile;
struct TESIdleForm;

// src: PDB 1.10.155
void BGSTopicSubtypeUnion_SetTopic(BGSTopicSubtypeUnion* aUnion, TESTopic* aTopic);
void BGSTopicSubtypeUnion_Load(BGSTopicSubtypeUnion* aUnion, TESFile* aFile);
int TESFile_GetTESChunk(TESFile* aFile);
void TESFile_NextChunk(TESFile* aFile);
void TESFile_GetChunkData_uint(TESFile* aFile, unsigned int* outData, unsigned int aSize);


// src: PDB 1.10.155
struct PackageEventAction
{
  TESIdleForm* pIdle;
  int eType;
  BGSTopicSubtypeUnion topicSubtype;
    void Load(TESFile* apFile);
};

// PackageEventAction::Load  // src: PDB 1.10.155
void PackageEventAction::Load(TESFile* apFile)
{
  unsigned int iid;
  pIdle = nullptr;
  BGSTopicSubtypeUnion_SetTopic(&topicSubtype, nullptr);

  while (true)
  {
    int chunk = TESFile_GetTESChunk(apFile);
    switch (chunk)
    {
    case 0x4d414e49:
      TESFile_GetChunkData_uint(apFile, &iid, 4);
      pIdle = reinterpret_cast<TESIdleForm*>(static_cast<size_t>(iid));
      break;
    case 0x4d414e54:
      TESFile_GetChunkData_uint(apFile, &iid, 4);
      BGSTopicSubtypeUnion_SetTopic(&topicSubtype, reinterpret_cast<TESTopic*>(static_cast<size_t>(iid)));
      return;
    case 0x4f544450:
      BGSTopicSubtypeUnion_Load(&topicSubtype, apFile);
      return;
    }
    TESFile_NextChunk(apFile);
  }
}
}   // namespace ns_PackageEventAction_Load

// @f4 0x140725270  shared/ai/PackageEventAction.cpp:155
namespace ns_PackageEventAction_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BGSTopicSubtypeUnion_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_6e)(uint64_t);

extern unsigned char TESIdleForm_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t PackageEventAction_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(self);
    outputValue1 = value101;
    const uint64_t callResult281 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult281);
    const uint32_t value461 = outputValue1;
    const uint64_t callResult501 = TESForm_GetFormByNumericID(value461);
    const uint64_t callResult821 = RTDynamicCast(callResult501, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESIdleForm_RTTI_Type_Descriptor), 0);
    if (!(callResult821 == 0)) {
        *reinterpret_cast<uint64_t*>(self) = callResult821;
    } else {
        const uint32_t value971 = outputValue1;
        if (!(value971 == 0)) {
            const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(apOwner);
            (*reinterpret_cast<const MemberCallback_6e*>(value1041 + 0x1c8))(apOwner);
            *reinterpret_cast<uint64_t*>(self) = 0;
        }
    }
    const uint64_t callResult1301 = BGSTopicSubtypeUnion_InitItem(self + 0xc, apOwner);
    return callResult1301;
}
}   // namespace ns_PackageEventAction_InitItem

// @f4 0x140725310  shared/ai/PackageEventAction.cpp:94
uint64_t BGSTopicSubtypeUnion_Compare(uint64_t, uint64_t);

bool PackageEventAction_Compare(uint64_t self, uint64_t apCompare)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apCompare);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value2 == value1)) {
        return static_cast<bool>(1);
    }
    const uint64_t callResult1 = BGSTopicSubtypeUnion_Compare((self + 12), (apCompare + 12));
    return static_cast<uint8_t>(callResult1) != 0;
}

// @f4 0x140725340  shared/ai/PackageEventAction.cpp:86
namespace ns_PackageEventAction_Copy {
struct Arg1;
struct PackageEventAction;


struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	BGSTopicSubtypeUnion kc;
};

struct Memberc_Object
{
	char data[0x8];
};

struct PackageEventAction
{
	unsigned __int64 pIdle;
	unsigned int eType;
	Memberc_Object TopicSubtypeUnion;
    void Copy(Arg1* apArg1);
};

void BGSTopicSubtypeUnion_Copy(void*, void*);

void PackageEventAction::Copy(Arg1* apCopy)
{
	pIdle = apCopy->u0;
	BGSTopicSubtypeUnion_Copy(&TopicSubtypeUnion, &apCopy->kc);
	unsigned int v0 = apCopy->u8;
	eType = v0;
}
}   // namespace ns_PackageEventAction_Copy

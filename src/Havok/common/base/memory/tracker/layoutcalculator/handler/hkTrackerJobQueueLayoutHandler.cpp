// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "fields/hkTrackerLayoutCalculator.h"

// @f4 0x141ac5ef0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.cpp:18
extern uint64_t hkString_strCmp(uint64_t, uint64_t);
extern uint64_t hkTrackerTypeTreeCache_newNode(uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_getLayout(uint64_t, uint64_t);
extern void hkTrackerLayoutCalculator_getReferencesRecursive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkTrackerJobQueueLayoutHandler_getReferences(uint64_t self,uint64_t curBlock,int64_t curData,uint64_t curType, int64_t layoutCalc,uint64_t newBlocks)
{
  uint64_t typeCache_m_pntr;
  uint32_t *value2;
  int strCmp;
  int64_t layout;
  uint32_t *value5;
  uint64_t *value6;
  int index;
  int64_t index2;

  typeCache_m_pntr = *(uint64_t *)&((fields::hkTrackerLayoutCalculator *)layoutCalc)->m_typeCache_m_pntr;
  layout = hkTrackerLayoutCalculator_getLayout((uint64_t)(layoutCalc), (uint64_t)(curType));
  index = 0;
  if (0 < *(int *)(layout + 0x20)) {
    index2 = 0;
    do {
      value5 = (uint32_t *)hkTrackerTypeTreeCache_newNode((uint64_t)(typeCache_m_pntr), (uint64_t)(0x13));
      value6 = (uint64_t *)(*(int64_t *)(layout + 0x18) + index2);
      value2 = (uint32_t *)*value6;
      *value5 = *value2;
      *(uint64_t *)(value5 + 2) = *(uint64_t *)(value2 + 2);
      *(uint64_t *)(value5 + 4) = *(uint64_t *)(value2 + 4);
      value5[6] = value2[6];
      *(uint64_t *)(value5 + 8) = *(uint64_t *)(value2 + 8);
      *(uint64_t *)(value5 + 10) = *(uint64_t *)(value2 + 10);
      strCmp = (int)hkString_strCmp((uint64_t)(value6[2]), (uint64_t)("m_queueSemaphores"));
      if (strCmp == 0) {
        value5[6] = 5;
      }
      else {
        strCmp = (int)hkString_strCmp((uint64_t)(value6[2]), (uint64_t)("m_jobFuncs"));
        if (strCmp == 0) {
          value5[6] = 0xf;
        }
      }
      hkTrackerLayoutCalculator_getReferencesRecursive((uint64_t)(layoutCalc), (uint64_t)(curBlock), (uint64_t)((uint64_t)*(uint16_t *)(value6 + 1) + curData), (uint64_t)(value5), (uint64_t)(newBlocks));
      index = index + 1;
      index2 = index2 + 0x20;
    } while (index < *(int *)(layout + 0x20));
  }
  return;
}

// @f4 0x141ac6030  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.cpp:53
namespace ns_hkTrackerJobQueueLayoutHandler_getSize {
// src: PC_PDB_2019 0x141ac6030

class hkTrackerTypeTreeNode;
class hkTrackerLayoutCalculator;

class hkTrackerJobQueueLayoutHandler
{
public:
    virtual unsigned __int64 getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator);
};

unsigned __int64 hkTrackerJobQueueLayoutHandler::getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator)
{
    return 0x350;
}
}   // namespace ns_hkTrackerJobQueueLayoutHandler_getSize

// @f4 0x141ac6040  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.cpp:63
extern uint64_t hkString_strCmp(uint64_t, uint64_t);
extern uint64_t hkTrackerTypeTreeCache_newNode(uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_getLayout(uint64_t, uint64_t);
extern void hkTrackerLayoutCalculator_getReferencesRecursive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkTrackerJobQueueDynamicDataLayoutHandler_getReferences(uint64_t self,uint64_t curBlock,int64_t curData,uint64_t curType, int64_t layoutCalc,uint64_t newBlocks)
{
  uint64_t typeCache_m_pntr;
  int64_t value2;
  uint32_t *value3;
  int strCmp;
  int64_t layout;
  uint32_t *value6;
  int64_t index2;
  int index;

  typeCache_m_pntr = *(uint64_t *)&((fields::hkTrackerLayoutCalculator *)layoutCalc)->m_typeCache_m_pntr;
  layout = hkTrackerLayoutCalculator_getLayout((uint64_t)(layoutCalc), (uint64_t)(curType));
  index = 0;
  if (0 < *(int *)(layout + 0x20)) {
    index2 = 0;
    do {
      value6 = (uint32_t *)hkTrackerTypeTreeCache_newNode((uint64_t)(typeCache_m_pntr), (uint64_t)(0x13));
      value2 = *(int64_t *)(layout + 0x18);
      value3 = *(uint32_t **)(value2 + index2);
      *value6 = *value3;
      *(uint64_t *)(value6 + 2) = *(uint64_t *)(value3 + 2);
      *(uint64_t *)(value6 + 4) = *(uint64_t *)(value3 + 4);
      value6[6] = value3[6];
      *(uint64_t *)(value6 + 8) = *(uint64_t *)(value3 + 8);
      *(uint64_t *)(value6 + 10) = *(uint64_t *)(value3 + 10);
      strCmp = (int)hkString_strCmp((uint64_t)(*(uint64_t *)(value2 + 0x10 + index2)), (uint64_t)("m_jobQueue"));
      if (strCmp == 0) {
        value6[6] = 0x14;
      }
      hkTrackerLayoutCalculator_getReferencesRecursive((uint64_t)(layoutCalc), (uint64_t)(curBlock), (uint64_t)((uint64_t)*(uint16_t *)(value2 + 8 + index2) + curData), (uint64_t)(value6), (uint64_t)(newBlocks));
      index = index + 1;
      index2 = index2 + 0x20;
    } while (index < *(int *)(layout + 0x20));
  }
  return;
}

// @f4 0x141ac6160  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.cpp:93
// hkTrackerJobQueueDynamicDataLayoutHandler::getSize - reports the fixed layout size.
unsigned __int64 hkTrackerJobQueueDynamicDataLayoutHandler_getSize()
{
    return 0x220;
}

// @f4 0x141ac6170
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


Object2* hkTrackerTypeTreeNode_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    return apArg1;
}

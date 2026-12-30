#include "hkbContext.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
template <>
inline void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate() {
  _clearAndDeallocate(hkContainerTempAllocator_s_alloc);
}
class hkbBehaviorGraph;
template <class T, class A> class hkStringMap {
public:
  hkResult hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_get(hkUlong key, hkUlong *out) const;
};
class hkbEvaluateExpressionModifier {
  static int getEventId(hkbBehaviorGraph *, const char *);
  static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf &);
  static bool parseLHS(hkStringBuf &, hkStringBuf &, int &, int &,
                       const hkbContext *,
                       const hkStringMap<int, hkContainerHeapAllocator> *);
};
extern const char str_empty_12[], str_assignmentStr_is_missing[];
// src: PC_PDB_2019 0x141ed17c0
bool hkbEvaluateExpressionModifier::parseLHS(
    hkStringBuf &expression, hkStringBuf &errorStr, int &assignmentEventIndex,
    int &assignmentVariableIndex, const hkbContext *context,
    const hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap) {
  bool ok = true;
  expression.replace('\t', ' ');
  expression.replace('\n', ' ');
  int pos = expression.indexOf(" if ");
  if (pos == -1)
    pos = expression.indexOf(" if(");
  if (pos != -1) {
    hkStringBuf assignmentStr(expression.cString(), pos);
    removeWhiteSpacesFromBeginAndEnd(assignmentStr);
    expression.chompStart(pos + 3);
    if (context) {
      assignmentEventIndex =
          getEventId(context->m_behavior, assignmentStr.cString());
      if (assignmentEventIndex == -1) {
        errorStr += "Invalid event name: ";
        errorStr += assignmentStr.cString();
        errorStr += str_empty_12;
        ok = false;
      }
    }
  } else if ((pos = expression.indexOf('=')) != -1) {
    hkStringBuf assignmentStr(expression.cString(), pos);
    removeWhiteSpacesFromBeginAndEnd(assignmentStr);
    expression.chompStart(pos + 1);
    if (varNameToIdMap) {
      hkUlong index;
      if (varNameToIdMap->hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_get(
              reinterpret_cast<hkUlong>(assignmentStr.cString()), &index) ==
          HK_SUCCESS)
        assignmentVariableIndex = (int)index;
      else {
        errorStr += "Invalid variable name: ";
        errorStr += assignmentStr.cString();
        errorStr += str_empty_12;
        ok = false;
      }
    }
  } else if (!context && !varNameToIdMap) {
    errorStr += str_assignmentStr_is_missing;
    ok = false;
  }
  return ok;
}

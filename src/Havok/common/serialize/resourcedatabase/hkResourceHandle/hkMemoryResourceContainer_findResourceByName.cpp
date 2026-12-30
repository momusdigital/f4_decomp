#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkResourceBase.h"
#include "types/hkResourceHandle.h"
#include "types/hkResourceContainer.h"

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
template <>
inline void hkArray<char, hkContainerTempAllocator>::clearAndDeallocate() {
  _clearAndDeallocate(hkContainerTempAllocator_s_alloc);
}

class hkMemoryResourceHandle : public hkResourceHandle {};
class hkMemoryResourceContainer : public hkResourceContainer {
  hkStringPtr m_name;
  hkMemoryResourceContainer *m_parent;
  hkArray<hkRefPtr<hkMemoryResourceHandle>> m_resourceHandles;

public:
  virtual hkResourceHandle *findResourceByName(const char *, const hkClass *,
                                               const hkResourceHandle *) const;
};
extern int hkError_messageWarning(int, const char *, const char *, int);
// src: PC_PDB_2019 0x141ef8690
hkResourceHandle *hkMemoryResourceContainer::findResourceByName(
    const char *objectName, const hkClass *klass,
    const hkResourceHandle *prevObject) const {
  int i = 0;
  while (prevObject && i < m_resourceHandles.getSize() &&
         m_resourceHandles[i++].val() != prevObject) {
    // Resume the search just after the previous handle.
  }
  for (; i < m_resourceHandles.getSize(); ++i) {
    hkResourceHandle *handle = m_resourceHandles[i].val();
    if (objectName) {
      hkStringBuf nameBuffer;
      if (hkString::strCmp(objectName, handle->getName(nameBuffer)))
        continue;
    }
    if (!klass)
      return handle;
    const hkClass *actual = handle->getClass();
    if (klass == actual || klass->isSuperClass(*actual))
      return handle;
    if (objectName) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      const char *actualName = actual->getName();
      const char *expectedName = klass->getName();
      ostr << "Class mismatch, cannot resolve link: " << expectedName
           << " != " << actualName;
      hkError_messageWarning(0xf034ed22, assertBuf,
                    "ResourceDatabase\\hkResourceHandle.cpp", 312);
      return 0;
    }
  }
  return 0;
}

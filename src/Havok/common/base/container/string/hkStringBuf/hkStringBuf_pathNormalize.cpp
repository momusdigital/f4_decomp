#include "hkPlanarPrelude.h"

#include "havok_base.h"

// src: PC_PDB_2019 0x14175ca10
void hkStringBuf::pathNormalize() {
  hkStringBuf path(*this);
  path.replace('\\', '/');
  const char *prefix = path.startsWith("//")  ? "//"
                       : path.startsWith("/") ? "/"
                                              : "";
  hkArray<const char *>::Temp oldBits;
  path.split('/', oldBits);
  hkArray<const char *>::Temp newBits;
  int removable = 0;
  for (int i = 0; i < oldBits.getSize(); ++i) {
    if (!hkString::strCmp("..", oldBits[i])) {
      if (removable) {
        newBits.popBack();
        --removable;
      } else {
        newBits.pushBack(oldBits[i]);
      }
    } else if (hkString::strCmp(".", oldBits[i]) &&
               hkString::strCmp(oldBits[i], "")) {
      ++removable;
      newBits.pushBack(oldBits[i]);
    }
  }
  *this = prefix;
  for (int i = 0; i < newBits.getSize(); ++i)
    pathAppend(newBits[i]);
}

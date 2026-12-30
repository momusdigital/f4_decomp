#include "hkPlanarPrelude.h"
#include "havok_base.h"

template <class Words>
struct hkBitFieldStorage {
  Words m_words;
  int m_numBits;
  int getSize() const { return m_numBits; }
  void resize(int startBit, int numBits) {
    m_numBits = numBits;
    const int numWords = ((numBits + 31) >> 5);
    m_words.setSize(numWords);
  }
};

template <class Storage>
class hkBitFieldBase {
public:
  Storage m_storage;
  int getSize() const { return m_storage.getSize(); }
  void resize(int startBit, int numBits) { m_storage.resize(startBit, numBits); }
  void fillUnusedBits(int fillValue);
  void assignRange(int startBit, int numBits, int bitVal);
  void setSizeAndFill(int startBit, int numNewBits, int fillValue);
};

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::fillUnusedBits(int fillValue) {
  int arrayIndex = (getSize() - 1) >> 5;
  hkUint32 &word = m_storage.m_words[arrayIndex];
  int usedBitsInLastWord = getSize() - (arrayIndex << 5);
  if (usedBitsInLastWord < 32) {
    int a = 0xffffffff;
    a <<= usedBitsInLastWord;
    if (fillValue == 0) {
      a = ~a;
      word &= a;
    } else {
      word |= a;
    }
  }
}

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::assignRange(int startBit, int numBits, int bitVal) {
  const int endBit = startBit + numBits;
  const int sWord = (startBit >> 5);
  const int eWord = (endBit >> 5);
  const int sMask = (-1 << (startBit & 31));
  const int eMask = ~(-1 << (endBit & 31));
  const hkUint32 c = (hkUint32)-bitVal;
  hkUint32 *__restrict words = m_storage.m_words.begin();
  if (sWord != eWord) {
    words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
    if (eMask) {
      words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
    }
    hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
  } else {
    const int mask = sMask & eMask;
    if (mask) {
      words[sWord] = (words[sWord] & (~mask)) | (c & mask);
    }
  }
}

// src: PC_PDB_2019 0x140fa0db0
template <class Storage>
void hkBitFieldBase<Storage>::setSizeAndFill(int startBit, int numNewBits, int fillValue) {
  const int numOrigBits = getSize();
  if ((numOrigBits > 0) && (numOrigBits < numNewBits)) {
    fillUnusedBits(fillValue);
  }
  resize(startBit, numNewBits);
  if (numNewBits > numOrigBits) {
    assignRange(numOrigBits, numNewBits - numOrigBits, fillValue);
  }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::setSizeAndFill(int, int, int);

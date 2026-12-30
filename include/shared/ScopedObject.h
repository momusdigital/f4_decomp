#pragma once
#include "f4_common.h"

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

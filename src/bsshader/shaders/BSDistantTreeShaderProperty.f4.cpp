// Functions of bsshader/shaders/BSDistantTreeShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "types/BSRenderPass.h"

// @f4 0x142889050  bsshader/shaders/BSDistantTreeShaderProperty.cpp:28
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// NiPointer as the constructor below uses it: built from a pointer (counted) and assigned one with the counting
// assignment. A separate name so the unit keeps the one NiPointer definition the other sources use.
template <class T>
class NiPointerCounted : public NiPointer<T>
{
public:
	NiPointerCounted(T* a_object = 0)
	{
		this->m_object = a_object;
		if (this->m_object) {
			_InterlockedIncrement(&this->m_object->m_refCount);
		}
	}

	NiPointerCounted& operator=(T* a_object)
	{
		if (this->m_object != a_object) {
			if (a_object) {
				_InterlockedIncrement(&a_object->m_refCount);
			}
			T* old = this->m_object;
			this->m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}
};

// The base part, built by its constructor BSShaderProperty_ctor.
struct __declspec(novtable) BSShaderProperty
{
	BSShaderProperty() { BSShaderProperty_ctor(); }
	virtual ~BSShaderProperty();
	void BSShaderProperty_ctor();

	uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;  // 08-3F
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68;         // 40-6F
};

// src: RTTI (??_7BSDistantTreeShaderProperty@@6B@, the vtable this constructor installs)
struct BSDistantTreeShaderProperty : BSShaderProperty
{
	BSDistantTreeShaderProperty();
	virtual ~BSDistantTreeShaderProperty();

	unsigned int m_unk70;  // 70
	NiPointerCounted<NiRefObject> m_object78;  // 78
	BSRenderPass* m_unk80;  // 80
};

// Sets the value at +0x70 to 0x4b, assigns null to the pointer at +0x78 (it starts null), clears the field at +0x80.
BSDistantTreeShaderProperty::BSDistantTreeShaderProperty()
{
	m_unk70 = 0x4b;
	m_object78 = 0;
	m_unk80 = 0;
}

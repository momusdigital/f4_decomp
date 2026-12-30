// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/ScrapHeap.h"

// @f4 0x1426e3d10  bsscript/BSScriptObjectBindPolicy.cpp:855
namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoSize {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
 static MemoryManager& GetInstance(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
 void Deallocate(void*,bool);
protected:static void UpdateInitState(char*,unsigned*);
};
class BSFixedString {public:const char* pData;~BSFixedString();};
namespace BSScript {
// src: PC_PDB_2019 bsscript/bsscriptboundscript.h:31
class BoundScript : public BSIntrusiveRefCounted {
public:
 BSFixedString sType;
 enum DiffType {None};
 DiffType eDiffType:3;
 unsigned uiPropertyCount:29;
 void ClearProperties();
 ~BoundScript(){ClearProperties();}
 static void operator delete(void* object){MemoryManager::GetInstance().Deallocate(object,false);}
};
}
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {
public:T* pObject;
 ~BSTSmartPointer(){T* object=pObject;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 T* get()const{return pObject;}
};
class BSScrapArrayAllocator {
public:ScrapHeap* pScrapHeap;void* pBuffer;unsigned uiAllocSize;
 BSScrapArrayAllocator():pScrapHeap(0),pBuffer(0),uiAllocSize(0){}
 void Deallocate();
};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:
 BSTArray(){BSTArrayBase_ctor(this);}
 ~BSTArray(){
  T* current=static_cast<T*>(this->pBuffer);
  if(current){if(this->size){size_t remaining=this->size;do{current->~T();++current;}while(--remaining);}this->Deallocate();this->size=0;}
  BSTArrayBase_dtor(this);
 }
 BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(this->size==0?0:static_cast<T*>(this->pBuffer));}
 BSTArrayIterator<T> end(){return BSTArrayIterator<T>(this->size==0?0:static_cast<T*>(this->pBuffer)+this->size);}
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator>{};
namespace BSScript {
// ABI views of the existing interface slots.
class IObjectHandlePolicy {
public:const void* const* pVtable;
 unsigned __int64 GetEmptyHandle(){typedef unsigned __int64(*Method)(IObjectHandlePolicy*);return reinterpret_cast<Method>(pVtable[6])(this);}
};
class IVirtualMachine {
public:const void* const* pVtable;
 IObjectHandlePolicy* GetObjectHandlePolicy(){typedef IObjectHandlePolicy*(*Method)(IVirtualMachine*);return reinterpret_cast<Method>(pVtable[51])(this);}
};
class ObjectBindPolicy {
public:
 const void* const* pVtable;IVirtualMachine* pVM;
 unsigned GetBoundInfoSize(unsigned __int64)const;
 void GetBoundInfoDiff(unsigned __int64,BSScrapArray<BSTSmartPointer<BoundScript> >&)const;
protected:
 static unsigned GetBoundInfoSaveSize(const BoundScript*);
 unsigned GetExtraInfoSize(unsigned __int64 handle)const{typedef unsigned(*Method)(const ObjectBindPolicy*,unsigned __int64);return reinterpret_cast<Method>(pVtable[8])(this,handle);}
};
// src: PC_PDB_2019 0x1426e3d10
unsigned ObjectBindPolicy::GetBoundInfoSize(unsigned __int64 auiCObjHandle)const {
 unsigned size=0;
 if(auiCObjHandle!=pVM->GetObjectHandlePolicy()->GetEmptyHandle()){
  BSScrapArray<BSTSmartPointer<BoundScript> > kboundScripts;
  GetBoundInfoDiff(auiCObjHandle,kboundScripts);
  unsigned scriptSize=0;
  for(auto& script:kboundScripts)scriptSize+=GetBoundInfoSaveSize(script.get());
  unsigned extraSize=GetExtraInfoSize(auiCObjHandle);
  if(scriptSize||extraSize)size=scriptSize+extraSize+6;
 }
 return size;
}
}
}   // namespace ns_BSScript_ObjectBindPolicy_GetBoundInfoSize

// @f4 0x1426e5b90  bsscript/BSScriptObjectBindPolicy.cpp:1292
namespace ns_BSScript_ObjectBindPolicy_WritePropertyValue {
// src: PC_PDB_2019 0x1426e5b90

void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0,
	};

	struct StreamBuffer
	{
		void* pStart;
		void* pEnd;
		char* pCurrent;
	};
}


class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes);

	template <class T>
	__forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
	{
		BSStorageDefs::ErrorCode error;
		if (UseStreamBuffer && upStreamBuffer)
		{
			error = PrepareStreamBuffer(sizeof(T));
			if (error == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
				memcpy(buffer->pCurrent, &aValue, sizeof(T));
				buffer->pCurrent += sizeof(T);
			}
		}
		else
			error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
		return error;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
	BSStorageDefs::StreamBuffer* upStreamBuffer;
	bool UseStreamBuffer;
};

class BSScrapArrayAllocator
{
public:
	BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
	void Deallocate();

	ScrapHeap* pScrapHeap;
	void* data;
	uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase
{
	BSTArrayBasePart() { BSTArrayBase_ctor(this); }
	~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBasePart
{
public:
	~BSTArray()
	{
		if (this->data)
		{
			T* items = static_cast<T*>(this->data);
			const uint32_t count = size;
			for (uint32_t i = 0; i < count; ++i)
			{
				items->~T();
				++items;
			}
			Allocator::Deallocate();
			size = 0;
		}
	}

	const T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
	struct IHandleReaderWriter;

	namespace TypeInfo
	{
		enum RawType
		{
			kNoneArray = 10,
			kObjectArray = 11,
			kStructArray = 17,
		};
	}

	namespace BoundScript
	{
		enum DiffType
		{
		};

		class SimpleValue
		{
		public:
			~SimpleValue();
			TypeInfo::RawType GetType() const { return static_cast<TypeInfo::RawType>(eType); }
			void AsArray(BSScrapArray<SimpleValue>& arArray) const;

			unsigned int eType : 16;
			DiffType eDiffType : 16;
			__int64 data[2];
		};
	}

	class ObjectBindPolicy
	{
	protected:
		static bool WriteString(BSStorage& arStorage, const BSFixedString& asString);

	private:
		static bool WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BSFixedString& asName, const BoundScript::SimpleValue& aValue);
		static bool WriteSingleValue(TypeInfo::RawType aType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue);
	};
}

namespace BSScript
{
	// src: PC_PDB_2019 0x1426e5b90
	bool ObjectBindPolicy::WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BSFixedString& asName, const BoundScript::SimpleValue& aValue)
	{
		if (WriteString(arStorage, asName) && arStorage.WriteValue<unsigned char>(static_cast<unsigned char>(aValue.eType)) == BSStorageDefs::kSuccess)
			arStorage.WriteValue<unsigned char>(static_cast<unsigned char>(aValue.eDiffType));
		switch (aValue.eType)
		{
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
			{
				BSScrapArray<BoundScript::SimpleValue> extractedArray;
				aValue.AsArray(extractedArray);
				unsigned int elementType = aValue.eType;
				if (elementType >= TypeInfo::kObjectArray && elementType <= TypeInfo::kStructArray)
					elementType -= 10;
				bool result = arStorage.WriteValue<unsigned int>(extractedArray.size) == BSStorageDefs::kSuccess;
				for (unsigned int i = 0; result && i < extractedArray.size; ++i)
					result = WriteSingleValue(static_cast<TypeInfo::RawType>(elementType), arStorage, aHandleReaderWriter, extractedArray[i]);
				return result;
			}
		default:
			return WriteSingleValue(static_cast<TypeInfo::RawType>(aValue.eType), arStorage, aHandleReaderWriter, aValue);
		}
	}
}
}   // namespace ns_BSScript_ObjectBindPolicy_WritePropertyValue

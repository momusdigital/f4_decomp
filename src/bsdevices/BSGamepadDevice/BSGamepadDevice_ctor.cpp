#include "f4_common.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NiBinaryStream.h"
#include "types/BSFixedStringCS.h"
template<class K,class V>struct BSTScatterTableDefaultKVStorage;
template<class K>struct BSTScatterTableDefaultHashPolicy {};
template<class K,class V,template<class,class>class Storage>struct BSTScatterTableEntry;
template<class K,class V,template<class,class>class Storage,class Hash,class Allocator,int Count>struct BSTScatterTableTraits {
    typedef K Key;typedef Allocator Alloc;typedef BSTScatterTableEntry<K,V,Storage> Entry;
};
template<class Traits>class BSTScatterTableKernel:public Traits,public BSTScatterTableDefaultHashPolicy<typename Traits::Key> {
public:
    unsigned int uiSize,uiFree,uiLastFree;typename Traits::Entry* pTerminator;
    BSTScatterTableKernel(void* sentinel):uiSize(0),uiFree(0),uiLastFree(0),pTerminator(reinterpret_cast<typename Traits::Entry*>(sentinel)){}
};
template<class Traits>class BSTScatterTableBase:public BSTScatterTableKernel<Traits>,public Traits::Alloc {
public:
    typename Traits::Entry* pTable;
    BSTScatterTableBase(void* sentinel):BSTScatterTableKernel<Traits>(sentinel),pTable(0){}
};
template<class K,class V,template<class,class>class Storage,template<class>class Hash,template<class>class Allocator,int Count>class BSTScatterTable:public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > Base;
public:BSTScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V>class BSTDefaultScatterTable:public BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> {
    typedef BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> Base;
public:BSTDefaultScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V,class Table>class BSTHashMapTraits {public:typedef Table TableType;};
template<class Traits>class BSTHashMapBase:public Traits,public Traits::TableType {
    typedef typename Traits::TableType TableBaseType;
public:BSTHashMapBase(void* sentinel):TableBaseType(sentinel){}
};
template<class K,class V,template<class,class>class Table>class BSTHashMap:public BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > {
    typedef BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > Base;
public:BSTHashMap(void* sentinel):Base(sentinel){}
};
extern unsigned int BSTScatterTableKernel_deadbeef_BSInputDevice,BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
extern float fThumbstickRepeatLong_uValue_str,fThumbstickRepeatShort_uValue_str;
enum INPUT_DEVICE {UnknownDevice=-1,GamepadDevice=2};
class BSInputDevice {
public:
    class InputButton;
    virtual ~BSInputDevice();
    INPUT_DEVICE eDeviceType;int _DeviceID;
    BSTHashMap<unsigned int,InputButton*,BSTDefaultScatterTable> DeviceButtons;
    BSTHashMap<BSFixedStringCS,unsigned int,BSTDefaultScatterTable> ButtonNameIDMap;
    BSInputDevice():eDeviceType(UnknownDevice),_DeviceID(0),DeviceButtons(&BSTScatterTableKernel_deadbeef_BSInputDevice),ButtonNameIDMap(&BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint){}
};
enum DIRECTION_VAL {NoDirection=0};
class ThumbstickDirectionHandler {
public:
    float fRepeatTimer,fLongRepeatRate,fShortRepeatRate;
    DIRECTION_VAL eLastPressedDir;unsigned int uiNumRepeats;float fHeldTime;bool bRepeat,bDebounce;
    ThumbstickDirectionHandler():fRepeatTimer(fThumbstickRepeatLong_uValue_str),fLongRepeatRate(fThumbstickRepeatLong_uValue_str),fShortRepeatRate(fThumbstickRepeatShort_uValue_str),eLastPressedDir(NoDirection),uiNumRepeats(0),fHeldTime(0),bRepeat(true),bDebounce(false){}
};
class NiMemStream:public NiBinaryStream {
public:char* m_pBuffer;unsigned __int64 m_uiPos,m_uiEnd,m_uiAllocSize;bool m_bUserMemory,m_bFreeze;
    NiMemStream(void*,size_t);virtual ~NiMemStream();
};
extern unsigned char GamepadString[];
char BSInputDevice_LoadButtonInfoFromStream(void*,void*);
class BSGamepadDevice:public BSInputDevice {
public:
    virtual ~BSGamepadDevice();
    ThumbstickDirectionHandler LTDirectionHandler,RTDirectionHandler;int iForceGamepadID;bool bConnected,bListeningForInput;
    BSGamepadDevice();
};
// src: PC_PDB_2019 0x141b2e200
BSGamepadDevice::BSGamepadDevice():iForceGamepadID(-1),bConnected(false),bListeningForInput(false) {
    eDeviceType=GamepadDevice;_DeviceID=-1;
    NiMemStream stream(GamepadString,0x127);
    BSInputDevice_LoadButtonInfoFromStream(this,&stream);
}

// Copier: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkDataObject;
struct hkDataObject_Handle;
class hkObjectResource;
class hkPackfileData;
class hkTypeInfoRegistry;
struct hkVariant;

struct Copier
{
public:
    unsigned int isReferencedObject(const hkClass &);
    void markAsDone(const hkDataObject_Handle &, hkVariant &, int);
    void finishAndTrackObjectsInPackfile(hkPackfileData *);
    void finishAndRefcountLiveObjects(const hkTypeInfoRegistry *);
    hkVariant deepCopyToNative(const hkDataObject &);
    hkObjectResource *toObject(const hkDataObject &, const hkTypeInfoRegistry *);
    hkPackfileData *toPackfile(const hkDataObject &);

    __declspec(align(8)) uint8_t m_todos[0x10];   // hkArray<hkDataObject_Handle,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_pointerPatchesFromHandle[0x28];   // hkSerializeMultiMap<hkDataObject_Handle,Copier::PointerPatch,hkMap<hkDataObject_Handle,int, 0x10
    __declspec(align(8)) uint8_t m_liveInfoFromHandle[0x10];   // hkMap<hkDataObject_Handle,Copier::LiveObjectInfo,hkMapOperations<hkDataObject_Handle>,hkCo, 0x38
    __declspec(align(8)) uint8_t m_copyStack[0x10];   // hkArray<hkDataObject_Handle,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_postFinishObjects[0x10];   // hkArray<hkVariant,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_classReg[0x8];   // hkRefPtr<hkClassNameRegistry const >, 0x68
    __declspec(align(8)) uint8_t m_trackedData[0x8];   // hkRefPtr<hkPackfileData>, 0x70
    unsigned int m_allocatedOnHeap;   // 0x78
    unsigned int m_destroyOnCopy;   // 0x7c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void postFinishObjects();
    hkVariant abortDeepCopy();
};   // 0x80

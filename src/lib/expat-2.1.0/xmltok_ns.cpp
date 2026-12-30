// Functions of lib/expat-2.1.0/xmltok_ns in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14244c250
extern unsigned char expat_encodingTable[];

void initScan(void*, void*, int, void*, void*, void*);

void initScanProlog(void* object, void* object2, void* object3, void* object4)
{
    initScan(expat_encodingTable, object, 0, object2, object3, object4);
}

// @f4 0x14244c280
extern unsigned char expat_encodingTable[];

void initScan(void*, void*, uint32_t, void*, void*, void*);

void initScanContent(void* object, void* object2, void* object3, void* object4)
{
    initScan(expat_encodingTable, object, 1, object2, object3, object4);
}

// @f4 0x14244c480
extern unsigned char expat_encodingTableNS[];

void initScan(void*, void*, int, void*, void*, void*);

void initScanPrologNS(void* object, void* object2, void* object3, void* object4)
{
    initScan(expat_encodingTableNS, object, 0, object2, object3, object4);
}

// @f4 0x14244c4b0
extern unsigned char expat_encodingTableNS[];

void initScan(void*, void*, uint32_t, void*, void*, void*);

void initScanContentNS(void* object, void* object2, void* object3, void* object4)
{
    initScan(expat_encodingTableNS, object, 1, object2, object3, object4);
}

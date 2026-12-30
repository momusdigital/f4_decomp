#include "f4_common.h"
#include <string>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Str;

template <class T> class FR2MatrixVTC { char storage[32]; };

class FutBinaryFileC {
public:
    FutBinaryFileC(const Str&);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const Str&);
private:
    char m_data[72];
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void*, bool);
    friend void operator delete(void*) throw();
};

inline void operator delete(void* p) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
}

extern "C" bool readCoordData(void*, unsigned int&, unsigned int&, unsigned int&, unsigned int&,
    FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&);

// src: PC_PDB_2019 0x14292f400
bool fanReadFgFile(const Str& fname, unsigned int& egmKey, unsigned int& egtKey, FR2MatrixVTC<float> (* const coord)[2])
{
    FutBinaryFileC bfile(Str("FRFG0001"));
    bool result;
    if (!bfile.openForRead(fname)) {
        result = false;
    } else {
        unsigned int dum1;
        unsigned int dum2;
        result = readCoordData(&bfile, egmKey, egtKey, dum1, dum2,
            coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    }
    return result;
}

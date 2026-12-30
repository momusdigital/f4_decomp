#include <random>

// src: PC_PDB_2019 0x141b13070
// std::uniform_int<unsigned int>::_Eval<std::mersenne_twister_engine<...> >

typedef std::mersenne_twister_engine<
    unsigned int, 32, 624, 397, 31, 2567483615u, 11, 4294967295u, 7,
    2636928640u, 15, 4022730752u, 18, 1812433253u> mt_engine;

// Force emission of the exact template member the game instantiates.
template unsigned int std::uniform_int<unsigned int>::_Eval<mt_engine>(
    mt_engine&, unsigned int, unsigned int) const;

/**
 * compile check of Entity.hpp for microcontrollers (test/embedded.sh): uses the templates, so that
 * the compiler checks their code, with no C++ library (no new, no exceptions)
 *
 * @file embedded.cpp
 */

#include "Entity.hpp"

using namespace MyEntity;

static const unsigned char  bytes[7]  = { 3, 5, 30, 40, 50, 61, 77 };
static const unsigned short words[4]  = { 10, 20, 30, 40 };
static unsigned char        buff[8];
static unsigned short       values[4];
static size_t               heap[64];
static const unsigned short crc_table[256] = { 0 };

size_t embedded_arrays(unsigned char target)
{
    ConstArray<unsigned char>  ca(bytes, sizeof(bytes));
    ConstArray<unsigned char>  ca2(ca, 2);
    ConstArrayR<unsigned char> car(bytes, sizeof(bytes));
    Array<unsigned char>       arr(buff, sizeof(buff));
    ArrayR<unsigned char>      arrr(buff, sizeof(buff));
    arr = ca;
    arr[0] = target;
    size_t result = ca.getIndex(target) + ca2.size() + car.getIndex(target) + arr.getIndex(target) + arrr.getIndex(target);
    result += ca.hasValue(target) ? 1 : 0;
    result += getIndexArray(bytes, sizeof(bytes), target);
    copyArray(buff, sizeof(buff), bytes, sizeof(bytes));
    return result;
}

size_t embedded_map(unsigned short key)
{
    ConstArrayMap<unsigned short, unsigned short> map(values, words, 4);
    map[key] = 1;
    return map.getIndex(key) + map.size() + map.getItem(0);
}

size_t embedded_strings(const char * name)
{
    static const char * names[3] = { "a", "b", "c" };
    ConstArray<const char *> list(names, 3);
    ConstCString target(name);
    return getIndexArray(list, target) + target.size() + (target == ConstCString("b") ? 1 : 0);
}

unsigned short embedded_crc(const unsigned char * data, unsigned int size)
{
    CalcCRC16 crc(crc_table);
    for(unsigned int idx = 0; idx < size; idx ++)
    {
        crc << data[idx];
    }
    return *crc ^ CalcCRC16::calc(data, size, crc_table);
}

size_t embedded_allocator(void)
{
    SimpleAllocator<unsigned short> alloc(heap, sizeof(heap) / sizeof(heap[0]));
    alloc.init();
    unsigned short * ptr = alloc.allocate(4);
    ptr[0] = 1;
    alloc.deallocate(ptr, 4);
    return alloc.count() + alloc.size();
}

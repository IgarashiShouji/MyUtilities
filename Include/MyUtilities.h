/**
 * utilities file of C language
 *
 * @file MyUtilities.h
 * @brief C utilitis library
 * @author Shouji, Igarashi
 *
 * (c) 2018 Shouji, Igarashi.
 */

#ifndef __MyUtilities_h__
#define __MyUtilities_h__

#include <stdlib.h>

/* revision of MyUtilities: MAJOR.MINOR.PATCH
   0.01.xx: the reorganisation into embedded and PC parts (issue #2); 1.00.00: the reorganisation done */
#define MY_UTILITIES_REVISION       "1.00.00"
#define MY_UTILITIES_REVISION_NUM   10000L      /* MAJOR * 10000 + MINOR * 100 + PATCH */

/* 16/32 bit Architecture */
/* unsigned char  :  8 bit */
/* unsigned short : 16 bit */
/* unsigned long  : 32 bit */
/* float          : 32 bit */
/* unsigned int   : 16/32 bit */

union Byte
{
    unsigned char   data;
    signed char     val;
    unsigned char   buff[1];
};

union Word
{
    unsigned short  data;
    signed short    val;
    unsigned char   buff[2];
    union Byte      byte;
    union Byte      bytes[2];
    unsigned short  uint16;
    signed short    int16;
    unsigned char   uint8;
    signed char     int8;
};

union DWord
{
#if __x86_64__
    unsigned int    data;
    signed int      val;
    unsigned int    uint32;
    signed int      int32;
#else
    unsigned long   data;
    signed long     val;
    unsigned long   uint32;
    signed long     int32;
#endif
    float           value;
    unsigned char   buff[4];
    union Byte      byte;
    union Word      word;
    union Byte      bytes[4];
    union Word      words[2];
    unsigned short  uint16;
    signed short    int16;
    unsigned char   uint8;
    signed char     int8;
};

struct Range
{
    size_t idx;
    size_t cnt;
};

struct RecordInfomation
{
    unsigned int DWordCount;
    unsigned int WordCount;
    unsigned int ByteCount;
    unsigned int RecCount;
    const unsigned short * const * rec_ids;
    const unsigned short *         rec_size;
};

#ifdef __cplusplus
extern "C"
{
#endif
size_t getIndexArray(const size_t * array, size_t count, const size_t target);
size_t getIndexArrayByte(const unsigned char * array, size_t count, const unsigned char target);
size_t getIndexArrayWord(const unsigned short * array, size_t count, const unsigned short target);
size_t getIndexArrayDWord(const unsigned long * array, size_t count, const unsigned long target);
size_t getIndexArrayCString(const char * array[], size_t count, const char * target);
struct Range getRangeOfListByte(const unsigned char * const list[], const unsigned char list_sz[], const size_t count, const size_t pos, const unsigned char target);

unsigned char getIndexBitMask8(unsigned char target,  const unsigned char * tbl_mask, const unsigned char * tbl_true, const unsigned char * tbl_false, size_t tbl_cnt);
unsigned char getIndexBitMask16(unsigned short target,  const unsigned short * tbl_mask, const unsigned char * tbl_true, const unsigned char * tbl_false, size_t tbl_cnt);
#if __x86_64__
unsigned char getIndexBitMask32(unsigned int target,  const unsigned int * tbl_mask, const unsigned char * tbl_true, const unsigned char * tbl_false, size_t tbl_cnt);
#else
unsigned char getIndexBitMask32(unsigned long target,  const unsigned long * tbl_mask, const unsigned char * tbl_true, const unsigned char * tbl_false, size_t tbl_cnt);
#endif
unsigned char getBitIndex8(unsigned char target);
unsigned char getBitIndex16(unsigned short target);
unsigned char getBitIndex32(union DWord target);

unsigned char copyBitByte(const unsigned short * chkBit, const unsigned char * resultBit, size_t size, unsigned short target);
unsigned short copyBitWord(const unsigned short * chkBit, const unsigned short * resultBit, size_t size, unsigned short target);
unsigned long copyBitDWord(const unsigned short * chkBit, const unsigned long * resultBit, size_t size, unsigned short target);

size_t copyByte(union Byte dst[], const union Byte src[], const size_t dstIDs[], const size_t srcIDs[], size_t dstCount, size_t srcCount);
size_t copyWord(union Word dst[], const union Word src[], const size_t dstIDs[], const size_t srcIDs[], size_t dstCount, size_t srcCount);
size_t copyDWord(union DWord dst[], const union DWord src[], const size_t dstIDs[], const size_t srcIDs[], size_t dstCount, size_t srcCount);

void SimpleAlloc_init(size_t buff[]);
void * SimpleAlloc_new(size_t buff[], size_t count, size_t byte_size);

/*
 * DataRecordCtrol
 */
struct DataRecordCtrol
{
    union DWord *   buff;
    const size_t *  ids;
    const size_t *  fmt;
    const size_t *  cnts;
    size_t          size;
    size_t          dw_cnt;
    size_t          w_cnt;
    size_t          b_cnt;
};
void RecCtrl_init(struct DataRecordCtrol * obj, union DWord * buff, const size_t * ids, const size_t * fmt, const size_t cnt[8]);
unsigned char RecCtrl_dataSize(struct DataRecordCtrol * obj, size_t key);
unsigned char RecCtrl_dataSizeIndex(struct DataRecordCtrol * obj, size_t idx);
unsigned char RecCtrl_dataSizeAlias(struct DataRecordCtrol * rec, const size_t * list_from, const size_t * list_to, size_t size, size_t key);
void RecCtrl_copy(struct DataRecordCtrol * dst, const struct DataRecordCtrol * src);
signed int RecCtrl_comp(struct DataRecordCtrol * obj, const struct DataRecordCtrol * comp);
union DWord * RecCtrl_get(const struct DataRecordCtrol * obj, size_t key);
union DWord * RecCtrl_getIndex(const struct DataRecordCtrol * obj, size_t idx);
union DWord * RecCtrl_getAlias(const struct DataRecordCtrol * obj, const size_t * list_from, const size_t * list_to, size_t size, size_t key);
#if __x86_64__
void RecCtrl_setListUInt32(const struct DataRecordCtrol * rec, const size_t * list, const unsigned int * data, size_t size);
void RecCtrl_setListInt32(const struct DataRecordCtrol * rec, const size_t * list, const signed int * data, size_t size);
#else
void RecCtrl_setListUInt32(const struct DataRecordCtrol * rec, const size_t * list, const unsigned long * data, size_t size);
void RecCtrl_setListInt32(const struct DataRecordCtrol * rec, const size_t * list, const signed long * data, size_t size);
#endif
void RecCtrl_setListFloat(const struct DataRecordCtrol * rec, const size_t * list, const float * data, size_t size);
void RecCtrl_setListUInt16(const struct DataRecordCtrol * rec, const size_t * list, const unsigned short * data, size_t size);
void RecCtrl_setListInt16(const struct DataRecordCtrol * rec, const size_t * list, const signed short * data, size_t size);
void RecCtrl_setListUInt8(const struct DataRecordCtrol * rec, const size_t * list, const unsigned char * data, size_t size);
void RecCtrl_setListInt8(const struct DataRecordCtrol * rec, const size_t * list, const signed char * data, size_t size);
void RecCtrl_toStruct(struct DataRecordCtrol * rec, const size_t tbl_offset[2], void * s_rec);
void RecCtrl_fromStruct(struct DataRecordCtrol * rec, const size_t tbl_offset[2], void * s_rec);

struct RecStreamCtrl
{
    struct DataRecordCtrol * rec;
    union DWord *            param;
    const size_t *           fmt;
    const size_t *           cnts;
    size_t                   size;
    size_t                   index;
    size_t                   param_idx;
    unsigned char            param_pos;
    unsigned char            param_sz;
};
void RecStreamCtrl_init(struct RecStreamCtrl * stm, struct DataRecordCtrol * rec);
void RecStreamCtrl_initWithFormat(struct RecStreamCtrl * stm, struct DataRecordCtrol * rec, const size_t * fmt, const size_t cnts[8]);
size_t RecStreamCtrl_Size(const struct RecStreamCtrl * stm);
void RecStreamCtrl_in(struct RecStreamCtrl * stm, unsigned char data);
void RecStreamCtrl_inl(struct RecStreamCtrl * stm, unsigned char data);
unsigned char RecStreamCtrl_get(struct RecStreamCtrl * stm);
unsigned char RecStreamCtrl_getl(struct RecStreamCtrl * stm);
void RecStreamCtrl_seekPram(struct RecStreamCtrl * stm, size_t param_idx);
signed int RecStreamCtrl_compere(struct RecStreamCtrl * stm, struct RecStreamCtrl * comp);

unsigned char calcOfRingBuffCount(unsigned char top, unsigned char tail, unsigned char max);

/* CRC16 */
union Word swapByteOfWord(union Word src);
union Word calcCRC16_in(const unsigned short tbl[], union Word crc, unsigned char data);
unsigned short calcCRC16(const unsigned short tbl[], const unsigned char * data, unsigned short size);

#ifdef __cplusplus
};
#endif

/* the escape codes of a terminal (PC): MyConsole.h */

#define __MAX(a, b) ((a) > (b) ? (a) : (b))
#define __ArrayCount(tbl) (sizeof(tbl)/sizeof(tbl[0]))


#endif

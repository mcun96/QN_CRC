
#ifndef QNCRC_H
#define QNCRC_H

#include <stddef.h>
#include <stdint.h>


typedef struct {
    uint32_t poly;
    uint32_t init;
    uint32_t xorout;
    uint8_t  refin  : 1;
    uint8_t  refout : 1;
    uint8_t  width;  //bitsize (8/16/32)
} qncrc_config_T;

typedef union {
    uint8_t  data[24];
    uint64_t align;
} qncrc_T;


qncrc_T* qncrc_init(qncrc_T* qncrc, const qncrc_config_T* config);

const qncrc_config_T* qncrc_config(const qncrc_T* qncrc);

void qncrc_calc(qncrc_T* qncrc, const void* buffer, size_t size);
uint32_t qncrc_get(const qncrc_T* qncrc);

static inline uint32_t qncrc_calcget(qncrc_T* qncrc, const void* buffer, size_t size)
{
    qncrc_calc(qncrc, buffer, size);
    return qncrc_get(qncrc);
}


#endif

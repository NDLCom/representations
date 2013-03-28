/**
 * @file lib/representations/include/representations/memory.h
 *
 * kind of "legacy" raw-data-type. is used in seegrip, was part of a more sophisticated
 * register-like "memory-query" protocol... never really worked
 *
 * @author Tobias Stark (tobias.stark@dfki.de)
 * @date 2011-06-14, 2013
 */
#ifndef _LIB_REPRESENTATIONS_MEMORY_H
#define _LIB_REPRESENTATIONS_MEMORY_H

#include "representation.h"

/* a struct to transmit raw-data */
struct MemoryData
{
    struct Representation mBase;

    uint32_t start;
    uint32_t length;

    /* maximal data length could be 255-(8+9)=238 bytes */
    uint8_t data[238];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MemoryData : public ::MemoryData {} __attribute__((packed));
}; //of namespace
#endif

#endif //of guard

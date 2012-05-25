/**
 * @file lib/representations/include/representations/memory.h
 *
 * @brief Protocol definitions for memory read/write access.
 *
 * @author Tobias Stark (tobias.stark@dfki.de)
 * @date 2011-06-14
 */
#ifndef _LIB_REPRESENTATIONS_MEMORY_H
#define _LIB_REPRESENTATIONS_MEMORY_H

#include "representation.h"



    /* read request sent from the gui to the target */
    struct MemoryRead
    {
        struct Representation mBase;

        uint32_t start;
        uint32_t length;
    } __attribute__((packed));

    /* answer of a MemoryRead request from the target to the gui */
    struct MemoryData
    {
        struct Representation mBase;

        uint32_t start;
        uint32_t length;

        /* maximal data length could be 255-9=246 bytes */
        uint8_t data[246];
    } __attribute__((packed));

    /* write request sent from the gui to the target */
    struct MemoryWrite
    {
        struct Representation mBase;

        uint32_t start;
        uint32_t length;

        /* maximal data length could be 255-9=246 bytes */
        uint8_t data[246];
    } __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct MemoryRead : public ::MemoryRead {} __attribute__((packed));
    struct MemoryData : public ::MemoryData {} __attribute__((packed));
    struct MemoryWrite : public ::MemoryWrite {} __attribute__((packed));
}; //of namespace
#endif

#endif //of guard

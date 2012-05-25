#ifndef REPRESENTATIONS_TIMESTAMP_H
#define REPRESENTATIONS_TIMESTAMP_H

#include "representation.h"

/**
 * Timestamped data follows this timestamp in the same NDLCom-message.
 */
struct RepresentationsTimestamp
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /**
     * Actual timestamp. Byte-order: little-endian
     */
    uint64_t mMicroseconds;
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    /** Also add Timestamp to the Representations namespace for C++ */
    struct Timestamp : public ::RepresentationsTimestamp {} __attribute__((packed));
};
#endif

#endif

#ifndef _REPRESENTATIONS_RAWDATA_H_
#define _REPRESENTATIONS_RAWDATA_H_

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct RawData
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        //struct Representation mBase;

        uint8_t data[256];
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif //_REPRESENTATIONS_RAWDATA_H_

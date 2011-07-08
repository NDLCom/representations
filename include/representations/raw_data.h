#ifndef _REPRESENTATIONS_RAWDATA_H_
#define _REPRESENTATIONS_RAWDATA_H_

#include "representation.h"


struct RawData
{
    /* maximal data length could be 255 bytes */
    uint8_t data[255];
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct RawData : public ::RawData {} __attribute__((packed));
}; //of namespace
#endif

#endif //_REPRESENTATIONS_RAWDATA_H_

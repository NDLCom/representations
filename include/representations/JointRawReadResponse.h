#ifndef _REPRESENTATIONS_JOINTRAWREADRESPONSE_H_
#define _REPRESENTATIONS_JOINTRAWREADRESPONSE_H_

#include "Representation.h"

struct JointRawReadResponse
{
    struct Representation mBase;
    uint16_t address;
    uint8_t length;
    char data[256-1-8-2-1 -1];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct JointRawReadResponse: public ::JointRawReadResponse {} __attribute__((packed));
}; //of namespace
#endif

#endif 

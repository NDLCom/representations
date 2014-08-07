#ifndef _REPRESENTATIONS_JOINTRAWREADREQUEST_H_
#define _REPRESENTATIONS_JOINTRAWREADREQUEST_H_

#include "Representation.h"

struct JointRawReadRequest
{
    struct Representation mBase;
    uint16_t address;
    uint8_t length;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct JointRawReadRequest: public ::JointRawReadRequest {} __attribute__((packed));
}; //of namespace
#endif

#endif

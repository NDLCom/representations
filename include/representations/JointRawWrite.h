#ifndef _REPRESENTATIONS_JOINTRAWWRITE_H_
#define _REPRESENTATIONS_JOINTRAWWRITE_H_

#include "Representation.h"

struct JointRawWriteHeader
{
    struct Representation mBase;
    uint16_t address;
    uint8_t length;
} __attribute__((packed));

struct JointRawWrite
{
    struct Representation mBase;
    uint16_t address;
    uint8_t length;
    char data[256-1-8-2-1 -1];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct JointRawWrite: public ::JointRawWrite {} __attribute__((packed));
} //of namespace
#endif

#endif //_REPRESENTATIONS_JOINTCOMMAND_H_

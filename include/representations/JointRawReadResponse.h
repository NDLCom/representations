#ifndef _REPRESENTATIONS_JOINTRAWREADRESPONSE_H_
#define _REPRESENTATIONS_JOINTRAWREADRESPONSE_H_

#include "Representation.h"

struct JointRawReadResponseHeader
{
    struct Representation mBase;
    uint16_t address;
    uint8_t length;
} __attribute__((packed));

struct JointRawReadResponse
{
    struct JointRawReadResponseHeader header;
    char data[255-sizeof(struct JointRawReadResponseHeader)];
} __attribute__((packed));


enum JointRawReadAddressingTypes {
    BYTE,
    VARIABLE
};
    
#ifdef __cplusplus
namespace representations
{
    struct JointRawReadResponse: public ::JointRawReadResponse {} __attribute__((packed));
    struct JointRawReadResponseHeader: public ::JointRawReadResponseHeader {} __attribute__((packed));
} //of namespace
#endif

#endif 

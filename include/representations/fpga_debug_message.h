#ifndef _FPGADEBUGMESSAGE_H_
#define _FPGADEBUGMESSAGE_H_

#include "representation.h"

/**
 * debug values
 */
struct FpgaDebugMessage
{
    struct Representation mBase;

    uint8_t data[7];
    
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct FpgaDebugMessage : public ::FpgaDebugMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_FPGADEBUGMESSAGE_H_

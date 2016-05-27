#ifndef _LIB_REPRESENTATIONS_ISP_H
#define _LIB_REPRESENTATIONS_ISP_H

#include "Representation.h"

/* ATTENTION: CHANGING THIS WILL BREAK FPGA-CODE */
#define ISP_CMD_UPLOAD      0 // host to device
#define ISP_CMD_DOWNLOAD    1 // device to host
#define ISP_CMD_EXECUTE     2
#define ISP_CMD_ACK         3
#define ISP_CMD_ABORT       4

/* datablocksize restricted to power of 2 and < 255 - sizeof(Representation)
 * because of flash page boundarys and packet limits
 * which should not be crossed during processing of
 * a single packet 
 * ATTENTION: CHANGING THIS WILL BREAK FPGA-CODE */
#define ISP_DATA_TRANSMISSION_BLOCK_SIZE 128

struct IspCommand
{
    struct Representation mBase;
    uint8_t mCommand;
    uint32_t mAddress;
    uint32_t mLength;
} __attribute__((packed));

struct IspData
{
    struct Representation mBase;
    uint32_t mAddress;
    uint8_t mData[ISP_DATA_TRANSMISSION_BLOCK_SIZE];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct IspData : public ::IspData {} __attribute__((packed));
    struct IspCommand : public ::IspCommand {} __attribute__((packed));
} //of namespace
#endif

#endif //_LIB_REPRESENTATIONS_ISP_H

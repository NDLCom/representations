#ifndef _FPGALOGMESSAGE_H_
#define _FPGALOGMESSAGE_H_

#include "representation.h"

/**
 * The message which is send by the BLDC Joints
 * including the BLDCJointTelemetry and some
 * debug values
 */
struct FpgaLogMessage
{
    struct Representation mBase;

    uint8_t data[7];
    
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct FpgaLogMessage : public ::FpgaLogMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_FPGALOGMESSAGE_H_

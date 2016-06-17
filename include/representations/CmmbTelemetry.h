#ifndef CMMB_TELEMETRY_H_
#define CMMB_TELEMETRY_H_

#include "Representation.h"

//status bit positions
#define EFUSE_STATUS_ENABLE	0
#define EFUSE_STATUS_DEFAULT	1
#define GUMSTIX_POWER		2
#define PAYLOAD_ATTACHED	3
#define EFUSE_STATUS_OV_ERROR	4
#define EFUSE_STATUS_UV_ERROR	5
#define EFUSE_STATUS_OC_ERROR	6
#define EFUSE_STATUS_UC_ERROR	7

//this strucure is for READ-ONLY
//write to the board only by register access

struct CmmbTelemetry
{
    struct Representation mBase;
    uint8_t channel;		///< Channelnumber
    uint8_t status;		///< Status
    uint8_t PayloadID;		///< ID of the attached Payloadmodule
    uint8_t orientation;	///< Orientation of a attached Paayloadmodule
    uint16_t maxVoltage;	///< Volatge above will blow the fuse
    uint16_t minVoltage;	///< Volatge below will blow the fuse
    uint16_t actualVoltage;	///< Actual Voltage
    int16_t maxCurrent;		///< Current above will blow the fuse
    int16_t minCurrent;		///< Current below will blow the fuse
    int16_t actualCurrent;	///< Actual current flowing through the fuse

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct CmmbTelemetry : public ::CmmbTelemetry {} __attribute__((packed));
} //of namespace
#endif

#endif //CMMB_TELEMETRY_H_

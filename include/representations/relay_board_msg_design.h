#ifndef RELAY_BOARD_MSG_DESIGN_H
#define RELAY_BOARD_MSG_DESIGN_H

#include "representation.h"
#include "stdint.h"


// designing message: commandos
/* 
 * we have 8 channels on the relay board. 
 * bit 1 turns channel 1 on/off, bit 2 --> channel 2,... 
 * request all channels 0 = no request, 1 = request
 */
struct RelayBoardCommands
{
    struct Representation mBase;
	uint8_t channelOnOff;
	uint8_t requestAllChannel;
} __attribute__((packed));


// designing message: telemetry values
/* 
 * 1st bit = active channel
 * 2nd bit = error flag
 * 3rd bit = tripped fuse
 * 4th bit = mosfet dead 
 */
struct RelayBoardTelemetry
{
    struct Representation mBase; //msg id 
	uint8_t channelTelemetry[8];
	
} __attribute__((packed));


#ifdef __cplusplus

namespace Representations
{
    struct RelayBoardCommands : public ::RelayBoardCommands {} __attribute__((packed));
};

namespace Representations
{
    struct RelayBoardTelemetry : public ::RelayBoardTelemetry {} __attribute__((packed));
};


#endif

#endif // REPRESENTATIONS_RELAYBOARD_H

#ifndef RELAY_BOARD_MSG_DESIGN_H
#define RELAY_BOARD_MSG_DESIGN_H

#include "Representation.h"
#include "stdint.h"


// designing message: commandos
/*
 * we have 8 channels on the relay board.
 * bit 0 turns channel 1 on/off, bit 1 --> channel 2,...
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
 * 0 bit = active channel
 * 1 bit = error flag
 * 2 bit = tripped fuse
 * 3 bit = mosfet dead
 */
struct RelayBoardTelemetry
{
    struct Representation mBase; //msg id+timestamp
    uint8_t channelTelemetry[8];
    float batteryVoltage;

} __attribute__((packed));


#ifdef __cplusplus

namespace representations
{
    struct RelayBoardCommands : public ::RelayBoardCommands {} __attribute__((packed));
    struct RelayBoardTelemetry : public ::RelayBoardTelemetry {} __attribute__((packed));
};

#endif

#endif // REPRESENTATIONS_RELAYBOARD_H

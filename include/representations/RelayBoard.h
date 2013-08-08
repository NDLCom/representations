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
#define RELAYBOARD_CHANNEL_ACTIVE_BIT 0x01
#define RELAYBOARD_CHANNEL_ERROR_BIT 0x02
#define RELAYBOARD_CHANNEL_FUSE_TRIPPED_BIT 0x04
#define RELAYBOARD_CHANNEL_MOSFET_DEAD_BIT 0x08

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

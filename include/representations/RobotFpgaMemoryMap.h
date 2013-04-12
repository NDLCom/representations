#ifndef __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_
#define __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_

#include "Representation.h"
#include "AnkleJointTelemetry.h"
#include "BLDCJointTelemetry.h"
#include "SpineJointTelemetry.h"

/**
 * telemetry values which are send
 * by the Toes (32 bytes)
 */
/* struct ToeTelemetry */
/* { */
/*     uint8_t state; */
/*     uint8_t error; */
/*     uint16_t values[15]; */
/* } __attribute__((packed)); */

/**
 * command values which are send
 * to the bldc joints (8 bytes)
 */
#ifdef __BIG_ENDIAN__
struct BLDCJointCommands
{
    int16_t position;
    uint16_t unused1;
    uint16_t unused3;
    uint16_t unused2;
} __attribute__((packed));
#else
struct BLDCJointCommands
{
    int16_t position;
    uint16_t unused1;
    uint16_t unused2;
    uint16_t unused3;
} __attribute__((packed));
#endif

/**
 * command values which are send
 * to the ankle joints (8 bytes)
 */
#ifdef __BIG_ENDIAN__
struct AnkleJointCommands
{
    int16_t roll;
    int16_t pitch;
    uint16_t unused2;
    uint16_t unused1;
} __attribute__((packed));
#else
struct AnkleJointCommands
{
    int16_t pitch;
    int16_t roll;
    uint16_t unused1;
    uint16_t unused2;
} __attribute__((packed));
#endif

/**
 * command values which are send
 * to the toes (8 bytes)
 */
/* #ifdef __BIG_ENDIAN__ */
/* struct ToeCommands */
/* { */
/*     uint8_t config; */
/*     uint8_t unused; */
/*     int16_t position; */
/*     uint16_t speed; */
/*     uint16_t unused1; */
/* } __attribute__((packed)); */
/* #else */
/* struct ToeCommands */
/* { */
/*     int16_t position; */
/*     uint8_t unused; */
/*     uint8_t config; */
/*     uint16_t unused1; */
/*     uint16_t speed; */
/* } __attribute__((packed)); */
/* #endif */

/**
 * command values which are send
 * to the spine
 */
struct SpineJointCommands
{
    float translation[3];
    float rotation[3];
    uint8_t unused[8];
} __attribute__((packed));

struct BLDCJointTelemetry_Timestamp
{
} __attribute__((packed));

/**
 * telemetry values of a whole leg
 */
struct LegTelemetry
{
    struct BLDCJointTelemetryMemoryMap bldc_joint[4];
    struct AnkleJointTelemetryMemoryMap ankle_joint;
    struct BLDCJointTelemetryMemoryMap toe_joint;
} __attribute__((packed));

/**
 * command values of a whole leg
 */
struct LegCommands
{
    struct BLDCJointCommands bldc_joint[4];
    struct AnkleJointCommands ankle_joint;
    struct BLDCJointCommands toe_joint;
} __attribute__((packed));

/**
 * the memory map of the roboter values
 * which are handled by the fpga on the
 * suzaku board
 */
struct MotorFpgaMemoryMap
{
    struct LegTelemetry leg_telemetry[4]; //needs write access for reset at monsterpp startup
    struct SpineJointTelemetryMemoryMap spine_telemetry;
    struct LegCommands leg_commands[4];
    struct SpineJointCommands spine_commands;
} __attribute__((packed));

struct JointTelemetryMemoryMap
{
    struct LegTelemetry leg_telemetry[4]; //needs write access for reset at monsterpp startup
    struct SpineJointTelemetryMemoryMap spine_telemetry;
} __attribute__((packed));

struct JointCommandsMemoryMap
{
    struct LegCommands leg_commands[4];
    struct SpineJointCommands spine_commands;
} __attribute__((packed));

struct RelayBoardMemoryMap
{
    uint8_t relay_board_command;
    uint8_t unused[3];
    uint8_t relay_board_relay_status;
    uint8_t relay_board_fuse_status;
    uint8_t relay_board_mosfet_status;
    uint8_t relay_board_error_status;
    uint8_t relay_board_voltage;
} __attribute__((packed));

#ifdef __BIG_ENDIAN__
struct RelayBoardFpgaMemoryMap
{
    //uint32_t relay_board_command;
    uint8_t unused1[3];
    uint8_t relay_board_command;
    uint32_t unused2[33];
    uint8_t relay_board_error_status;
    uint8_t relay_board_mosfet_status;
    uint8_t relay_board_fuse_status;
    uint8_t relay_board_relay_status;
} __attribute__((packed));
#else
struct RelayBoardFpgaMemoryMap
{
    uint8_t relay_board_command;
    uint8_t unused1[3];
    uint32_t unused2[33];
    uint8_t relay_board_relay_status;
    uint8_t relay_board_fuse_status;
    uint8_t relay_board_mosfet_status;
    uint8_t relay_board_error_status;
} __attribute__((packed));
#endif

#endif //__REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_

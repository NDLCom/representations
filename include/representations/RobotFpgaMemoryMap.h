#ifndef __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_
#define __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_

#include "representation.h"
#include "AnkleJointTelemetry.h"
#include "BLDCJointTelemetry.h"
#include "SpineJointTelemetry.h"

/**
 * telemetry values which are send
 * by the Toes (32 bytes)
 */
struct ToeTelemetry
{
    uint8_t state;
    uint8_t error;
    uint16_t values[15];
} __attribute__((packed));

/**
 * some defines for the config register in
 * the different joints
 * There are some values only for the BLDC 
 * and some only for the AnkleJoints:
 * BLDC: ENABLE, DIRECT_PWM, POSITION_CTRL, DISABLE_LIMITER
 * Ankle: ENABLE, SPEED_CTRL, DIRECT_PWM, DISABLE_LIMITER, JOINT_COMMANDS, JOINT_OFFSETS
 */
enum {ENABLE=1,
      SPEED_CTRL=2,
      DIRECT_PWM=4,
      POSITION_CTRL=8,
      DISABLE_LIMITER=16,
      JOINT_COMMANDS=32,
      JOINT_OFFSETS=64};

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

    /* uint16_t unused1; */
    /* int16_t position; */
    /* uint16_t unused3; */
    /* uint16_t unused2; */

    //int16_t position; // (-45degree: -2950, 0degree: 0, 45degree: 2950)
    //uint8_t unused;
    //uint8_t config;
    //uint32_t speed; // only 24 bits are used (slow speed: <2000, high speed: ca. 20000)
} __attribute__((packed));
#else
struct BLDCJointCommands
{
    int16_t position;
    uint16_t unused1;
    uint16_t unused2;
    uint16_t unused3;
    //uint8_t config;
    //uint8_t unused;
    //int16_t position; // (-45degree: -2950, 0degree: 0, 45degree: 2950)
    //uint32_t speed; // only 24 bits are used (slow speed: <2000, high speed: ca. 20000)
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
    //int16_t pitch;
    //uint8_t unused;
    //uint8_t config;
    //uint16_t speed;
    //int16_t roll;
} __attribute__((packed));
#else
struct AnkleJointCommands
{
    int16_t pitch;
    int16_t roll;
    uint16_t unused1;
    uint16_t unused2;
    //uint8_t config;
    //uint8_t unused;
    //int16_t pitch;
    //int16_t roll;
    //uint16_t speed;
} __attribute__((packed));
#endif

/**
 * command values which are send
 * to the toes (8 bytes)
 */
#ifdef __BIG_ENDIAN__
struct ToeCommands
{
    uint8_t config;
    uint8_t unused;
    int16_t position;
    uint16_t speed;
    uint16_t unused1;
} __attribute__((packed));
#else
struct ToeCommands
{
    int16_t position;
    uint8_t unused;
    uint8_t config;
    uint16_t unused1;
    uint16_t speed;
} __attribute__((packed));
#endif

/**
 * command values which are send
 * to the spine
 */
struct SpineJointCommands
{
    float translation[3];
    float rotation[3];
    uint8_t unused[8];

    //uint8_t config;
    //uint8_t unused1;
    //int16_t position[6];
    //uint16_t speed;
    //uint16_t unused[8];
} __attribute__((packed));

/**
 * telemetry values of a whole leg
 */
struct LegTelemetry
{
    struct BLDCJointTelemetry bldc_joint[4];
    struct AnkleJointTelemetry ankle_joint;
    struct ToeTelemetry toe_joint;
} __attribute__((packed));

/**
 * command values of a whole leg
 */
struct LegCommands
{
    struct BLDCJointCommands bldc_joint[4];
    struct AnkleJointCommands ankle_joint;
    struct ToeCommands toe_joint;
} __attribute__((packed));

/**
 * the memory map of the roboter values
 * which are handled by the fpga on the
 * suzaku board
 */
struct MotorFpgaMemoryMap
{
    struct LegTelemetry leg_telemetry[4]; //needs write access for reset at monsterpp startup
    struct SpineJointTelemetry spine_telemetry;
    struct LegCommands leg_commands[4];
    struct SpineJointCommands spine_commands;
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

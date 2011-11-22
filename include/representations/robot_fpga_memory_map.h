#ifndef __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_
#define __REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_

#include "representation.h"
#include "bldc_joint_telemetry.h"

/**
 * telemetry values which are send
 * by the ankle joints
 */
struct AnkleTelemetry
{
    uint16_t state;                   // 0
    uint16_t position_motor1;         // 1
    uint16_t encoder_pos_low_motor1;  // 2
    uint16_t encoder_pos_high_motor1; // 3
    uint16_t speed_motor1;            // 4
    uint16_t pwm_dir_motor1;          // 5
    uint16_t current_motor1;          // 6
    uint16_t free1;                   // 7
    uint16_t position_motor2;         // 8
    uint16_t encoder_pos_low_motor2;  // 9
    uint16_t encoder_pos_high_motor2; // 10
    uint16_t desired_lut_position;    // 11
    uint16_t pwm_dir_motor2;          // 12
    uint16_t current_motor2;          // 13
    uint16_t free2;                   // 14
    uint16_t free3;                   // 15
} __attribute__((packed));

/**
 * telemetry values which are send
 * by the Toes
 */
struct ToeTelemetry
{
    uint16_t values[8];
} __attribute__((packed));

/**
 * telemetry values which are send
 * by the spine
 */
struct SpineTelemetry
{
    uint16_t values[32];
} __attribute__((packed));

/**
 * some defines for the config register in
 * the different joints
 */
enum {ENABLE=1, DIRECT_PWM=4, SPEED_PRE_CONTROL=8, DISABLE_LIMITER=16};

/**
 * command values which are send
 * to the bldc joints
 */
#if __BYTE_ORDER == __BIG_ENDIAN
struct BLDCJointCommands
{
    uint32_t speed; // only 24 bits are used (slow speed: <2000, high speed: ca. 20000)
    int16_t position; // (-45degree: -2950, 0degree: 0, 45degree: 2950)
    uint8_t unused;
    uint8_t config;
} __attribute__((packed));
#else
struct BLDCJointCommands
{
    uint8_t config;
    uint8_t unused;
    int16_t position; // (-45degree: -2950, 0degree: 0, 45degree: 2950)
    uint32_t speed; // only 24 bits are used (slow speed: <2000, high speed: ca. 20000)
} __attribute__((packed));
#endif

/**
 * command values which are send
 * to the ankle joints
 */
struct AnkleCommands
{
    uint8_t config;
    uint8_t unused1;
    int16_t pitch;
    int16_t roll;
    uint16_t speed;
    uint16_t unused[4];
    //uint8_t values[16];
} __attribute__((packed));

/**
 * command values which are send
 * to the toes
 */
struct ToeCommands
{
    uint8_t config;
    uint8_t unused1;
    int16_t position;
    uint16_t speed;
    uint16_t unused;
    //uint8_t values[8];
} __attribute__((packed));

/**
 * command values which are send
 * to the spine
 */
struct SpineCommands
{
    uint8_t config;
    uint8_t unused1;
    int16_t position[6];
    uint16_t speed;
    uint16_t unused[8];
    //uint8_t values[32];
} __attribute__((packed));

/**
 * telemetry values of a whole leg
 */
struct LegTelemetry
{
    struct BLDCJointTelemetry bldc_joint[4];
    struct AnkleTelemetry ankle_joint;
    struct ToeTelemetry toe;
} __attribute__((packed));

/**
 * command values of a whole leg
 */
struct LegCommands
{
    struct BLDCJointCommands bldc_joint[4];
    struct AnkleCommands ankle_joint;
    struct ToeCommands toe;
} __attribute__((packed));

/**
 * the memory map of the roboter values
 * which are handled by the fpga on the
 * suzaku board
 */
struct MotorFPGAMemoryMap
{
    const struct LegTelemetry leg_telemetry[4];
    const struct SpineTelemetry spine_telemetry;
    struct LegCommands leg_commands[4];
    struct SpineCommands spine_commands;
} __attribute__((packed));




#if __BYTE_ORDER == __BIG_ENDIAN
struct RS232DevicesMemoryMap
{
    //uint8_t unused1[3];
    uint32_t relay_board_command;
    uint8_t unused2[80];
    //uint8_t unused3[3];
    uint32_t relay_board_relay_status;
    //uint8_t unused4[3];
    uint32_t relay_board_fuse_status;
    //uint8_t unused5[3];
    uint32_t relay_board_mosfet_status;
    //uint8_t unused6[3];
    uint32_t relay_board_error_status;
} __attribute__((packed));
#else
struct RS232DevicesMemoryMap
{
    uint8_t relay_board_command;
    uint8_t unused1[3];
    uint8_t unused2[80];
    uint8_t relay_board_relay_status;
    uint8_t unused3[3];
    uint8_t relay_board_fuse_status;
    uint8_t unused4[3];
    uint8_t relay_board_mosfet_status;
    uint8_t unused5[3];
    uint8_t relay_board_error_status;
    uint8_t unused6[3];
} __attribute__((packed));
#endif

#endif //__REPRESENTATIONS_ROBOT_FPGA_MEMORY_MAP_H_

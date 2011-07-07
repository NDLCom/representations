#ifndef REPRESENTATIONS_SENSOR_ARRAY_H
#define REPRESENTATIONS_SENSOR_ARRAY_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_SENSOR_ARRAY_VECTOR_LEN 14
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X 7
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y 7
        //HW1: 14 channels in the moment MZ:...?
#define REPRESENTATIONS_SENSOR_ARRAY_NUMMUXE 3
        //HW1: 3 dedicated mux-devices
/**
 * @brief Defines used by USER and uC to adjust state and behaviour of existing jobs
 */
#define CMD_JOBMANAGER_JOBMASK      0xFF000000  /**< mask to be used with parameter to get job selection mask*/
#define CMD_JOBMANAGER_HEARTBEAT    0x80000000  /**< mask for the heartbeat job (if bit is set, job will be enabled. it will be disabled otherwise)*/
#define CMD_JOBMANAGER_SELF         0x40000000
#define CMD_JOBMANAGER_SAMPLE       0x20000000
#define CMD_JOBMANAGER_CONDUCTANCE  0x10000000
#define CMD_JOBMANAGER_DISTANCE     0x08000000
#define CMD_JOBMANAGER_DRIFTCOMP    0x04000000
#define CMD_JOBMANAGER_ACCELERATION 0x02000000

/*DEPRECATED! USE REGISTERS!*/
//#define CMD_JOBMANAGER_PARAMMASK    0x000FFFFF  [>*< mask to be used to get parameters for a specific job (this will only work if ONE bit is set in job mask)<]
//#define CMD_JOBMANAGER_CHXMASK      0x00070000  [>*< parameters for continuous sampling (e.g. CHannelX = 0-7)<]
//#define CMD_JOBMANAGER_CHYMASK      0x00007000
//#define CMD_JOBMANAGER_CHZMASK      0x00000700
//#define CMD_JOBMANAGER_GAINMASK     0x00000030  [>*< gain selection: 1,10,100,1000<]
//#define CMD_JOBMANAGER_SRMASK       0x0000000F  [>*< sample rate selection<]
//#define CMD_JOBMANAGER_SRFACT       10          [>*< in 1/10 ms => 1 ms between samples => 0.5, 1, ... , 15 ms selectable<]
//#define CMD_JOBMANAGER_FAST         0x10000001  [>*< fast mode for sensor array readout => c.a. 100Hz<]
//#define CMD_JOBMANAGER_SLOW         0x10000000  [>*< slow mode for sensor array readout => c.a. 50Hz<]
//#define CMD_JOBMANAGER_VOLTAGEMASK  0x0000FFFF  [>*< mask for the 12 Bit DAC Voltage<]   

#ifdef __cplusplus
namespace Representations
{
#endif
    /**
     * \brief DEPRECATED! Used to send commands from a controller to the STM32.
     * Contains a CMD-id plus a specific payload. Both may be defined in the
     * user code.
     */
    struct SensorArray_cmd
    {
        struct Representation mBase;

        /** Value representing a specific command to execute. */
        uint8_t cmdId;
        union
        {
            /*
             * what should be done... to be encoded independently by
             * the user in the code
             */
            uint32_t parameter;
            uint8_t raw[4];
        } __attribute__((packed)) data;
    } __attribute__((packed));

    /**
     * \brief This telegram contains the data of all possible channels.
     * a complete measurement
     */
    struct SensorArray_matrixData
    {
        struct Representation mBase;

        /**
         * Entries are conductances in arbitrary units.
         */
        int32_t matrix[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X][REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y];

    } __attribute__((packed));

    /**
     * \brief This telegram contains the data of all possible channels.
     * a complete measurement
     */
    struct SensorArray_thresholdedMatrixData
    {
        struct Representation mBase;

        /**
         * Entries are conductances in arbitrary units.
         */
        int32_t matrix[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X][REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y];

    } __attribute__((packed));

    /**
     * \brief DEPRECATED! This telegram contains the data of all possible channels.
     * Thresholded raw-values.
     */
    struct SensorArray_matrixFilteredData
    {
        struct Representation mBase;

        /**
         * Bit 1: threshold
         * Bit 2: low pass
         */
        uint8_t mode;
        /**
         * Filtered data.
         */
        int32_t matrix[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X][REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y];

    } __attribute__((packed));

    /**
     * \brief This telegram contains the data of all possible channels.
     * a complete measurement
     */
    struct SensorArray_vectorData
    {
        struct Representation mBase;

        /**
         * \brief Voltage measured in uV.
         * ATTENTION: in the moment one adc-digit is 5V/16Bit=76.3uV, and in
         * this 32bit expression the smallest number will be a 76, which
         * introduces a static offset-error of -0.4%...
         */
        int32_t vectorVoltage_uV[REPRESENTATIONS_SENSOR_ARRAY_VECTOR_LEN];

    } __attribute__((packed));

    /**
     * \brief Contains the complete data of one specific channel.
     * Vot all channels have always to be transmitted. This one contains also
     * gain-data to be able to intepret it.
     */
    struct SensorArray_channelData
    {
        struct Representation mBase;

        /** which channel is measured (0-7). */
        uint8_t channelId_x;
        /** which channel is measured (0-7). */
        uint8_t channelId_y;
        /** which channel is measured (0-7). */
        uint8_t channelId_z;
        /**
         * Which instrument instrument amplifier gain was used for this
         * specific measurement.
         */
        uint8_t channelGain;
        /** Measured voltage in uV TODO: warum signed? MS: Weil auch negative Spannungen anliegen können*/
        int32_t channelVoltage_uV;
    } __attribute__((packed));

    /**
     * \brief DEPRECATED! Hardwaredependent data to be sent once by the STM32 after startup.
     * Represents all data which the Gui has to know to interpret the
     * voltage measurements.
     */
    struct SensorArray_calibration
    {
        struct Representation mBase;

        /** For all 3 muxes the voltage measured at zero (grounded) input. */
        uint32_t muxOffset_uV[REPRESENTATIONS_SENSOR_ARRAY_NUMMUXE];
        /** Which channels are populated by sensornodes (7 bit mask). */
        uint8_t occupationMask_x;
        /** Which channels are populated by sensornodes (7 bit mask). */
        uint8_t occupationMask_y;
        /** Which channels are populated by sensornodes (7 bit mask). */
        uint8_t occupationMask_z;
        /** Reference voltage for instrument amplifier (HW1: 2.5V). */
        uint32_t itaRef_uV;
        /** Reference voltage for analog to digital converter (HW1: 5V). */
        uint32_t adcRef_uV;
        /** resolution of analog to digital converter  in bits (HW1: 16bit). */
        uint8_t adcRrange_bits;
    } __attribute__((packed));
#ifdef __cplusplus
}; //of namespace
#endif

#endif //of guard

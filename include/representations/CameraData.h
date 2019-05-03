/**
 * @file include/representations/CameraData.h
 *
 * @author Benjamin Huelsen
 * @date Mai 2019
 */

#ifndef REPRESENTATIONS_CAMERADATA_H
#define REPRESENTATIONS_CAMERADATA_H

#include "Representation.h"

/**
 *
 * @brief Definition of camera command IDs
 */
#define CAMERA_CMD_STOP_STREAM              0x00
#define CAMERA_CMD_START_STREAM             0x01
#define CAMERA_CMD_INIT_SETTING             0x02
#define CAMERA_CMD_SET_FRAME_RATE           0x03
#define CAMERA_CMD_SET_RESOLUTION           0x04
#define CAMERA_CMD_SET_COMPRESSION_FORMAT   0x05

/**
 *
 * @brief Definition of camera node states
 */
#define CAMERA_STREAM_STOPPED 0x00
#define CAMERA_STREAM_RUNNING 0x01

/**
 *
 * @brief Image settings of camera
 */
struct ImageSettings
{
    uint8_t mPixelFormat;
    uint8_t mCompressionFormat;
    uint8_t mFramerate;
    uint16_t mImageWidth;
    uint16_t mImageHeight;
} __attribute__((packed));

/**
 *
 * @brief This message is used to command a camera node
 */
struct RepresentationsCameraCommand
{
    struct Representation mBase;
    
    /* Command ID */
    uint8_t mCommand;
    
    /* Camera settings which are not relevant in the context of the received command ID 
     * will be ignored by the camera node */
    struct ImageSettings mSettings;
} __attribute__((packed));

/**
 *
 * @brief This message contains the telemetry data of the camera node
 */
struct RepresentationsCameraTelemetry
{
    struct Representation mBase;
    
    /* Current state of the camera node */
    uint8_t state;
    
    /* Current image status of the camera node */
    struct ImageSettings mStatus;
} __attribute__((packed));

/**
 *
 * @brief This message contains part of a serialized image 
 * tagged with a sequence number and the resolution of the captured image 
 */
struct RepresentationsCameraData
{
    struct Representation mBase;

    /* Current width and height of the capture image of which the received
     * image data is part of */
    uint16_t mImageWidth;
    uint16_t mImageHeight;
    
    /* Along with the image width and height, the sequence number is used to determine the current position 
     * of the received image data within the whole image. On receiver side it is used for deserialization 
     * of the camera stream data and reassembly of the captured image or video stream */
    uint32_t mSequenceNumber;

    /* All bytes left are used for image data */
    uint8_t mImageData[255 - ( sizeof(struct Representation) + ( 2 * sizeof(uint16_t) ) + sizeof(uint32_t) )];
} __attribute((packed));

#ifdef __cplusplus
namespace representations
{
    struct CameraCommand : public ::RepresentationsCameraCommand {} __attribute__((packed));
    struct CameraTelemetry : public ::RepresentationsCameraTelemetry {} __attribute__((packed));
    struct CameraData : public ::RepresentationsCameraData {} __attribute__((packed));

};
#endif /* __cplusplus */

#endif /* REPRESENTATIONS_CAMERADATA_H */

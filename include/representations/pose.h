#ifndef REPRESENTATIONS_POSE_H
#define REPRESENTATIONS_POSE_H

#include "representation.h"

#define REPRESENTATIONS_POSE_MODE_REQUEST  1
#define REPRESENTATIONS_POSE_MODE_SENSOR 2

struct RepresentationsPose
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /**
     * Mode: Request sent to robot or measured pose.
     * Use REPRESENTATIONS_POSE_MODE_* defines for this byte.
     */
    uint8_t mMode;

    /**
     * Rotations. -32767 to 32767: -Pi to Pi
     */
    float rotX;
    float rotY;
    float rotZ;

    /**
     * Translations. Unit: mm
     */
    float transX;
    float transY;
    float transZ;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct Pose : public ::RepresentationsPose {} __attribute__((packed));
}; //of namespace
#endif

#endif

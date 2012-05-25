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
     * Rotation in radian.
     */
    float mRotationX;
    float mRotationY;
    float mRotationZ;

    /**
     * Translations. Unit: mm
     */
    float mTranslationX;
    float mTranslationY;
    float mTranslationZ;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct Pose : public ::RepresentationsPose {} __attribute__((packed));
}; //of namespace
#endif

#endif

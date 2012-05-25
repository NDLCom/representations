#ifndef REPRESENTATIONS_MARS_SPINE_H
#define REPRESENTATIONS_MARS_SPINE_H

#include "representation.h"

/* defines for the mFlags value */
#define REPRESENTATIONS_MARS_SPINE_COMMAND   (1 << 0)
#define REPRESENTATIONS_MARS_SPINE_TELEMETRY (1 << 1)
/** This flag bit indicates that the values are velocities. */
#define REPRESENTATIONS_MARS_SPINE_SPEED     (1 << 2)

struct RepresentationsMarsSpine
{
    struct Representation mBase;

    /**
     * Translation of the spine. Unit: mm or mm/s (@see mFlags).
     */
    float mTranslation[3];

    /**
     * Orientation of the spine as a quaternion.
     * http://eigen.tuxfamily.org/dox-2.0/classEigen_1_1Quaternion.html#details
     */
    float mRotationQuaternionW;
    float mRotationQuaternionX;
    float mRotationQuaternionY;
    float mRotationQuaternionZ;

    uint8_t mFlags; ///< Look at macros above.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MarsSpine : public RepresentationsMarsSpine {} __attribute__((packed));
}; //of namespace
#endif

#endif

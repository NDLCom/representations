#ifndef REPRESENTATIONS_SPINE_H
#define REPRESENTATIONS_SPINE_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    /**
     * @brief This telegram contains the pose data sent to the Central Spine Electronics
     */
    struct Spine_Pose
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        /**
         * Translation vector (handled by the IK in Spine Central Electronics)
         * This vector is relative to the CS in the center of the shoulder plane
         */
        float mTranslation[3];

        /**
         * Rotation vector (handled by the IK in Spine Central Electronics)
         * This vector contains the angles in grad by which the hip plane will be rotated relative to the shoulder plane
         */
        float mRotation[3];

    } __attribute__((packed));

    /**
     * @brief This telegram contains the current spine state necessary to compute the FT-vector
     */
    struct Spine_State
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        /**
         * Orientation vectors of the six struts of the iStruct Spine
         */
        float mOrientations[3][6];

        /**
         * Positions of the six contact points of strut and motors relative to the CS in the center of the stiff reference plane (shoulder)
         */
        float mContactPoints[3][6];

    } __attribute__((packed));
#ifdef __cplusplus
}; //of namespace
#endif

#endif

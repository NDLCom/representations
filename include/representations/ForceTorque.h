#ifndef REPRESENTATIONS_FORCE_TORQUE_H
#define REPRESENTATIONS_FORCE_TORQUE_H

#include "Representation.h"

/**
 * wishlist:
 * - force+torque abs vector (peter, fpga in mantis gripper würden sich freuen)
 * - sensor if field (tom koller, will drei sensoren der microdms simultan auslesen
 *
 * additional 2*4+1=9 bytes per packet...
 */

struct ForceTorque
{
    /**
     * The Representation base
     *
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    float forceX;
    float forceY;
    float forceZ;
    float torqueX;
    float torqueY;
    float torqueZ;
} __attribute__((packed));

/**
 * forces and torques as 32 bit signed integer, in milli-Newton and
 * milli-Newton-meter.
 *
 * TODO: write about the range of values possible...
 */
struct ForceTorqueInt
{
    /**
     * The Representation base
     *
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    int32_t forceX_mN;
    int32_t forceY_mN;
    int32_t forceZ_mN;
    int32_t torqueX_mNm;
    int32_t torqueY_mNm;
    int32_t torqueZ_mNm;
} __attribute__((packed));

struct ForceTorqueOverall
{
    /**
     * The Representation base
     *
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    struct {
        float forceX;
        float forceY;
        float forceZ;
        float torqueX;
        float torqueY;
        float torqueZ;
    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
    struct {
        float forceX;
        float forceY;
        float forceZ;
        float torqueX;
        float torqueY;
        float torqueZ;
    } __attribute((packed)) mSpine;
} __attribute__((packed));

/** A single force/torque value as float, in N or Nm.
 *
 * Useful for all the single element force or torque sensors, avoiding sending
 * 5 unused float values along with every useful value.
 */
struct ForceSingle
{
    /**
     * The Representation base
     *
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /** The force value in N or torque value in Nm
     */
    float force;
} __attribute__((packed));




#ifdef __cplusplus
namespace representations
{
    struct ForceTorque : public ::ForceTorque {} __attribute__((packed));
    struct ForceTorqueInt : public ::ForceTorqueInt {} __attribute__((packed));
    struct ForceTorqueOverall : public ::ForceTorqueOverall {} __attribute__((packed));
    struct ForceSingle : public ::ForceSingle {} __attribute__((packed));

} //of namespace
#endif

#endif

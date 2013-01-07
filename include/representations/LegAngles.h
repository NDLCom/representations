#ifndef REPRESENTATIONS_LEG_ANGLES_H
#define REPRESENTATIONS_LEG_ANGLES_H

#include "representation.h"

/* NOT used as a representation but as a common structure for the following
 * representations in this file.
 * \sa kinematics::BigApeLeg::DOFs
 */
struct _RepresentationsLegAnglesDOFs
{
    float hip1;
    float hip2;
    float hip3;
    float knee;
    float ankleY;
    float ankleX;
    float ankleZ;
    float footRear;
    float footFront;
    float toeLeft;
    float toeRight;
} __attribute__((packed));

/** The target positions of the motors. */
struct LegAnglesRequested
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));

/** The measured positions of the motors. */
struct LegAnglesMeasured
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));

/** The requested velocity of the motors. */
struct LegAnglesRequestedVelocity
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));

/** The measured position from ichaus encoders. */
struct LegAnglesMeasuredIcHaus
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));

/** The requested torque of the motors (for possible future use). */
struct LegAnglesRequestedTorque
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));

/** The measured torque of the motors (used in MARS plugin). */
struct LegAnglesMeasuredTorque
{
    struct Representation mBase;
    struct _RepresentationsLegAnglesDOFs legs[4];
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    /* within the representations-namepace.
     * To make forward-declarations possible, don't use typedef here. */ 
    struct LegAnglesRequested: public ::LegAnglesRequested {} __attribute__((packed));
    struct LegAnglesMeasured: public ::LegAnglesMeasured {} __attribute__((packed));
    struct LegAnglesRequestedVelocity: public ::LegAnglesRequestedVelocity {} __attribute__((packed));
    struct LegAnglesMeasuredIcHaus: public ::LegAnglesMeasuredIcHaus {} __attribute__((packed));
    struct LegAnglesRequestedTorque: public ::LegAnglesRequestedTorque {} __attribute__((packed));
    struct LegAnglesMeasuredTorque: public ::LegAnglesMeasuredTorque {} __attribute__((packed));
}; //of namespace
#endif

#endif

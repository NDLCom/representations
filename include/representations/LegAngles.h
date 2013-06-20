#ifndef REPRESENTATIONS_LEG_ANGLES_H
#define REPRESENTATIONS_LEG_ANGLES_H

#include "Representation.h"

/** The target positions of the motors. */
struct LegAnglesRequested
{
    struct Representation mBase;
    struct {
        float hip1;
        float hip2;
        float hip3;
        float knee;
        float ankleY;
        float ankleX;
        // 20130620: to be discussed: needed fo rankle joint controller debugging, but will break old protologs
        //float ankleMotor1;
        //float ankleMotor2;
        float toeMotor;
    } legs[4];
} __attribute__((packed));

/** The measured positions of the motors. */
struct LegAnglesMeasured
{
    struct Representation mBase;
    struct {
        float hip1;      // opt encoder
        float hip2;      // opt encoder
        float hip3;      // opt encoder
        float knee;      // opt encoder
        float ankleY;    // ic-haus
        float ankleX;    // ic-haus
        float ankleZ;    // ic-haus
        float ankleMotor1;
        float ankleMotor2;
        float footRear;  // ic-haus
        float footFront; // ic-haus
        float toeLeft;   // ic-haus
        float toeRight;  // ic-haus
        float toeMotor;
    } legs[4];
} __attribute__((packed));



#ifdef __cplusplus
namespace representations
{
    /* within the representations-namepace.
     * To make forward-declarations possible, don't use typedef here. */
    struct LegAnglesRequested: public ::LegAnglesRequested {} __attribute__((packed));
    struct LegAnglesMeasured: public ::LegAnglesMeasured {} __attribute__((packed));
}; //of namespace
#endif

#endif


#ifndef REPRESENTATIONS_TRANSFITGRIPPERDATA_H
#define REPRESENTATIONS_TRANSFITGRIPPERDATA_H

#include "Representation.h"

struct TransfitGripperFingerDataElement {
    /**
     * For pressure sensels:
     * Bits 0-2: across position of the sensel
     * Bits 3-5: parallel position of the sensel
     * For distance sensors:
     * Bits 0-5: 0: facing to inside the gripper
     *           1: facing outside, i.E. the tip distance sensor
     * For rotation sensors:
     * Bits 0-5: always 0
     * For all:
     * Bits 8-9: board number: 0: proximal, 1: intermedial, 2: distal, 3: motor
     * Bits 10-12: finger number; 6 is base board
     */
    uint16_t sensorposition;
    /** Sensor data.
     *
     * For Dark field, Light field and differential tactile measurements,
     * 0 to 4096 (technically, -4096 to 4096 for the differential measurements)
     * For distance, the unit is mm.
     * For absolute rotations, 0 to 4096 with 2048 as origin position.
     */
    int16_t sensordata;
};

/** TransfitGripper specific data type for rotation, distance and tactile sensors
 */
struct TransfitGripperFingerData {
    struct Representation mBase;

    /** The type of measurement.
     *
     * 0: Dark field, 1: Light field, 2: differential, 3: distance, 4: rotations
     */
    uint8_t measurement_type;
    /** Actual data elements including their position on the gripper
     */
    struct TransfitGripperFingerDataElement elements[0];
};

#ifdef __cplusplus
namespace representations
{
    //typedef RobotStatus RepresentationsRobotStatus;
    struct TransfitGripperFingerData : public ::TransfitGripperFingerData {} __attribute__((packed));
} //of namespace
#endif


#endif /*REPRESENTATIONS_TRANSFITGRIPPERDATA_H*/

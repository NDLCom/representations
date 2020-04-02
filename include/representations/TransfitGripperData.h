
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
    int16_t sensordata;
};

struct TransfitGripperFingerData {
    struct Representation mBase;

    /// 0: Dark field, 1: Light field, 2: differential, 3: distance, 4: rotations
    uint8_t measurement_type;
    struct TransfitGripperFingerDataElement elements[0];//more elements follow, up to packet size
};

#ifdef __cplusplus
namespace representations
{
    //typedef RobotStatus RepresentationsRobotStatus;
    struct TransfitGripperFingerData : public ::TransfitGripperFingerData {} __attribute__((packed));
} //of namespace
#endif


#endif /*REPRESENTATIONS_TRANSFITGRIPPERDATA_H*/

#ifndef REPRESENTATIONS_IMUDATA_H_
#define REPRESENTATIONS_IMUDATA_H_

#include "Representation.h"

/**
 * imu data which are
 * memory mapped in the suzaku
 */
struct IMUData
{
    float temperature;
    float acceleration[3]; /** transmitted  in mm/s^2 -- not what the actual imu output, but what
                             monsterpp uses internally */
    float turn_rate[3];
    float magnetometer[3];
    float orientation[3]; /**< Euler angles in radian. by convention we use YawPitchRoll. but the
                            xsens IMU are sending in RollPitchYaw, which is changed by monsterpp in
                            the FpgaReadModule. so always where you'll encounter this packet, please
                            assume YawPitchRoll!!! */
} __attribute__((packed));

/**
 * The message which is send by the suzaku
 * including the IMUData
 */
struct IMUDataMessage
{
    struct Representation mBase;
    uint8_t imu_id;
    struct IMUData data;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct IMUDataMessage : public ::IMUDataMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //REPRESENTATIONS_IMUDATA_H_

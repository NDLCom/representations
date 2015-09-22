#ifndef MULTI_EFUSE_BOARD_DATA_H_
#define MULTI_EFUSE_BOARD_DATA_H_

#include "Representation.h"

struct MultiEFuseBoardResponse //Efuse response this struckt
{
    struct Representation mBase;
    uint8_t fuse_on;
    uint8_t fuse_default;
    uint8_t fuse_blown;
    uint8_t fuse_vgood;
    uint8_t fuse0_value;
    uint8_t fuse1_value;
    uint8_t fuse2_value;
    uint8_t fuse3_value;
    uint8_t fuse4_value;
    uint8_t fuse5_value;
    uint8_t fuse6_value;
    uint8_t fuse7_value;
    uint8_t fuse0_current;
    uint8_t fuse1_current;
    uint8_t fuse2_current;
    uint8_t fuse3_current;
    uint8_t fuse4_current;
    uint8_t fuse5_current;
    uint8_t fuse6_current;
    uint8_t fuse7_current;

} __attribute__((packed));

//ctrl-Byte bit shift (in struct MultiEFuseBoardCtrl)
#define NDL_CTRL_BIT_STATE		0	//fuse on/off
#define NDL_CTRL_BIT_DEFAULT		1	//default on/off
#define NDL_CTRL_BIT_BLOWN		3	//fuse blown yes/no
#define NDL_CTRL_BIT_VGOOD		4	//voltage good yes/no
#define NDL_CTRL_BIT_RESPOND		6	//efuse responds with packet
#define NDL_CTRL_BIT_SET_PARAMS		7	//set new parameter

struct MultiEFuseBoardCtrl //Struct to send to Efuse
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    uint8_t channel;	//channel 0...7
    uint8_t ctrl;	//controlbyte
    uint8_t fuse_value;
    uint8_t curent;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MultiEFuseBoardResponse : public ::MultiEFuseBoardResponse {} __attribute__((packed));
    struct MultiEFuseBoardCTRL : public ::MultiEFuseBoardCTRL {} __attribute__((packed));
} //of namespace
#endif

#endif //MULTI_EFUSE_BOARD_DATA_H_

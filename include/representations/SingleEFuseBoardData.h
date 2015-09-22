#ifndef SINGLE_EFUSE_BOARD_DATA_H_
#define SINGLE_EFUSE_BOARD_DATA_H_

#include "Representation.h"

//ctrl-Byte bit shift (in struct SingleEFuseBoardData)
#define NDL_CTRL_BIT_STATE		0	//fuse on/off
#define NDL_CTRL_BIT_DEFAULT		1	//default on/off
#define NDL_CTRL_BIT_BLOWN		3	//fuse blown yes/no
#define NDL_CTRL_BIT_VGOOD		4	//voltage good yes/no
#define NDL_CTRL_BIT_RESPOND		6	//efuse responds with packet
#define NDL_CTRL_BIT_SET_PARAMS		7	//set new parameter

struct SingleEFuseBoardData
{
    struct Representation mBase;

    uint8_t command;        ///< Command base on the EFuseCommand
    uint16_t currentLimit;  ///< Current at which fuse should blow
    uint16_t currentActual; ///< Actual current flowing through the fuse

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct SingleEFuseBoardData : public ::SingleEFuseBoardData {} __attribute__((packed));
} //of namespace
#endif

#endif //SINGLE_EFUSE_BOARD_DATA_H_

#ifndef EFUSE_BOARD_DATA_H_
#define EFUSE_BOARD_DATA_H_

#include "Representation.h"

//status bit positions
#define EFUSE_STATUS_ENABLE	0
#define EFUSE_STATUS_DEFAULT	1
#define EFUSE_STATUS_ERROR	2
#define EFUSE_STATUS_VGOOD	3

struct RepresentationsEFuseBoardData
{
    struct Representation mBase;
    uint8_t channel;	  ///< Channelnumber
    uint8_t status;        ///< Command base on the EFuseCommand
    uint16_t currentLimit;  ///< Current at which fuse should blow
    uint16_t currentActual; ///< Actual current flowing through the fuse

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct EFuseBoardData : public ::RepresentationsEFuseBoardData {} __attribute__((packed));
} //of namespace
#endif

#endif //EFUSE_BOARD_DATA_H_

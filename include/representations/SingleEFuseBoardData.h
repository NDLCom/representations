#ifndef SINGLE_EFUSE_BOARD_DATA_H_
#define SINGLE_EFUSE_BOARD_DATA_H_

#include "Representation.h"
#include "stdint.h"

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

#ifndef _SHEETMETALHAND_H_
#define _SHEETMETALHAND_H_

#include "representation.h"

struct SheetMetalHand
{
    struct Representation mBase;

    uint16_t angle[8];
    uint16_t svnRev;
    uint8_t msgType; // 0: send from uC to PC, 1: receive
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct SheetMetalHand : public ::SheetMetalHand {} __attribute__((packed));
}; //of namespace
#endif

#endif //_SHEETMETALHAND_H__

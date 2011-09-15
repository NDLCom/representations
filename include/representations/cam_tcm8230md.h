#ifndef _REPRESENTATIONS_TCM_CAM8230MD_H_
#define _REPRESENTATIONS_TCM_CAM8230MD_H_

#include "representation.h"
#include "stdint.h"


struct CAM_TCM8230MD
{
    struct Representation mBase;

    uint16_t sequenceNumber;
    uint8_t imageData[252];

} __attribute__((packed));

struct SynthesisTime
{
    struct Representation mBase;

    uint8_t sequenceNumber;
  uint8_t synthesisTime[4]; // in seconds sind 1970, see time.h

} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct CAM_TCM8230MD : public ::CAM_TCM8230MD {} __attribute__((packed));
    struct CAM_TCM8230MD : public ::SynthesisTime {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_TCM_CAM8230MD_H_*/

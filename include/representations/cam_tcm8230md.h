#ifndef _REPRESENTATIONS_TCM_CAM8230MD_H_
#define _REPRESENTATIONS_TCM_CAM8230MD_H_

#include "Representation.h"
#include "stdint.h"

struct CAM_TCM8230MD
{
    struct Representation mBase;

    uint16_t sequenceNumber;

    /* all bytes left are used for the image data */
    uint8_t imageData[255-(sizeof(uint16_t)+sizeof(struct Representation))];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct CAM_TCM8230MD : public ::CAM_TCM8230MD {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_TCM_CAM8230MD_H_*/

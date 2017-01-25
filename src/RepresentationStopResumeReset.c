#include "represupport/RepresentationStopResumeReset.h"
#include "represupport/RepresentationSupport.h"
#include "ndlcom/Types.h"

// default implementation to stop, reset and resume a device.
void representationStopDevice(void *context, const struct NDLComHeader *header,
                const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    config->stopped = 1;
}

void representationResumeDevice(void *context, const struct NDLComHeader *header,
                  const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    config->stopped = 0;
}

void representationResetDevice(void *context, const struct NDLComHeader *header,
                 const void *payload, const void *origin) {
    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    if (config->resetDevice) {
        config->resetDevice();
    }
}

/* simple: store the function pointer to reset the device */
void representationSetResetFunction(struct RepresentationConfig *config,
                                    void (*resetFunction)(void)) {
    config->resetDevice = resetFunction;
}

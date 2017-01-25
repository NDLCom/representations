#ifndef REPRESENTATIONSTOPRESUMERESET_H
#define REPRESENTATIONSTOPRESUMERESET_H

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

struct NDLComHeader;
struct RepresentationConfig;

// default implementation to stop, reset and resume a device.
void representationStopDevice(void *context, const struct NDLComHeader *header,
                              const void *payload, const void *origin);
void representationResumeDevice(void *context,
                                const struct NDLComHeader *header,
                                const void *payload, const void *origin);
void representationResetDevice(void *context, const struct NDLComHeader *header,
                               const void *payload, const void *origin);


/**
 * @brief Register a new function to reset the device
 *
 * Does make sense in context of a Microcontroller. A linux-system might not be
 * able to reset properly in an easy manner.
 */
void representationSetResetFunction(struct RepresentationConfig *config,
                                    void (*resetFunction)(void));

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONSTOPRESUMERESET_H*/

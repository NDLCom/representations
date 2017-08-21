#ifndef REPRESENTATIONSTOPRESUMERESET_H
#define REPRESENTATIONSTOPRESUMERESET_H

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

struct NDLComHeader;
struct NDLComExternalInterface;
struct RepresentationConfig;

/**
 * @brief set the "config->stopped" option
 *
 * Preventing any packet from being sent
 *
 * Expects a "RepresentationConfig" as "context" pointer
 */
void representationStopDevice(void *context, const struct NDLComHeader *header,
                              const void *payload,
                              const struct NDLComExternalInterface *origin);

/**
 * @brief clear the "config->stopped" option
 *
 * Expects a "RepresentationConfig" as "context" pointer
 */
void representationResumeDevice(void *context,
                                const struct NDLComHeader *header,
                                const void *payload,
                                const struct NDLComExternalInterface *origin);

/**
 * @brief Reset device is "config->resetDevice" is set
 *
 * Expects a "RepresentationConfig" as "context" pointer. Calls the function
 * pointer settable via "representationSetResetFunction"
 */
void representationResetDevice(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin);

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

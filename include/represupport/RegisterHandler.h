#ifndef REGISTERHANDLER_H
#define REGISTERHANDLER_H

#include "represupport/RegisterSupport.h"
#include "ndlcom/Types.h"

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/** forward decl */
struct RepresentationConfig;
struct NDLComExternalInterface;

void registerDescriptionQueryHandler(
    void *context, const struct NDLComHeader *header, const void *payload,
    const struct NDLComExternalInterface *origin);
void registerValueQueryHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin);
void registerValueWriteHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin);

/**
 * @brief Send RegisterValueResponse of given registerId to given deviceId
 *
 * Create and send a message which contains the current value, obtained by
 * calling the readCallback of the register.
 *
 * While this is actually a helper-function for registerValueQueryHandler(), it
 * can useful for sending the current state after bootup for example, so that
 * the other end knows our current value.
 *
 * Note that an invalid registerId will cause a packet to be sent, with type
 * set to "ERROR". This is a quirk.
 *
 * @param config
 * @param receiverId
 * @param registerId
 */
void registerSendCurrentValue(const struct RepresentationConfig *config,
                              const NDLComId receiverId,
                              const RepresentationsRegisterId registerId);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERHANDLER_H*/

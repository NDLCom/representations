#include "represupport/RegisterHandler.h"
#include "represupport/RegisterTypes.h"
#include "represupport/RepresentationSupport.h"

#include "representations/id.h"

#include <string.h> // strlen+memcpy

void registerDescriptionQueryHandler(
    void *context, const struct NDLComHeader *header, const void *payload,
    const struct NDLComExternalInterface *origin) {

    const struct RepresentationConfig *config =
        (const struct RepresentationConfig *)context;
    const struct RegisterDescriptionQuery *query =
        (const struct RegisterDescriptionQuery *)payload;
    struct RegisterDescriptionResponse response = {{0}};

    const char *desc = NULL;

    response.mRegisterId = query->mRegisterId;

    struct RegisterInformation *info =
        registerInfoForId(&config->storage, query->mRegisterId);

    /* ignore queries for invalid register-ids */
    if (info == NULL) {
        return;
    }

    desc = info->props->description;

    // two cases:
    // - there is a description, which we return in the relevant packet
    // - there is none. then we return an empty response packet
    //
    // both cases: send data produced by the following conundrum:
    size_t txtLen =
        strnlen(desc, NDLCOM_MAX_PAYLOAD_SIZE -
                          sizeof(struct RegisterDescriptionResponse));
    size_t dataLen = (sizeof(response) + sizeof(char) * txtLen);
    uint8_t dataToSend[NDLCOM_MAX_PAYLOAD_SIZE];
    memcpy(dataToSend, &response, sizeof(response));
    memcpy(dataToSend + sizeof(response), desc, sizeof(char) * txtLen);
    representationSend(
        config,
        REPRESENTATIONS_REPRESENTATION_ID_RegisterDescriptionResponse,
        header->mSenderId, dataToSend, dataLen);
}

void registerValueQueryHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin) {

    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    const struct RegisterValueQuery *query =
        (const struct RegisterValueQuery *)payload;

    registerSendCurrentValue(config, header->mSenderId, query->mRegisterId);
}

void registerValueWriteHandler(void *context, const struct NDLComHeader *header,
                               const void *payload,
                               const struct NDLComExternalInterface *origin) {

    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    const struct RegisterValueWrite *write =
        (const struct RegisterValueWrite *)payload;
    /* lookup info from database */
    struct RegisterInformation *info =
        registerInfoForId(&config->storage, write->mRegisterId);
    /*
     * hrmpf... ignore writes to invalid ids or types. some kind of error
     * message would be helpfull...
     */
    if (info == NULL) {
        return;
    }
    /*
     * be sure that the commanded type matches the known type
     */
    if (write->mValue.type != info->props->type) {
        return;
    }
    /* not having a write-callback would mean "read-only" register */
    if (info->writeCallback) {
        info->writeCallback(info, &write->mValue);
    }
}

void registerSendCurrentValue(const struct RepresentationConfig *config,
                              const NDLComId receiverId,
                              const RepresentationsRegisterId registerId) {

    struct RegisterValueResponse response = {{0}};
    const struct RegisterInformation *info =
        registerInfoForId(&config->storage, registerId);

    response.mRegisterId = registerId;

    if (info == NULL) {
        /* there is no register for this id, set the type to "error". note that
         * we will send a package nevertheless! */
        response.mValue.type = REPRESENTATIONS_REGISTER_ERROR;
    } else {

        response.mValue.type = info->props->type;

        /** not having a read-callback... well, its a pointer, so check it
         * anyways */
        if (info->readCallback) {
            info->readCallback(info, &response.mValue);
        }
    }

    /* we have to respond an error-message, even for lookup failures */
    representationSend(config,
                       REPRESENTATIONS_REPRESENTATION_ID_RegisterValueResponse,
                       receiverId, &response, sizeof(response));
}

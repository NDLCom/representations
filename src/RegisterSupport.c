#include "represupport/RegisterSupport.h"
#include "represupport/RepresentationSupport.h"
#include "represupport/RegisterTypes.h"

/* package-type ids for generating the responses */
#include "representations/id.h"

#include <string.h>

/* look up the info-struct for a given Id */
struct RegisterInformation *
registerInfoForId(const struct RegisterStorage *storage,
                  const RepresentationsRegisterId id) {
    struct RegisterInformation *it;
    list_for_each_entry(it, &storage->registerList, list) {
        if (it->actualRegisterId == id) {
            return it;
        }
    }
    return NULL;
}

RepresentationsRegisterId
registerIdForInfo(const struct RegisterStorage *storage,
                  const struct RegisterInformation *info) {
    struct RegisterInformation *it;
    list_for_each_entry(it, &storage->registerList, list) {
        if (it == info) {
            return it->actualRegisterId;
        }
    }
    return REPRESENTATIONS_REGISTER_INVALID_ID;
}

void registerConvertPointerToInfo(const void *from,
                                  struct RegisterInformation *to) {
    memcpy(to->address, from, registerTypeToSize(to->props->type));
}

void registerConvertInfoToPointer(const struct RegisterInformation *from,
                                  void *to) {
    memcpy(to, from->address, registerTypeToSize(from->props->type));
}

void registerDefaultValueReadCallback(
    const struct RegisterInformation *info,
    RepresentationsRegisterValue *toBeReadInto) {
    // simple:
    registerWriteToUnionFromVoid(toBeReadInto, info->address);
}

void registerDefaultValueWriteCallback(
    struct RegisterInformation *info,
    const RepresentationsRegisterValue *toBeWrittenFrom) {
    // simple:
    registerWriteToVoidFromUnion(info->address, toBeWrittenFrom);
}

void registerStorageInit(struct RegisterStorage *storage,
                         const RepresentationsRegisterId firstDynamicReg) {
    /*
     * when adding dynamic registers we have to increase the actual id for each
     */
    storage->mostRecentDynamicRegisterId = firstDynamicReg;
    INIT_LIST_HEAD(&storage->registerList);
}

RepresentationsRegisterId
registerStorageAdd(struct RegisterStorage *storage,
                   struct RegisterInformation *entry) {

    RepresentationsRegisterId registerIdToBeUsed;

    /*
     * check if someone specified a reserved id for this register when calling
     * the function meaning "choose registerId yourselfes"
     *
     * NOTE: we use a define to '-1' on a variable of type uint16_t, so abuse
     * one id which would be actually valid...
     */
    if (entry->props->intendedRegisterId == REPRESENTATIONS_REGISTER_DYNAMIC_ID) {
        /*
         * this is for "dynamic registers" which dont need to have the same id
         * between firmware revisions
         */
        registerIdToBeUsed = storage->mostRecentDynamicRegisterId;
        /*
         * we added a new dynamic register, so increment for the to-be-used
         * index for the next call
         *
         * The last dynamic RegisterId could also be accessed at the tail of
         * the registerList...
         */
        storage->mostRecentDynamicRegisterId++;
    } else {

        registerIdToBeUsed = entry->props->intendedRegisterId;
    }

    /* checks that nobody is trying to fool us with a stupid registerId */
    if (registerIdToBeUsed >= storage->mostRecentDynamicRegisterId) {
        return REPRESENTATIONS_REGISTER_INVALID_ID;
    }

    /*
     * Check that the registerIdToBeUsed is not yet registered by trying to
     * obtain the pointer to a possibly-previously added struct with the
     * registerId we want to set now.
     *
     * TODO: what about double-adding dynamic registers? if we would allow this
     * they would have two different registerIds but represent the same entity
     */
    if (registerInfoForId(storage, registerIdToBeUsed)) {
        return REPRESENTATIONS_REGISTER_INVALID_ID;
    }

    /*
     * As the constant RegisterInformationProps only contains a concrete and
     * fixed RegisterId in case of static registers, in the dynamic case we
     * still need to store the choosen id inside the struct.
     */
    entry->actualRegisterId = registerIdToBeUsed;

    /*
     * Put the pointer (storing the the chosen id) into the list of the
     * storage. Putting it at the end is like building a queue (rather than a
     * stack). Does not matter in our case, we just need to store the unordered
     * pointer.
     */
    list_add_tail(&entry->list, &storage->registerList);

    return registerIdToBeUsed;
}

void registerSendCurrentValue(const struct RepresentationConfig *config,
                              const NDLComId receiverId,
                              const RepresentationsRegisterId registerId) {

    struct RegisterValueResponse response = {{0},0,{0}};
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

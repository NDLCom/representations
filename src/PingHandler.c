#include "represupport/PingHandler.h"
#include "representations/Ping.h"
#include "representations/id.h"

void pingHandler(void *context, const struct NDLComHeader *header,
                 const void *payload,
                 const struct NDLComExternalInterface *origin) {
    (void)origin;

    struct RepresentationConfig *config =
        (struct RepresentationConfig *)context;
    struct RepresentationsPing *request = (struct RepresentationsPing *)payload;
    struct RepresentationsPing response;

    /* handle settime-request */
    if (request->mType == REPRESENTATIONS_PING_SETTIME) {
        representationSetCurrentMissionStart(config,
                                             request->mCurrentTimeCounter);
        return;
    }
    /* handle both: requests and settimes */
    if ((request->mType == REPRESENTATIONS_PING_REQUEST) ||
        (request->mType == REPRESENTATIONS_PING_SETTIME)) {

        response.mType = REPRESENTATIONS_PING_REPLY;
        response.mPaketId = request->mPaketId;
        response.mCurrentTimeCounter =
            representationGetCurrentMissionTime(config);

        representationSend(
            config, REPRESENTATIONS_REPRESENTATION_ID_RepresentationsPing,
            header->mSenderId, &response, sizeof(response));
        return;
    }
}

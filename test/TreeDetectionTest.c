#include "represupport/TreeDetection.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;

char *testSingularDevice() {
    struct TableOfTables tbl;
    memset(&tbl, 0, sizeof(tbl));

    struct RepresentationsRoutingTable pkt;
    memset(&pkt, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt));
    pkt.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF;

    struct NDLComHeader header;
    header.mSenderId = 1;
    routingTableResponseHandler(&tbl, &header, &pkt, 0);
    pkt.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF;
    routingTableResponseHandler(&tbl, &header, &pkt, 0);

    struct tree t = reconstructTree(&tbl);

    mu_assert("singular tree is valid", t.valid);

    return 0;
}

char *testYshape() {
    struct TableOfTables tbl;
    memset(&tbl, 0, sizeof(tbl));

    struct RepresentationsRoutingTable pkt_1l;
    memset(&pkt_1l, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_1l));
    pkt_1l.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF;
    pkt_1l.halfOfRoutingTable[2] = 11;
    pkt_1l.halfOfRoutingTable[3] = 11;

    struct RepresentationsRoutingTable pkt_2l;
    memset(&pkt_2l, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_2l));
    pkt_2l.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF;
    pkt_2l.halfOfRoutingTable[1] = 22;
    pkt_2l.halfOfRoutingTable[3] = 0;

    struct RepresentationsRoutingTable pkt_3l;
    memset(&pkt_3l, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_3l));
    pkt_3l.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_LOWERHALF;
    pkt_3l.halfOfRoutingTable[1] = 33;
    pkt_3l.halfOfRoutingTable[2] = 32;

    struct RepresentationsRoutingTable pkt_1u;
    memset(&pkt_1u, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_1u));
    pkt_1u.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF;

    struct RepresentationsRoutingTable pkt_2u;
    memset(&pkt_2u, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_2l));
    pkt_2u.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF;

    struct RepresentationsRoutingTable pkt_3u;
    memset(&pkt_3u, REPRESENTATIONS_ROUTINGTABLE_UNKNOWN_DESTINATION, sizeof(pkt_3l));
    pkt_3u.type = REPRESENTATIONS_ROUTINGTABLE_RESPONSE_UPPERHALF;

    struct NDLComHeader header;
    header.mDataLen = sizeof(struct RepresentationsRoutingTable);

    header.mSenderId = 1;
    routingTableResponseHandler(&tbl, &header, &pkt_1l, 0);
    routingTableResponseHandler(&tbl, &header, &pkt_1u, 0);
    header.mSenderId = 2;
    routingTableResponseHandler(&tbl, &header, &pkt_2l, 0);
    routingTableResponseHandler(&tbl, &header, &pkt_2u, 0);
    header.mSenderId = 3;
    routingTableResponseHandler(&tbl, &header, &pkt_3l, 0);
    routingTableResponseHandler(&tbl, &header, &pkt_3u, 0);

    struct tree t = reconstructTree(&tbl);

    drawTreeAsDot(&t, &printf);

    mu_assert("Y-shaped tree is valid", t.valid);

    return 0;
}

char *TreeDetectionTest() {
    mu_run_test(testSingularDevice);
    mu_run_test(testYshape);
    return 0;
}

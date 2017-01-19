#include "represupport/RegisterSupport.h"

// this file is a mess. a helpfull mess.

#include "representations/id.h"
#include "represupport/RepresentationSupport.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;

#define some_static_register_id 4
RepresentationsRegisterId registerMostRecentDynamicReg = 22;

CREATE_REGISTER_VAR(uint16_t, REGISTERNAME_TO_VARNAME(theIdent), 0)
void blaksjlakjsdh() { REGISTER_ASSIGN(theIdent, 0); }

CREATE_REGISTER_INFO(asdsad, 0, 0, 0, 0, 0, 0)

CREATE_REGISTER_FULL(uint8_t, test1, 18, REPRESENTATIONS_REGISTER_RAM,
                     some_static_register_id, "this is a test-register")

CREATE_DYNAMIC_REGISTER(uint16_t, test2, 18, REPRESENTATIONS_REGISTER_RAM,
                        "this is a test-register")
CREATE_DYNAMIC_REGISTER_SHORT(float, test9)

// this is testing on how to directly write to a register value
char *assignValueToVarname() {
    REGISTERNAME_TO_VARNAME(test2) = 11;
    mu_assert("setting to 11", REGISTERNAME_TO_VARNAME(test2) == 11);

    REGISTER_ASSIGN(test2, 12);
    mu_assert("setting to 12", REGISTERNAME_TO_VARNAME(test2) == 12);

    return 0;
}

CREATE_DYNAMIC_REGISTER_SHORT(uint8_t, test5)

/** test the callbacks: */
static uint8_t writeCheck = 0;
static uint8_t readCheck = 0;
void testWriteCallback(const RepresentationsRegisterValue *value,
                       void *variable, void *context) {
    defaultWriteCallback(value, variable, context);
    writeCheck = 1;
}
void testReadCallback(RepresentationsRegisterValue *value, const void *variable,
                      void *context) {
    defaultReadCallback(value, variable, context);
    readCheck = 1;
}

/* REGISTER_READ_CB(test5) { preCheck = 1; } */
/* REGISTER_WRITE_CB(test1) { postCheck = 1; } */

// this is more complicated here
char *callbacksAreCalled() {
    struct NDLComBridge bridge;
    ndlcomBridgeInit(&bridge);
    struct NDLComNode nodeA;
    struct NDLComNode nodeB;
    ndlcomNodeInit(&nodeA, 1);
    ndlcomNodeInit(&nodeB, 2);
    ndlcomNodeRegister(&nodeA, &bridge);
    ndlcomNodeRegister(&nodeB, &bridge);
    struct RepresentationConfig configA;
    struct RepresentationConfig configB;
    representationConfigInitDefault(&configA, some_static_register_id + 10);
    representationConfigInitDefault(&configB, some_static_register_id + 10);
    representationConfigRegister(&configA, &nodeA);
    representationConfigRegister(&configB, &nodeB);
    REGISTERNAME_TO_INFONAME(test1).writeCallback = &testWriteCallback;
    REGISTERNAME_TO_INFONAME(test5).readCallback = &testReadCallback;
    // both registers are added to the first node
    RepresentationsRegisterId registerId1 =
        registerStorageAdd(&configA.storage, &REGISTERNAME_TO_INFONAME(test1));
    RepresentationsRegisterId registerId5 =
        registerStorageAdd(&configA.storage, &REGISTERNAME_TO_INFONAME(test5));

    // then we send packets via the second node:
    struct RegisterValueQuery query;
    query.mRegisterId = registerId5;
    representationSend(&configB,
                       REPRESENTATIONS_REPRESENTATION_ID_RegisterValueQuery, 1,
                       &query, sizeof(query));
    mu_assert("read-callback was not called", readCheck == 1);

    struct RegisterValueWrite write;
    write.mRegisterId = registerId1;
    write.mValue.as.uint8 = 99;
    representationSend(&configB,
                       REPRESENTATIONS_REPRESENTATION_ID_RegisterValueWrite, 1,
                       &write, sizeof(write));
    mu_assert("write-callback was called", writeCheck == 1);
    mu_assert("value got written", regVar_test1 == 99);

    return 0;
}

char *copyRegInfoToPointer() {
    CREATE_DYNAMIC_REGISTER_SHORT(float, a);
    REGISTERNAME_TO_VARNAME(a) = 4.f;
    float a_copy = 5.f;
    registerConvertPointerToInfo(&a_copy, &REGISTERNAME_TO_INFONAME(a));
    mu_assert("copies not the same", a_copy == regVar_a);

    CREATE_DYNAMIC_REGISTER_SHORT(int64_t, b);
    REGISTERNAME_TO_VARNAME(b) = -1;
    int64_t b_copy = 5;
    registerConvertInfoToPointer(&REGISTERNAME_TO_INFONAME(b), &b_copy);
    mu_assert("copies are really not the same",
              b_copy == REGISTERNAME_TO_VARNAME(b));

    mu_assert("type is stored correctly",
              REGISTERNAME_TO_INFONAME(a).props->type ==
                  REPRESENTATIONS_REGISTER_SINGLEFLOAT);
    mu_assert("type is stored correctly",
              REGISTERNAME_TO_INFONAME(b).props->type ==
                  REPRESENTATIONS_REGISTER_INT64);

    return 0;
}

char *copyPointerToRegInfo() {
    CREATE_DYNAMIC_REGISTER_SHORT(float, a);

    REGISTERNAME_TO_VARNAME(a) = 4.f;
    float a_copy = 5.f;
    registerConvertPointerToInfo(&a_copy, &REGISTERNAME_TO_INFONAME(a));
    mu_assert("values not the same", a_copy == regVar_a);

    CREATE_DYNAMIC_REGISTER_SHORT(int64_t, b);

    REGISTERNAME_TO_VARNAME(b) = -1;
    int64_t b_copy = 5;
    registerConvertPointerToInfo(&b_copy, &REGISTERNAME_TO_INFONAME(b));
    mu_assert("copyies really not the same", b_copy == regVar_b);

    return 0;
}

char *testStorage() {
    CREATE_DYNAMIC_REGISTER_SHORT(uint8_t, test4);

    REGISTERNAME_TO_VARNAME(test4) = 5;
    REGISTERNAME_TO_VARNAME(test5) = 2;

    CREATE_DYNAMIC_REGISTER(int32_t, test6, 0, REPRESENTATIONS_REGISTER_RAM,
                            "bla");

    struct RegisterStorage storage;
    registerStorageInit(&storage, registerMostRecentDynamicReg);
    mu_assert("list initialized and empty",
              (storage.registerList.next == &storage.registerList) &&
                  (storage.registerList.prev == &storage.registerList));

    registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test4));
    registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test5));
    RepresentationsRegisterId id =
        registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test6));
    registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test1));

    mu_assert("dynamic register count",
              storage.mostRecentDynamicRegisterId == 25);

    struct RegisterInformation *info = registerInfoForId(&storage, id);

    mu_assert("register lookup in database", info != NULL);
    mu_assert("register id is dynamic",
              info->props->intendedRegisterId ==
                  REPRESENTATIONS_REGISTER_DYNAMIC_ID);
    mu_assert("register actual register id is stored",
              info->actualRegisterId == id);
    mu_assert("register type is not as expected",
              info->props->type == REPRESENTATIONS_REGISTER_INT32);
    mu_assert("register desc is not as expected",
              strcmp(info->props->description, "bla") == 0);

    return 0;
}

char *RegisterSupportTest() {
    mu_run_test(assignValueToVarname);
    mu_run_test(copyRegInfoToPointer);
    mu_run_test(callbacksAreCalled);
    mu_run_test(copyPointerToRegInfo);
    mu_run_test(testStorage);
    return 0;
}

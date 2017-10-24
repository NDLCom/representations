#include "represupport/RegisterSupport.h"

// this file is a mess. a helpfull mess.

#include "representations/id.h"
#include "represupport/RepresentationSupport.h"

#include "ndlcom/Node.h"

#include <stdio.h>
#include <string.h>

#include "minunit.h"
int tests_run;

#define some_dynamic_register_id 4
RepresentationsRegisterId registerMostRecentDynamicReg = 22;

CREATE_REGISTER_VAR(uint16_t, REGISTERNAME_TO_VARNAME(theIdent), 0)
void blaksjlakjsdh() { REGISTER_ASSIGN(theIdent, 0); }

CREATE_STATIC_REGISTER_WITH_VAR(uint8_t, test1, 18, some_dynamic_register_id)

CREATE_DYNAMIC_REGISTER_WITH_VAR(uint16_t, test2, 18, "this is a test-register")

// this is testing on how to directly write to a register value
char *assignValueToVarname() {
    REGISTERNAME_TO_VARNAME(test2) = 11;
    mu_assert("setting to 11", REGISTERNAME_TO_VARNAME(test2) == 11);

    REGISTER_ASSIGN(test2, 12);
    mu_assert("setting to 12", REGISTERNAME_TO_VARNAME(test2) == 12);

    mu_assert("random additional test to prevent -Wunused-variable",
              regInfo_test2.props->type == REPRESENTATIONS_REGISTER_UINT16);

    return 0;
}

CREATE_DYNAMIC_REGISTER_WITH_VAR(uint8_t, test5, 1, "bla")

/** test the callbacks: */
static uint8_t writeCheck = 0;
static uint8_t readCheck = 0;
void testWriteCallback(struct RegisterInformation *info,
                       const RepresentationsRegisterValue *toBeWrittenFrom) {
    registerDefaultValueWriteCallback(info, toBeWrittenFrom);
    writeCheck = 1;
}
void testReadCallback(const struct RegisterInformation *info,
                      RepresentationsRegisterValue *toBeReadInfo) {
    registerDefaultValueReadCallback(info, toBeReadInfo);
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
    representationConfigInitDefault(&configA, some_dynamic_register_id + 10);
    representationConfigInitDefault(&configB, some_dynamic_register_id + 10);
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

// this is the case from the microDMSBoard, which did get fixed twice...
void initRegistersWithStaticStorageInFunction(struct RegisterStorage* storage) {
    static uint8_t aVar = 1;
    CREATE_DYNAMIC_REGISTER_FULL(uint8_t, test1, &aVar, NULL, NULL, "some string");
    CREATE_STATIC_REGISTER_WITH_VAR(double, test2, 2017.1024, 5)
    CREATE_DYNAMIC_REGISTER_SHORT(uint8_t, test3);

    registerStorageAdd(storage, &REGISTERNAME_TO_INFONAME(test1));
    registerStorageAdd(storage, &REGISTERNAME_TO_INFONAME(test2));
    registerStorageAdd(storage, &REGISTERNAME_TO_INFONAME(test3));
}

char *addMultipleDynamicRegisters() {

    struct RegisterStorage storage;
    registerStorageInit(&storage, 100);
    initRegistersWithStaticStorageInFunction(&storage);

    static uint8_t bVar = 1;
    CREATE_STATIC_REGISTER(uint8_t, test4, &bVar, 88);

    mu_assert("added registers with static storage in another function",
              *(double*)(registerInfoForId(&storage, 5)->address) == 2017.1024);

    mu_assert("adding static registers after dynamics",
              registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test4)) ==
                  88);
    mu_assert("adding multiple static registers is prohited",
              registerStorageAdd(&storage, &REGISTERNAME_TO_INFONAME(test4)) ==
                  REPRESENTATIONS_REGISTER_INVALID_ID);

    return 0;
}

char *testStorage() {
    CREATE_DYNAMIC_REGISTER_SHORT(uint8_t, test4);

    REGISTERNAME_TO_VARNAME(test4) = 5;
    REGISTERNAME_TO_VARNAME(test5) = 2;

    CREATE_DYNAMIC_REGISTER_WITH_VAR(int32_t, test6, 0, "bla");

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
    mu_run_test(addMultipleDynamicRegisters);
    mu_run_test(testStorage);
    return 0;
}

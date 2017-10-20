#include "represupport/RegisterTypes.h"

#include <string.h>

void registerWriteToUnionFromVoid(RepresentationsRegisterValue *to,
                                  const void *from) {
#if 0
    memcpy(&to->as, from, registerTypeToSize(to->type));
    return;
#endif
    switch (to->type) {
    case REPRESENTATIONS_REGISTER_UINT8: {
        to->as.uint8 = *(uint8_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT8: {
        to->as.int8 = *(int8_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT16: {
        to->as.uint16 = *(uint16_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT16: {
        to->as.int16 = *(int16_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT32: {
        to->as.uint32 = *(uint32_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT32: {
        to->as.int32 = *(int32_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT64: {
        to->as.uint64 = *(uint64_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT64: {
        to->as.int64 = *(int64_t *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_SINGLEFLOAT: {
        to->as.singleFloat = *(float *)from;
        return;
    }
    case REPRESENTATIONS_REGISTER_DOUBLEFLOAT: {
        to->as.doubleFloat = *(double *)from;
        return;
    }
    default: {
        to->type = REPRESENTATIONS_REGISTER_ERROR;
        return;
    }
    }
}

int registerCompareValueOfUnions(const RepresentationsRegisterValue *left,
                                 const RepresentationsRegisterValue *right) {
    if (left->type != right->type)
        return -10000;
    return memcmp(left, right, registerTypeToSize(left->type));
}

/**
 * setting a typed value on a void-pointer from the "union
 * RepresentationsRegisterValue"
 */
void registerWriteToVoidFromUnion(void *to,
                                  const RepresentationsRegisterValue *from) {
#if 0
    memcpy(to, &from->as, registerTypeToSize(from->type));
    return;
#endif
    switch (from->type) {
    case REPRESENTATIONS_REGISTER_UINT8: {
        *(uint8_t *)to = from->as.uint8;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT8: {
        *(int8_t *)to = from->as.int8;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT16: {
        *(uint16_t *)to = from->as.uint16;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT16: {
        *(int16_t *)to = from->as.int16;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT32: {
        *(uint32_t *)to = from->as.uint32;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT32: {
        *(int32_t *)to = from->as.int32;
        return;
    }
    case REPRESENTATIONS_REGISTER_UINT64: {
        *(uint64_t *)to = from->as.uint64;
        return;
    }
    case REPRESENTATIONS_REGISTER_INT64: {
        *(int64_t *)to = from->as.int64;
        return;
    }
    case REPRESENTATIONS_REGISTER_SINGLEFLOAT: {
        *(float *)to = from->as.singleFloat;
        return;
    }
    case REPRESENTATIONS_REGISTER_DOUBLEFLOAT: {
        *(double *)to = from->as.doubleFloat;
        return;
    }
    default:
        return;
    }
}

size_t registerTypeToSize(enum RepresentationsRegisterType type) {
    switch (type) {
    case REPRESENTATIONS_REGISTER_UINT8:
    case REPRESENTATIONS_REGISTER_INT8:
        return 1;
    case REPRESENTATIONS_REGISTER_UINT16:
    case REPRESENTATIONS_REGISTER_INT16:
        return 2;
    case REPRESENTATIONS_REGISTER_UINT32:
    case REPRESENTATIONS_REGISTER_INT32:
    case REPRESENTATIONS_REGISTER_SINGLEFLOAT:
        return 4;
    case REPRESENTATIONS_REGISTER_UINT64:
    case REPRESENTATIONS_REGISTER_INT64:
    case REPRESENTATIONS_REGISTER_DOUBLEFLOAT:
        return 8;
    default:
        return 0;
    }
}

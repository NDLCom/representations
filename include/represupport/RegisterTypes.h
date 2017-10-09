#ifndef REGISTERTYPES_H
#define REGISTERTYPES_H

#include "representations/Register.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/**
 * @brief Write to typed value from a void pointer
 *
 * Will transfer the amount of bytes corresponding to the type
 * stored in "to->type" to the union of "to->as".
 *
 * Be very sure to have the "to->type" initialized to the correct type "from"
 * is pointing to!
 *
 * @param to Initialized datastructure to hold the data in a union
 * @param from Memory region where data can be found
 */
void registerWriteToUnionFromVoid(RepresentationsRegisterValue *to,
                                  const void *from);

/**
 * @brief
 *
 * @param to Memory region to transfer data to
 * @param from Initialized, data will be copied from according to size of type
 */
void registerWriteToVoidFromUnion(void *to,
                                  const RepresentationsRegisterValue *from);

/**
 * TODO: documentation is missing
 *
 * uses memcmp() on memory of union
 */
int registerCompareValueOfUnions(const RepresentationsRegisterValue *left,
                                 const RepresentationsRegisterValue *right);

/**
 * @brief convert registerType to "size in bytes"
 *
 * @param type Type in question
 * @return the size of the coded type in bytes, 0 on error
 */
size_t registerTypeToSize(enum RepresentationsRegisterType type);

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif /*REGISTERTYPES_H*/

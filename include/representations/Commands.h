/**
 * @file lib/representations/include/representations/commands.h
 * @brief Define structs for commands without data.
 */

#ifndef REPRESENTATIONS_COMMANDS_H
#define REPRESENTATIONS_COMMANDS_H

#include "Representation.h"

struct RESET {  struct Representation mBase; } __attribute__((packed));
struct STOP {  struct Representation mBase; } __attribute__((packed));
struct RESUME {  struct Representation mBase; } __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RESET : public ::RESET {} __attribute__((packed));
    struct STOP : public ::STOP {} __attribute__((packed));
    struct RESUME : public ::RESUME {} __attribute__((packed));
}; //of namespace
#endif

#endif

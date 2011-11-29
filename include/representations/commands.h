/**
 * @file lib/representations/include/representations/commands.h
 * @brief Define structs for commands without data.
 */

#ifndef REPRESENTATIONS_COMMANDS_H
#define REPRESENTATIONS_COMMANDS_H

#include "representation.h"

struct RESET {  struct Representation mBase; } __attribute__((packed));
struct STOP {  struct Representation mBase; } __attribute__((packed));
struct RESUME {  struct Representation mBase; } __attribute__((packed));
struct SensorArray_Cmd {  struct Representation mBase; } __attribute__((packed));
struct DMSBoard_Command {  struct Representation mBase; } __attribute__((packed));

#endif

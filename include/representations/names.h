#ifndef REPRESENTATIONS_NAMES_H
#define REPRESENTATIONS_NAMES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * search for the id of the represenation by the (class-)name.
 */
uint8_t representationsNamesGetId(const char* name);

/**
 * get c-string of the (class-)name of a representation by it's id.
 */
const char* representationsNamesGetName(uint8_t id);

#ifdef __cplusplus
}; //of extern "C"
#endif

#ifdef __cplusplus
namespace Representations
{
    class Names
    {
    public:
        static uint8_t getId(const char* name)
        {
            return representationsNamesGetId(name);
        }

        static const char* getName(uint8_t id)
        {
            return representationsNamesGetName(id);
        }
    };
}; //of namespace

#endif //of __cplusplus


#endif

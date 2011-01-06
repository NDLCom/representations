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
uint8_t representationsNamesGetRepresentationId(const char* name);

/**
 * search for the id(=address) of the device by the name.
 */
uint8_t representationsNamesGetDeviceId(const char* name);

/**
 * get c-string of the (class-)name of a representation by it's id.
 */
const char* representationsNamesGetRepresentationName(uint8_t id);

/**
 * get c-string of the device-name by it's id.
 */
const char* representationsNamesGetDeviceName(uint8_t id);

#ifdef __cplusplus
}; //of extern "C"
#endif

#ifdef __cplusplus
namespace Representations
{
    class Names
    {
    public:
        static uint8_t getRepresentationId(const char* name)
        {
            return representationsNamesGetRepresentationId(name);
        }

        static uint8_t getDeviceId(const char* name)
        {
            return representationsNamesGetDeviceId(name);
        }

        static const char* getRepresentationName(uint8_t id)
        {
            return representationsNamesGetRepresentationName(id);
        }

        static const char* getDeviceName(uint8_t id)
        {
            return representationsNamesGetDeviceName(id);
        }
    };
}; //of namespace

#endif //of __cplusplus


#endif

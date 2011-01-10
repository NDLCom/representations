#include "representations/names.h"
#include <assert.h>
#include <string.h>

struct RepresentationsNamesEntry {
    uint8_t id;
    const char* name;
};

static const struct RepresentationsNamesEntry representations[] =
{
    {-1, "###ERROR###"},

    //add your class name here (and increment id):
    {0, "Timestamp"},
    {1, "AccelerometerData"},
    {2, "AccelerometerConfig"},
    {3, "SensorArray"},
    {4, "JointAngles"},
    {5, "DebugMessage"},
    {6, "ThermometerDS18B20"},

    //end-of-list
    {-1,0},
};


static const struct RepresentationsNamesEntry devices[] =
{
    {0x00, "###ERROR###"},
    {0xfe, "BROADCAST"},
    {0xff, "###INVALID###"},

    //add your class name here (and increment id):
    {0x01, "PC"},
    {0x02, "SensorCrumb"},

    //end-of-list
    {0x00,0},
};


static inline const char* representationsNamesGetName(uint8_t id,
                                                      const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (i->id == id)
        {
            return i->name;
        }
        ++i;
    }
    return 0;
}


static uint8_t representationsNamesGetId(const char* name, const struct RepresentationsNamesEntry* i)
{
    while(i->name)
    {
        if (strcmp(name, i->name) == 0)
        {
            return i->id;
        }
        ++i;
    }
    #ifndef __AVR__
    assert(! "could not find requested id");
    #endif
    return -1;
}


const char* representationsNamesGetDeviceName(uint8_t id)
{
    return representationsNamesGetName(id, devices);
}

const char* representationsNamesGetRepresentationName(uint8_t id)
{
    return representationsNamesGetName(id, representations);
}

uint8_t representationsNamesGetDeviceId(const char* name)
{
    return representationsNamesGetId(name, devices);
}

uint8_t representationsNamesGetRepresentationId(const char* name)
{
    return representationsNamesGetId(name, representations);
}

#include "representations/names.h"
#include <assert.h>

struct RepresentationsNamesEntry {
    uint8_t id;
    const char* name;
};

static const struct RepresentationsNamesEntry sNames[] =
{
    {-1, "###ERROR###"},

    //add your class name here (and increment id):
    {0, "Timestamp"},
    {1, "AccelerometerData"},
    {2, "AccelerometerConfig"},
    {2, "AccelerometerCommand"},
    {3, "SensorArray"},
    {4, "JointAngles"},
    {5, "DebugMessage"},

    //end-of-list
    {-1,0},
};

const char* representationsNamesGetName(uint8_t id)
{
    const struct RepresentationsNamesEntry* i = sNames;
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


uint8_t representationsNamesGetId(const char* name)
{
    const struct RepresentationsNamesEntry* i = sNames;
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

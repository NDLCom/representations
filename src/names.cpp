#include "representations/names.h"

#include <cstring>
#include <cassert>

using namespace Representations;

const struct Names::Entry Names::sNames[] =
{
    {-1, "###ERROR###"},

    //add your class name here (and increment id):
    {0, "Timestamp"},

    //end-of-list
    {-1,0},
};


const char* Names::getName(int id)
{
    const struct Entry* i = sNames;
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


int Names::getId(const char* name)
{
    const struct Entry* i = sNames;
    while(i->name)
    {
        if (strcmp(name, i->name) == 0)
        {
            return i->id;
        }
        ++i;
    }
    assert(! "could not find requested id");
    return -1;
}

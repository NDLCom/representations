/**
 * @file src/export-dox-names.c
 *
 * prints two tables in doxygen-format which contain all devicenames and the4dd
 * respective id, aswell as all representation names, theirs id and their size.
 *
 * @author Martin Zenzes
 * @date 2011-09-15
 */
#include "representations/names.h"
#include "representations/representation.h"
#include <stdio.h>
#include <unistd.h>

void outputRepreseList(const char* title, const char* prefix, const char*(queryFkt)(uint8_t), int(sizeFkt)(uint8_t))
{
    uint8_t id;
    printf("<table>\n");
    printf("<tr><th>%s</th><th>%s (hex)</th><th>%s (int)</th><th>size (bytes)</th></tr>\n",title,prefix,prefix,prefix);
    for (id = 1; id < 255; ++id)
    {
        const char* name;
        if (name = queryFkt(id))
        {
            printf("<tr><td>%s</td><td>%i</td><td>0x%x</td><td>%i</td></tr>\n",name,id,id,sizeFkt(id));
        }
    }
    printf("</table>\n");
}
void outputDeviceList(const char* title, const char* prefix, const char*(queryFkt)(uint8_t))
{
    uint8_t id;
    printf("<table>\n");
    printf("<tr><th>%s</th><th>%s (hex)</th><th>%s (int)</th></tr>\n",title,prefix,prefix);
    for (id = 1; id < 255; ++id)
    {
        const char* name;
        if (name = queryFkt(id))
        {
            printf("<tr><td>%s</td><td>%i</td><td>0x%x</td></tr>\n",name,id,id);
        }
    }
    printf("</table>\n");
}

int main(int argc, char* argv[])
{
    /* reading current filename, only works on unix. see https://www.linuxquestions.org/questions/programming-9/how-to-get-absolute-path-of-current-executing-c-c-prog-371488/ */
    char myFilename[512];
    ssize_t len = readlink("/proc/self/exe",myFilename, 512);
    myFilename[len] = 0;

    printf("/**\n");
    printf("@addtogroup group_NDLCom\n");
    printf("@{\n");
    printf("@defgroup representations_names RepresentationNames\n");
    printf("@{\n");
    printf("@section auto Representation\n");
    printf("This is a automatically generated file, containing all known Representations.\nCreated by %s\n",myFilename);
    printf("@subsection device Device Names\n");
    outputDeviceList("DeviceName",
                    "DeviceId",
                    representationsNamesGetDeviceName);
    printf("@subsection representatio Representation Names\n");
    outputRepreseList("RepresentationName",
                    "RepresentationId",
                    representationsNamesGetRepresentationName,
                    representationsGetSize);
    printf("@}\n");
    printf("@}\n");
    printf("*/\n");
    return 0;
}

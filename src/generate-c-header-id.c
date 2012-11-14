#include "representations/names.h"
#include <stdio.h>
#include <unistd.h> /* for stderr */

void outputDefineRepresentationId()
{
    /* generate function */
    int id;
    for (id = 1; id < 256; ++id)
    {
        const char* name;
        if (name = representationsNamesGetRepresentationName(id))
        {
            printf("#define %s%s 0x%02x\n",
                   "REPRESENTATIONS_REPRESENTATION_ID_", name, id);
        }
    }
}

void outputCppClassWithEnums()
{
    printf("\n\n#ifdef __cplusplus\n"
           "namespace representations\n"
           "{\n"
           "    class Id\n"
           "    {\n"
           "    public:\n"
           "        enum {\n");
    int id;
    for (id = 1; id < 256; ++id)
    {
        const char* name;
        if (name = representationsNamesGetRepresentationName(id))
        {
            printf("            %s = %d,\n", name, id);
        }
    }
    printf("        };\n"
           "    };\n"
           "} //of namespace\n"
           "#endif\n\n\n");
}

int main(int argc, char* argv[])
{
    printf("#ifndef REPRESENTATIONS_ID_H\n"
           "#define REPRESENTATIONS_ID_H\n"
           "\n"
           "/* GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST! */\n"
           "/* Add your device- or representation-name to names.c instead. */\n"
           "\n"
           );
    outputDefineRepresentationId();

    //generate output for c++ to allow "representations::Id::ControlGUI"
    outputCppClassWithEnums();

    printf("\n"
           "#endif\n");
    return 0;
}

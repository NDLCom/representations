#include "representations/names.h"
#include <stdio.h>
#include <unistd.h> /* for stderr */

void outputIncludes(const char** filenames, int num)
{
    int i;
    for(i = 0; i < num; ++i)
    {
        printf("#include \"%s\"\n", filenames[i]);
    };
}

void outputFunctionRepresentationsGetSize(const char*(queryFkt)(RepresentationId))
{
    /* generate function */
    RepresentationId id;
    printf("\n"
           "int representationsGetSize(const RepresentationId id)\n"
	   "{\n"
	   "    switch(id)\n"
	   "    {\n");
    /* special commands without structs */
    for (id = 1; id < 4; ++id)
    {
        printf("    case 0x%02x:\n"
               "        return sizeof(struct Representation);\n", id);
    }
    /* structs */
    for (id = 4; id < 255; ++id)
    {
        const char* name;
        if ((name = queryFkt(id)))
        {
            printf("    case 0x%02x:\n"
		   "        return sizeof(struct %s);\n",
		   id, name);
        }
    }

    printf("    default:\n"
	   "        return -1;\n"
	   "    };\n"
	   "}\n\n");
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s header-file <header-file, ...>\n", argv[0]);
        return 1;
    }

    printf("/* GENERATED FILE. DO NOT MODIFY, CHANGES WILL BE LOST! */\n");
    outputIncludes((const char**)argv + 1, argc - 1);
    outputFunctionRepresentationsGetSize(representationsNamesGetRepresentationName);
    return 0;
}

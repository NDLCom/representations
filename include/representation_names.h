#ifndef REPRESENTATIONS_REPRESENTATION_H
#define REPRESENTATIONS_REPRESENTATION_H


namespace Representations
{

    class RepresentationNames
    {
    public:
        /**
         * search for the id of the represenation by the (class-)name.
         */
        static int getId(const char* name);

        /**
         * get c-string of the (class-)name of a representation by it's id.
         */
        static const char* getName(int id);

    private:
        struct Entry {int id; const char* name; Entry* next; };
        static const struct Entry sNames[];

        /**
         * Constructor is not implemented. Only the static members and functions
         * are used.
         */
        RepresentationNames();

    };

}; //of namespace

#endif

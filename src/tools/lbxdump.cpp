#include <iostream>
#include <print>

#include "lbxcontainer.h"
#include "utilities.h"

using std::cout;
using std::format;
using std::print;
using std::println;

int main(int argc, char *argv[])
{
    print("\npkMOO LBX Archive Dump v0.1\n");
    if (argc < 2)
    {
        print("\nIncorrect Number of arguments passed: {}\n", argc - 1);
        print("\nUsage: {} SOURCE [DEST] \n\n", getFileName(argv[0]));
        print("\t SOURCE - source LBX Archive\n");
        print("\t DEST   - destination file (redirect to stdout if omitted)\n");
        println();
        return 1;
    }
    try
    {
        LBXcontainer myLBX(argv[1]);
        std::ostream *outstream;
        if (argv[2])
        {
            outstream = new std::ofstream(argv[2]);
            if (!((std::ofstream *)outstream)->is_open())
                outstream = &cout;
        }
        else
        {
            outstream = &cout;
        }
        myLBX.LogArchiveInfo(*outstream);
        myLBX.DumpAllFiles();
    }
    catch (LBXException &e)
    {
        cout << e.fullDescription();
        return (-e.getID());
    }
    catch (std::exception &e)
    {
        cout << "Application terminated abnormally!\n";
        cout << e.what();
        return (-0xDEADDEAD);
    }
    return 0;
}

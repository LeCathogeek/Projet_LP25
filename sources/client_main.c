#include "client.h"
#include "transfer.h"
#include "network.h"


int main(int argc, char **argv)
{
    struct options options;
    int result = parse_options(argc, argv, &options);
    if (result > 0) {
        return 0;
    }
    if (result < 0) {
        print_usage(argv[0]);
        return 1;
    }
    return 0;
}

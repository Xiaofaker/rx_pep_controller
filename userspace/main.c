#include "ebpf_loader.h"
#include <unistd.h>

int main()
{
    ebpf_load_all();
    while (1) {
        /* pull stats → estimate bw → compute ctrl → sync */
        usleep(20000);
    }
    return 0;
}

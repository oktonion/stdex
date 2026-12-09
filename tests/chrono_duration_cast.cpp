#include "../stdex/include/core.h"
#include "../stdex/include/chrono.hpp"

int main(void)
{
    using namespace stdex;
    using namespace stdex::chrono;

    // duration_cast
    {
        minutes mn1(6000);
        hours hr1 = duration_cast<hours>(mn1);
        hr1 = hr1;
    } 
    {
        milliseconds ms1(1694424);
        minutes mn1 = duration_cast<minutes>(ms1);
        mn1 = mn1;
    }
    return 0;
}

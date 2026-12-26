#include <assert.h>
#include "../src/weather_cycle.h"
int main(void) {
    jl_cycle c = {0};
    for (unsigned seed=0; seed<100; ++seed) {
        assert(!jl_weather_tick(&c,0,0,0,seed));
        assert(jl_weather_tick(&c,1,0,0,seed)==1);
        for(unsigned i=0;i<170;i++){
            unsigned n=c.remaining;
            assert(n>=600 && n<=900);
            assert(!jl_weather_tick(&c,1,1,3600,seed));
            assert(c.remaining==n);
            assert(jl_weather_tick(&c,1,0,n-1,seed)==1+i%17);
            assert(jl_weather_tick(&c,1,0,1,seed)==1+(i+1)%17);
        }
        assert(jl_weather_tick(&c,1,0,1800,seed)==3);
    }
}

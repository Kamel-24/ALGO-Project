#ifndef benchmark_H
#define benchmark_H
#include <chrono>
 
template <typename Func>
long long benchmark(Func algorithm){

auto start = chrono::high_resolution_clock::now();

algorithm();

auto end = chrono::high_resolution_clock::now();

auto duration = chrono::duration_cast<chrono::microseconds>(
    end - start
).count();

return duration;

}

#endif
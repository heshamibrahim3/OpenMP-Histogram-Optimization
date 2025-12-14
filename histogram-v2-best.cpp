#include <vector>
#include <iostream>
#include <chrono>
#include <random>
#include <omp.h>

struct generator {
private:
    int bins;

public:
    generator(const int& max) : bins(max) { }
    int operator()(int n) {
        int num_factors = 0;
        // Start with 2 and increment by 1 to check each number
        for (int p = 2; p <= n; ++p) {
            // While i divides n, print i and divide n
            while (n % p == 0) {
                n = n / p;
                num_factors++;
            }
        }
        return (num_factors < bins - 1) ? num_factors : bins - 1;
    }
};

struct histogram {
    int bins, *data;

    histogram(int count) : bins(count) {
        data = (int*) malloc(sizeof(int) * count);
        for (int b = 0; b < count; b++) {
            data[b] = 0;
        }
    }

    ~histogram() {free(data); }

    void populate(int sample_size) {
        // BEST EFFORT STRATEGY:
        // 1. Dynamic Scheduling: Fixes Load Imbalance (Primes take different times to calculate)
        // 2. Privatization: Removes atomic locks (Memory contention)

        #pragma omp parallel default(none) shared(sample_size, data, bins)
        {
            // Thread-private generator
            generator number_generator(bins);
            
            // Thread-private histogram (Privatization)
            std::vector<int> local_data(bins, 0);

            // SCHEDULE(DYNAMIC): The key fix for Load Imbalance
            // We use a chunk size of 10 to keep all threads busy until the end.
            #pragma omp for schedule(dynamic, 10)
            for (int i = 2; i < sample_size; i++) {
                int number_of_primes = number_generator(i);
                local_data[number_of_primes]++;
            }

            // Merge local results to global (One time per thread)
            #pragma omp critical
            {
                for(int b = 0; b < bins; b++) {
                    data[b] += local_data[b];
                }
            }
        }
    }

    void print() {
        int total = 0;
        for (int b = 0; b < bins; ++b) {
            total += data[b];
            std::cout << b << ":" << data[b] << std::endl;
        }
        std::cout << "total: " << total << std::endl;
    }
};

int main(int argc, char **argv)
{
    int num_bins = 10;
    int sample_ceiling = 50000;
    
    std::cout << "Bins: " << num_bins << ", sample ceiling: " << sample_ceiling  << std::endl;

    histogram h(num_bins);

    auto t1 = std::chrono::high_resolution_clock::now();

    h.populate(sample_ceiling);

    auto t2 = std::chrono::high_resolution_clock::now();

    h.print();

    std::cout << "\ntime elapsed: " << std::chrono::duration<double>(t2 - t1).count() << " seconds." << std::endl;
}

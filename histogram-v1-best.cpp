#include <vector>
#include <iostream>
#include <chrono>
#include <random>
#include <omp.h>

using namespace std;

struct generator {
private:
	std::minstd_rand engine; 
	std::uniform_int_distribution<int> dist;

public:
	// generator constructor
	generator(const int& max) : dist(0, max-1) { }
	int operator()() {
		return dist(engine);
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

	~histogram() { free(data); }

	void populate(int sample_size) {
		// Start parallel region
		#pragma omp parallel default(none) shared(sample_size, data, bins)
		{
			// 1. Thread-Private Setup
			generator number_generator(bins);
			
			// Create a LOCAL histogram (vector) for this thread, initialized to 0.
			std::vector<int> local_data(bins, 0);

			// 2. Parallel Loop
			// Threads fill their local buckets (FAST, no locks!)
			#pragma omp for nowait
			for (int i = 0; i < sample_size; i++) {
				int random_number = number_generator();
				local_data[random_number]++;
			}

			// 3. Reduction (Merge Local to Global)
			// Only happens ONCE per thread.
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
		for (int b = 0; b < bins; b++) {
			std::cout << b << ": " << data[b] << std::endl;
			total += data[b];
		}
		std::cout << "total: " << total << std::endl;
	}
};

int main(int argc, char **argv)
{
	int num_bins = 10;
	int sample_count = 30000000;

	std::cout << "Bins: " << num_bins << ", sample size: " << sample_count << std::endl;
	
	histogram h(num_bins);

	auto t1 = chrono::high_resolution_clock::now();

	h.populate(sample_count);

	auto t2 = chrono::high_resolution_clock::now();

	h.print();
	std::cout << "\ntime elapsed: " << chrono::duration<double>(t2 - t1).count() << " seconds." << std::endl;
}

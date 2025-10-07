#define __BAKABENCH_VERSION__ "1.0.0"

/* BakaBench - The simplest, most straightforward, and "Baka"(foolest) benchmark program in the world.
 * Version 0.1p
 * Copyright (C) 2024 TlFoxHuman (a.k.a TranslucentFoxHuman,半透明狐人間,半狐)
 *
 * This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <iostream>
#include <chrono>
#include <thread>
#include <vector>

bool running = true;
int sclock = -1;
unsigned long long score_all = 0;
unsigned long long score_single = 0;

void print_help(void) {
	std::cout << "BakaBench - The simplest, most straightforward, and \"Baka\"(foolest) benchmark program in the world.\n"
				 "\n"
				 "Usage example:\n"
				 "bakabench -d 10\n"
				 "\n"
				 "Options:\n"
				 "-a             Do not run the singlecore mode A benchmark.\n"
				 "-b             Do not run the singlecore mode B benchmark.\n"
				 "-m             Do not run the multicore benchmark.\n"
				 "-d <SECOND>    Specify benchmark duration in second. (default: 10)\n"
				 "-t <THREADS>   Specify number of threads.(default: actual number of CPU threads.)\n"
				 "-s <MODE>      Stress test mode. Specifying 0 for MODE runs in singlecore mode, 1 runs multicore mode.\n"
				 "-h, --help     Print this help.\n"
				 "-v, --version  Print version information\n" << std::endl;
}
void print_ver(void) {
	std::cout << "BakaBench - The simplest, most straightforward, and \"Baka\"(foolest) benchmark program in the world.\n"
				 "Version " << __BAKABENCH_VERSION__ << "\n"
				 "Copyright (C) 2024 TlFoxHuman (a.k.a TranslucentFoxHuman,半透明狐人間,半狐)\n"
				 "\n"
				 "This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.\n"
				 "\n"
				 "This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.\n"
				 "\n"
				 "You should have received a copy of the GNU General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>." << std::endl;

}

void __attribute__((optimize("O0"))) benchmark(int threadid) {
	unsigned long long score = 0;
	// This method ins mainly designed for multi-core systems that supports C++ 11. 
	while (running == true) {
		score++;
	}
	
	while (true) {
		if (sclock == threadid-1) {
			score_all = score_all + score;
			std::cout << "Thread " << std::to_string(threadid) << ":" << std::to_string(score) << std::endl;
			sclock++;
			break;
		}
	}
	return;
}

unsigned long long __attribute__((optimize("O0"))) benchmark_singlecore_A(int duration) {
	// This method is mainly designed for single-core systems that do not support C++ 11.
	auto start = std::chrono::steady_clock::now();
	auto end = start + std::chrono::seconds(duration);
	unsigned long long score = 0;

	while (std::chrono::steady_clock::now() < end) {
	   score++;
	}
	return score;
}

void __attribute__((optimize("O0"))) benchmark_singlecore_B(void) {
	// This method is the same method as the multi-core approach.
	score_single = 0;
	while (running == true) {
		score_single++;
	}
}

void stress_test(int mode,int threadcnt) {
	if (mode == 0) {
		unsigned long long score = 0;
		while (true) {
		   score++;
		}
	} else if (mode == 1) {
		std::vector<std::thread> threads;
		for (int i=0;i < threadcnt-1;++i) {
			threads.emplace_back(benchmark,i);
		}
		unsigned long long score = 0;
		while (true) {
			score++;
		}
	}
}

int main(int argc,char** argv) {
	unsigned long long modeAsc = 0;
	bool runa = true;
	bool runb = true;
	bool runmulti = true;
	int durint = 10;
	int threadcnt = std::thread::hardware_concurrency();
	
	for (int i=1;i<argc;i++) {
		if (std::string(argv[i]) == "-h" || std::string(argv[i]) == "--help") {
			print_help();
			return 0;
		} else if (std::string(argv[i]) == "-v" || std::string(argv[i]) == "--version") {
			print_ver();
			return 0;
		} else if (std::string(argv[i]) == "-d") {
			durint = atoi(argv[i+1]);
			i++;
		} else if (std::string(argv[i]) == "-t") {
			threadcnt = atoi(argv[i+1]);
			i++;
		} else if (std::string(argv[i]) == "-a") {
			runa = false;
		} else if (std::string(argv[i]) == "-b") {
			runb = false;
		} else if (std::string(argv[i]) == "-m") {
			runmulti = false;
		} else if (std::string(argv[i]) == "-s") {
			if (i+1 == argc) {
				std::cout << "Missing MODE" << std::endl;
				return 1;
			}
			if (std::stoi(std::string(argv[i+1])) != 0 && std::stoi(std::string(argv[i+1])) != 1) {
				std::cout << "Unrecognized MODE: " << std::string(argv[i+1]) << std::endl;
				return 1;
			} else {
				stress_test(std::stoi(std::string(argv[i+1])),threadcnt);
				i++;
			}
		} else {
			std::cout << "Unknown option: " << argv[i] << std::endl;
			return 1;
		}
	}

	if (!runa && !runb && !runmulti) {
		std::cout << "All benchmarks were disabled! There is nothing to do, so this program will exit..." << std::endl;
		return 2;
	}

	

	{
		std::cout << "BakaBench - Version " << __BAKABENCH_VERSION__ <<std::endl;
		std::cout << "Threads: " << std::to_string(threadcnt) << "\nDuration: " << std::to_string(durint) << '\n' << std::endl;
	}

	// Mode A benchmark. 
	if (runa) {
		std::cout << "Running single core benchmark mode A..." << std::endl;
		modeAsc = benchmark_singlecore_A(durint);
		std::cout << "Mode A Score: " << std::to_string(modeAsc) << std::endl;
	}
	
	// Mode B benchmark
	if (runb) {
		std::cout << "Running single core benchmark mode B..." << std::endl;
		std::thread sglthread(benchmark_singlecore_B);
		std::this_thread::sleep_for(std::chrono::seconds(durint));
		running = false;
		sglthread.join();
		std::cout << "Mode B Score: " << std::to_string(score_single) << std::endl;
	}

	// Multicore benchmark
	if (runmulti) {
		running = true;
		std::cout << "Running multi core benchmark" << std::endl;
		std::vector<std::thread> threads;
		for (int i=0;i < threadcnt;++i) {
			threads.emplace_back(benchmark,i);
		}
		std::this_thread::sleep_for(std::chrono::seconds(durint));
		running = false;
		for (int i=0; i < threads.size();++i) {
			threads[i].join();
		}
	
		std::cout << "Multicore score: " << std::to_string(score_all) << std::endl;
	}
	return 0;
}

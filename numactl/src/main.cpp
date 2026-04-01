#include "cli_parser.hpp"
#include "cli_requester.hpp"
#include "option.hpp"

#include <vector>
#include <iostream>
#include <set>

class NumaPolicy {
public:
	void set_numa_policy(const std::vector<std::string>& values) {
		/* some code */
	}
	// etc.
};

void run_program_with_numa_policy(const CLIRequester& req, const NumaPolicy& numa) {
	auto plain_args = req.get_plain_args();
	auto&& program_to_run = plain_args[0]; 
	// tipuji, že by to byl 0-based, takže najde to přesně ten program

	if (!plain_args.empty()) {
		plain_args.erase(plain_args.begin());
	}

	auto& arguments = plain_args;

	// něco co by zavolalo ten program s arguments
}

int main(int argc, char* argv[]) {
	std::vector<std::string> args(argv + 1, argv + argc);
	CLIParser parser;

	auto hw = parser.add_flag("--hardware").set_help_message("Print hardware configuration.");
	parser.add_alias("-H", "--hardware");

	auto show = parser.add_flag("--show").set_help_message("Show current NUMA policy.");
	parser.add_alias("-S", "--show");

	// můžu udělat jenom od min do max
	auto cpus = parser.add_option<std::string>("--physcpubind")
		.set_argc(1)
		.set_help_message("Run on given CPUs only.");
	parser.add_alias("-C", "--physcpubind");

	auto membind = parser.add_option<std::string>("--membind")
		.set_argc(1)
		.set_help_message("Allocate memory from given nodes only.");
	parser.add_alias("-m", "--membind");

	auto preffered = parser.add_option<std::string>("--preferred")
		.set_argc(1)
		.set_help_message("Prefer memory allocations from given node.");
	parser.add_alias("-p", "--preferred");

	auto interleave = parser.add_option<std::string>("--interleave") // nemůžu udělat např.: --interleave=44,547,9999
		.set_argc(1)
		.set_help_message("Interleave memory allocation across given nodes.");
	parser.add_alias("-i", "--interleave");



	CLIRequester req = parser.parse(args);

	if (req.is_flag_set(hw)) {
		std::cout << "available: 2 nodes (0-1)\n"
                  << "node 0 cpus: 0 2 4 6 8 10 12 14 16 18 20 22\n"
                  << "node 0 size: 24189 MB\n"
                  << "node 0 free: 18796 MB\n"
                  << "node 1 cpus: 1 3 5 7 9 11 13 15 17 19 21 23\n"
                  << "node 1 size: 24088 MB\n"
                  << "node 1 free: 16810 MB\n"
                  << "node distances:\n"
                  << "node   0   1\n"
                  << "  0:  10  20\n"
                  << "  1:  20  10\n";
		return 0;
	}

	if (req.is_flag_set(show)) {
		std::cout << "policy: default\n"
				<< "preferred node: current\n"
				<< "physcpubind: 0 1 2 3 4 5 6 7 8\n"
				<< "cpubind: 0 1\n"
				<< "nodebind: 0 1\n"
				<< "membind: 0 1\n";
		return 0;
	}

	auto&& mem_nodes = req.get_option_values<std::string>(membind);
	auto&& mem_nodes_preferred = req.get_option_values<std::string>(preffered);
	auto&& interleave_nodes = req.get_option_values<std::string>(interleave);
	auto&& cpu_run = req.get_option_values<std::string>(cpus);

	NumaPolicy numa; // vytvorim policy, kterou chci

	if (!mem_nodes.empty() && mem_nodes_preferred.empty() && interleave_nodes.empty()) {
		numa.set_numa_policy(mem_nodes);
	}

	if (mem_nodes.empty() && !mem_nodes_preferred.empty() && interleave_nodes.empty()) {
		numa.set_numa_policy(mem_nodes_preferred);
	}

	if (mem_nodes.empty() && mem_nodes_preferred.empty() && !interleave_nodes.empty()) {
		numa.set_numa_policy(interleave_nodes);
	}

	if (!cpu_run.empty()) {
		numa.set_numa_policy(cpu_run);
	}

	run_program_with_numa_policy(req, numa);

	if (mem_nodes.empty() && mem_nodes_preferred.empty() && interleave_nodes.empty() && cpu_run.empty()) {
		parser.get_help();
	}

	return 0;
}
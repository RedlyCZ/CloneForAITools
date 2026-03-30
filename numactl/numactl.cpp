#include <iostream>
#include <string>
#include <vector>

#include "cli_parser.hpp"
#include "cli_requester.hpp"

int main(int argc, char *argv[]) {
  CLIParser parser(std::cout);

  parser.add_flag("--show").set_help_message("Show current NUMA policy.");
  parser.add_alias("-s", "--show");

  parser.add_flag("--hardware")
      .set_help_message("Print hardware configuration.");
  parser.add_alias("-H", "--hardware");

  parser.add_option<std::string>("--membind")
      .set_argc(1)
      .set_help_message("Allocate memory from given nodes only. "
                        "<nodes> is a comma-delimited list of node numbers, "
                        "A-B ranges, or 'all'.");
  parser.add_alias("-m", "--membind");

  parser.add_option<int>("--preferred")
      .set_argc(1)
      .set_min_value(0)
      .set_help_message("Prefer memory allocations from given node.");
  parser.add_alias("-p", "--preferred");

  parser.add_option<std::string>("--interleave")
      .set_argc(1)
      .set_help_message("Interleave memory allocation across given nodes. "
                        "<nodes> is a comma-delimited list of node numbers, "
                        "A-B ranges, or 'all'.");
  parser.add_alias("-i", "--interleave");

  parser.add_option<std::string>("--physcpubind")
      .set_argc(1)
      .set_help_message("Run on given CPUs only. "
                        "<cpus> is a comma-delimited list of cpu numbers, A-B "
                        "ranges, or 'all'.");
  parser.add_alias("-C", "--physcpubind");

  std::vector<std::string> args(argv + 1, argv + argc);

  if (args.empty()) {
    parser.get_help();
    return 0;
  }

  if (!parser.validate(args)) {
    std::cerr << "Error: invalid arguments.\n";
    parser.get_help();
    return 1;
  }

  CLIRequester req = parser.parse(args);

  if (req.get_flag("--hardware")) {
    std::cout << "available: 2 nodes (0-1)\n";
    std::cout << "node 0 cpus: 0 2 4 6 8 10 12 14 16 18 20 22\n";
    std::cout << "node 0 size: 24189 MB\n";
    std::cout << "node 0 free: 18796 MB\n";
    std::cout << "node 1 cpus: 1 3 5 7 9 11 13 15 17 19 21 23\n";
    std::cout << "node 1 size: 24088 MB\n";
    std::cout << "node 1 free: 16810 MB\n";
    std::cout << "node distances:\n";
    std::cout << "node   0   1\n";
    std::cout << "  0:  10  20\n";
    std::cout << "  1:  20  10\n";
    return 0;
  }

  if (req.get_flag("--show")) {
    std::cout << "policy: default\n";
    std::cout << "preferred node: current\n";
    std::cout << "physcpubind: 0 1 2 3 4 5 6 7 8\n";
    std::cout << "cpubind: 0 1\n";
    std::cout << "nodebind: 0 1\n";
    std::cout << "membind: 0 1\n";
    return 0;
  }

  // NOTE: The library provides no mechanism to declare mutually exclusive
  // options. We must enforce the constraint that at most one of -m, -i, -p may
  // be present manually here, which is repetitive and error-prone.
  const auto &membind_vals = req.get_option_values<std::string>("--membind");
  const auto &interleave_vals =
      req.get_option_values<std::string>("--interleave");
  const auto &preferred_vals = req.get_option_values<int>("--preferred");
  const auto &cpubind_vals =
      req.get_option_values<std::string>("--physcpubind");

  int policy_count = (!membind_vals.empty() ? 1 : 0) +
                     (!interleave_vals.empty() ? 1 : 0) +
                     (!preferred_vals.empty() ? 1 : 0);

  if (policy_count > 1) {
    std::cerr << "Error: options --membind, --interleave, and --preferred "
                 "are mutually exclusive. Specify at most one.\n";
    return 1;
  }

  // NOTE: The library has no way to declare that at least one plain argument
  // is mandatory, so we check this manually.
  // NOTE: Range/list parsing for values like "0,2,4-7,all" is not handled
  // by the library and would need to be implemented separately.
  std::string command;
  try {
    command = req.get_plain_arg(0);
  } catch (...) {
    std::cerr << "Error: no command specified.\n";
    parser.get_help();
    return 1;
  }

  std::cout << "Will run: " << command << "\n";

  if (!membind_vals.empty()) {
    std::cout << "Memory bind (nodes): " << membind_vals.front() << "\n";
  } else if (!interleave_vals.empty()) {
    std::cout << "Memory interleave (nodes): " << interleave_vals.front()
              << "\n";
  } else if (!preferred_vals.empty()) {
    std::cout << "Preferred memory node: " << preferred_vals.front() << "\n";
  } else {
    std::cout << "Memory policy: default\n";
  }

  if (!cpubind_vals.empty()) {
    std::cout << "CPU bind: " << cpubind_vals.front() << "\n";
  } else {
    std::cout << "CPU bind: all\n";
  }

  return 0;
}

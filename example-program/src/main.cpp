#include "cli_parser.hpp"
#include "cli_requester.hpp"
#include "option.hpp"
#include <iostream>
#include <vector>
#include <string>

int main(int argc, char* argv[])
{
    std::vector<std::string> args(argv + 1, argv + argc);

    CLIParser parser;

    //Setting string option
    auto format = parser.add_option<std::string>("--format")
        .set_allias("-f")
        .set_argc(1)
        .set_help_message("Specify output format, possibly overriding the format specified in the environment variable TIME.")
        .build();

    //making a flag
    auto portability = parser.add_flag("--portability")
        .set_allias("-p")
        .set_help_message("Use the portable output format.");

    auto output = parser.add_option<std::string>("--output")
        .set_allias("-o")
        .set_argc(1)
        .set_help_message("Do not send the results to stderr, but overwrite the specified file.")
        .build();

    auto append = parser.add_flag("--append")
        .set_allias("-a")
        .set_help_message("(Used together with -o.) Do not overwrite but append.");

    auto verbose = parser.add_flag("--verbose")
        .set_allias("-v")
        .set_help_message("Give very verbose output about all the program knows about.");

    // GNU Standard Options
    auto help = parser.add_flag("--help")
        .set_help_message("Print a usage message on standard output and exit successfully.");

    auto version = parser.add_flag("--version")
        .set_allias("-V")
        .set_help_message("Print version information on standard output, then exit successfully.");

    parser.set_plain_arg_delimiter("--");


    if (!parser.validate(args)) {
        std::cerr << "Error: Invalid arguments provided.\n";
        return 1;
    }


    CLIRequester req = parser.parse(args);

    //you have to manually invoke help call
    if (req.is_flag_set(help)) {
        parser.get_help();
        return 0;
    }

    if (req.is_flag_set(version)) {
        std::cout << "time (mock version) 1.0\n";
        return 0;
    }


    if (req.is_flag_set(verbose)) {
        std::cout << "[Info] Verbose mode is activated.\n";
    }

    if (req.is_flag_set(portability)){
        std::cout << "[Info] Using the portable output format (-p).\n";
    }

    // Accessing typed option values
    std::cout << "[Config] Custom output format: " << req.get_option_value(format) << "\n";


    std::cout << "[Config] Output will be redirected to file: " << req.get_option_value(output) << "\n";

    if (req.is_flag_set(append)) {
        std::cout << "[Config] File mode: APPEND\n";
    }
    else {
        std::cout << "[Config] File mode: OVERWRITE\n";
    }

    //accessing command as first plain arguments
    const std::vector<std::string> plain_args = req.get_plain_args();
    const std::string& cmd = plain_args[0];
    if (!cmd.empty()) {
        std::cout << "[Execution] Timing the command: " << cmd << "\n";
    }
    else {
        std::cout << "[Execution] No command provided to time.\n";
    }

    return 0;
}
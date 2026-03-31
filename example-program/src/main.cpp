#include "cli_parser.hpp"
#include "cli_requester.hpp"
#include "option.hpp"
#include <iostream>
#include <vector>
#include <string>

int main(int argc, char* argv[])
{
    std::vector<std::string> args(argv + 1, argv + argc);

    CLIParser parser(std::cout);

    //Setting string option
    parser.add_option<std::string>("--format")
        .set_argc(1)
        .set_help_message("Specify output format, possibly overriding the format specified in the environment variable TIME.");
    parser.add_alias("-f", "--format");

    //making a flag
    parser.add_flag("--portability")
        .set_help_message("Use the portable output format.");
    parser.add_alias("-p", "--portability");

    parser.add_option<std::string>("--output")
        .set_argc(1)
        .set_help_message("Do not send the results to stderr, but overwrite the specified file.");
    parser.add_alias("-o", "--output");

    parser.add_flag("--append")
        .set_help_message("(Used together with -o.) Do not overwrite but append.");
    parser.add_alias("-a", "--append");

    parser.add_flag("--verbose")
        .set_help_message("Give very verbose output about all the program knows about.");
    parser.add_alias("-v", "--verbose");

    // GNU Standard Options
    parser.add_flag("--help")
        .set_help_message("Print a usage message on standard output and exit successfully.");

    parser.add_flag("--version")
        .set_help_message("Print version information on standard output, then exit successfully.");
    parser.add_alias("-V", "--version");


    parser.set_plain_arg_delimiter("--");


    if (!parser.validate(args)) {
        std::cerr << "Error: Invalid arguments provided.\n";
        return 1;
    }


    CLIRequester req = parser.parse(args);

    //you have to manually invoke help call
    if (req.get_flag("--help")) {
        parser.get_help();
        return 0;
    }

    if (req.get_flag("--version")) {
        std::cout << "time (mock version) 1.0\n";
        return 0;
    }


    if (req.get_flag("--verbose")) {
        std::cout << "[Info] Verbose mode is activated.\n";
    }

    if (req.get_flag("--portability")) {
        std::cout << "[Info] Using the portable output format (-p).\n";
    }

    // Accessing typed option values
    auto formats = req.get_option_values<std::string>("--format");
    if (!formats.empty()) {
        std::cout << "[Config] Custom output format: " << formats[0] << "\n";
    }

    auto outputs = req.get_option_values<std::string>("--output");
    if (!outputs.empty()) {
        std::cout << "[Config] Output will be redirected to file: " << outputs[0] << "\n";
        if (req.get_flag("--append")) {
            std::cout << "[Config] File mode: APPEND\n";
        }
        else {
            std::cout << "[Config] File mode: OVERWRITE\n";
        }
    }

    //accessing command as first plain argument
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
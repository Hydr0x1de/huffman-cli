#include "huffman.hpp"

#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

static const std::string version =
    "huffman-cli v0.0.1\n"
    "https://github.com/Hydr0x1de/huffman-cli\n";

// hfm -[e/d] -s
static int handle_stream(std::string_view arg1, std::string_view arg2) {
    const bool task_first = arg1 == "-e" || arg1 == "-d";
    const bool task_second = arg2 == "-e" || arg2 == "-d";
    const bool valid = (task_first && arg2 == "-s") || (arg1 == "-s" && task_second);
    if (!valid) {
        std::cerr << "Invalid arguments\n";
        return 1;
    }

    if (arg1 == "-e" || arg2 == "-e") {
        encode(std::cin, std::cout);
    } else {
        decode(std::cin, std::cout);
    }
    return 0;
}

// hfm -[e/d] -i INPUT_FILE -o OUTPUT_FILE
static int handle_files(int argc, char *argv[], std::string_view help) {
    std::string_view task;
    std::string_view input_path;
    std::string_view output_path;
    bool input_set = false;
    bool output_set = false;
    bool valid = true;

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "-e" || arg == "-d") { // if we met task flag
            if (!task.empty()) {          // second time
                valid = false;            // mark unvalid
                break;                    // exit
            }
            task = arg;                          // else save it
        } else if (arg == "-i" || arg == "-o") { // if we met file flag
            if (i + 1 >= argc) {                 // and there are no values after flag
                valid = false;                   // mark unvalid
                break;                           // exit
            }
            const std::string_view value = argv[++i]; // else next arg is file path
            if (arg == "-i") {                        // if flag is input file (1)
                if (input_set) {                      // and met second time
                    valid = false;                    // mark unvalid
                    break;                            // exit
                }
                input_path = value; // else save path
                input_set = true;   // and remember it is set
            } else {                // (1) else flag is output file
                if (output_set) {   // and met second time
                    valid = false;  // mark unvalid
                    break;          // exit
                }
                output_path = value; // else save path
                output_set = true;   // and remember it is set
            }
        } else {           // if unknown arg
            valid = false; // mark unvalid
            break;         // exit
        }
    } // for

    if (!valid || task.empty() || !input_set || !output_set) { // missing something
        std::cerr << "Invalid arguments\n" << help;
        return 1;
    }

    std::ifstream in_file{std::string(input_path), std::ios::binary}; // open input
    if (!in_file) {                                                   // failed?
        std::cerr << "Cannot open input file: " << input_path << '\n';
        return 1;
    }
    std::ofstream out_file{std::string(output_path), std::ios::binary}; // open output
    if (!out_file) {                                                    // failed?
        std::cerr << "Cannot open output file: " << output_path << '\n';
        return 1;
    }

    if (task == "-e") {
        encode(in_file, out_file);
    } else {
        decode(in_file, out_file);
    }
    return 0;
}

int main(int argc, char *argv[]) {
    constexpr auto pad = [](std::string s, size_t width = 20) {
        if (s.size() < width) {
            s.append(width - s.size(), ' ');
        }
        return s;
    };
    const std::string help =
        std::string("Usage: ") + argv[0] + " [OPTION...]\n"
        + pad("    -h --help") + "prints this message\n"
        + pad("    -v --version") + "prints version\n"
        "\n"
        "TASK (only 1 at a time):\n"
        + pad("    -e") + "encode\n"
        + pad("    -d") + "decode\n"
        "\n"
        "FILES:\n"
        + pad("    -i INPUT_FILE") + "\n"
        + pad("    -o OUTPUT_FILE") + "\n"
        // "\n"
        + pad("    -s") + "uses standard input and output streams instead of files.\n"
    ;

    // case 4, 5 can not exist:
    // 1     2     3  4    5  6    | count | type
    // hfm -[e/d] -i FILE -o FILE  | 6     | with files specified
    // hfm -[e/d] -s               | 3     | stream
    // hfm -[h/v]                  | 2     | help / vesrion
    // hfm                         | 1     | help
    switch (argc) {
    case 1:
        std::cout << help;
        return 0;
    case 2: { // local vars scope
        const std::string_view arg1 = argv[1];
        if (arg1 == "-h" || arg1 == "--help") {
            std::cout << help;
        } else if (arg1 == "-v" || arg1 == "--version") {
            std::cout << version;
        }
        return 0;
    }
    case 3:
        return handle_stream(argv[1], argv[2]);
    case 6:
        return handle_files(argc, argv, help);
    default:
        std::cerr << "Parsing error. See help";
        return 1;
    } // switch
}

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "interpreter.hpp"
#include <string>
#include <algorithm>
#include <cctype>

/*
 * AI assistance and AI-generated code utilized for static std::string trim();
 * This function removes leading and trailing whitespace from a given string.
 * The trim() function starts with first eliminating leading whitespace by finding the first non-whitespace character
 * and erasing everything before it. The function then removes trailing whitespace
 * using a similar approach with a "reverse iterator". The lambda function
 * `[](unsigned char ch){ return !std::isspace(ch); }` ensures that characters are
 * checked efficiently and AI incorporated this for simplicity. AI influenced the use of the "erase-remove" pattern,
 * making the function concise and avoiding unnecessary loops.
 */
static std::string trim(const std::string &s) {
    std::string result = s;

    // Remove leading whitespace
    result.erase(result.begin(), std::find_if(result.begin(), result.end(),
                [](unsigned char ch){ return std::isspace(ch) == 0; }));

    // Remove trailing whitespace
    result.erase(std::find_if(result.rbegin(), result.rend(),
                [](unsigned char ch){ return std::isspace(ch) == 0; }).base(), result.end());

    return result;
}

/*
 * AI assistance and AI-generated code utilized for static void showUsageOrHelp();
 * This function prints a help message specifically for the text based interface in Project 3.
 * It's designed to guide users running the interpreter in REPL mode, especially when they input invalid syntax or type "help".
 * The message outlines the three main commands: evaluating expressions, exiting, and asking for help.
 * AI contributed by suggesting this kind of simple, direct feedback loop for improving user experience and debugging.
 * This function was added to create the extra prompts for project 3
 */

static void showUsageOrHelp() {
    std::cout << "Text-based Interpreter Usage:\n"
              << "  - Type an expression and press Enter to evaluate.\n"
              << "  - Type 'exit' to quit.\n"
              << "  - Type 'help' to show this message.\n";
}

/*
 * The program supports three different execution modes based on the arguments provided:
 * 1. REPL mode: Runs an interactive session when no arguments are given.
 * 2. Script execution: Reads and evaluates expressions from a file when a file path is given.
 * 3. Command-line expression evaluation: Evaluates a single expression passed with the "-e" flag.
 * The function determines the execution mode by checking the argument count and values.
 * AI structured this function to ensure a logical, easy-to-follow execution flow while 
 * handling different modes in a clear and structured way.
 */

/*
 * REPL Mode:
 * This mode allows users to enter expressions with prompts. 
 * It continuously reads input, parses the expression, and evaluates it. If the input is valid,
 * the result is printed. Otherwise, an error message is displayed. The loop runs until the user 
 * types "exit" or an input error occurs. 
 * AI contributed to structuring error handling properly, ensuring that a failed expression does not 
 * corrupt the interpreter's state. AI also reset the interpreter 
 * after any semantic error to prevent persistent failures.
 */

/*
 * Script File Execution:
 * This mode allows the interpreter to process expressions from a file instead of user input. 
 * The provided file path is read and trimmed for safety before opening it for parsing.
 * If the file fails to open, an error message is displayed, preventing undefined behavior.
 * If parsing is successful, the file’s expressions are evaluated, and the result is printed.
 * AI played a key role in refining error handling, ensuring that inaccessible files 
 * result in a clear error message instead of causing a crash. 
 */

/*
 * Command-Line Expression Evaluation:
 * This mode allows users to pass a single slisp expression directly through the command line. 
 * The expression is first trimmed to remove any unnecessary whitespace before being processed.
 * If parsing is successful, the expression is evaluated, and the result is printed.
 * If an error occurs, the program prints an 
 * error message instead of proceeding with incorrect execution.
 * AI was used to structure this mode so that input is processed efficiently, avoiding 
 * unexpected crashes and ensuring that errors are caught and reported properly.
 */

/*
 * Invalid Usage Handling:
 * If the user provides an incorrect number or type of arguments, the program displays a usage message.
 * This prevents incorrect execution modes and guides users on the proper way to use the interpreter.
 * AI structured this error message to be clear and user-friendly, ensuring that users can quickly 
 * understand how to run the program in the intended modes.
 */

/*
 * AI assistance and AI-generated code utilized for runRelpMode, runScriptMode, runCommandLineExpr, showUsage in slisp.cpp
 * These four functions—runReplMode, runScriptMode, runCommandLineExpr, and showUsage—are responsible for handling all user input modes in the slisp interpreter.
 * AI helped organize each mode into its own clear function: REPL mode for interactive use, script mode for running `.slp` files, and expression mode for single-line evaluation.
 * The REPL loop includes helpful commands like "help" and resets the interpreter state on errors, a structure recommended by AI for robustness.
 * AI also guided consistent error handling across all modes and helped design showUsage() to display command-line options in a readable format.
 * Together, these functions allow slisp to flexibly support different workflows while keeping the code clean and easy to extend.
 */
int runReplMode(Interpreter &interp);
int runScriptMode(const std::string &filePath, Interpreter &interp);
int runCommandLineExpr(const std::string &expr, Interpreter &interp);
void showUsage(const std::string &progName);

int main(int argc, char **argv) {
    Interpreter interp;

    if (argc == 1) {
        return runReplMode(interp);
    }
    if (argc == 2) {
        return runScriptMode(argv[1], interp);
    }
    if (argc == 3 && std::string(argv[1]) == "-e") {
        return runCommandLineExpr(argv[2], interp);
    }

    showUsage(argv[0]);
    return EXIT_FAILURE;
}

int runReplMode(Interpreter &interp) {
    std::cout << "Slisp Interpreter (type 'exit' to quit)" << std::endl;
    std::string line;

    while (true) {
        std::cout << "slisp> ";
        if (!std::getline(std::cin, line) || line == "exit") {
            break;
        }

        if (trim(line) == "help") {
            showUsageOrHelp();
            continue;
        }

        std::istringstream iss(line);
        if (interp.parse(iss)) {
            try {
                std::cout << interp.eval() << std::endl;
            } catch (const std::exception &e) {
                std::cerr << "Error: " << e.what() << std::endl;
                interp = Interpreter();  // reset
            }
        } else {
            std::cerr << "Error: Invalid syntax" << std::endl;
            interp = Interpreter();
            showUsageOrHelp();
        }
    }

    return EXIT_SUCCESS;
}

int runScriptMode(const std::string &path, Interpreter &interp) {
    std::string filePath = trim(path);
    std::ifstream file(filePath);
    if (!file) {
        std::cerr << "Error: Could not open file " << filePath << std::endl;
        return EXIT_FAILURE;
    }

    if (interp.parse(file)) {
        try {
            std::cout << interp.eval() << std::endl;
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return EXIT_FAILURE;
        }
    } else {
        std::cerr << "Error: Syntax error in file" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int runCommandLineExpr(const std::string &expr, Interpreter &interp) {
    std::string inputExpr = trim(expr);
    std::istringstream iss(inputExpr);

    if (interp.parse(iss)) {
        try {
            std::cout << interp.eval() << std::endl;
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return EXIT_FAILURE;
        }
    } else {
        std::cerr << "Error: Invalid expression" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void showUsage(const std::string &progName) {
    std::cerr << "Usage:\n"
              << "  " << progName << "             (REPL mode)\n"
              << "  " << progName << " <file.slp>  (Execute script file)\n"
              << "  " << progName << " -e \"expr\"  (Evaluate expression)\n";
}

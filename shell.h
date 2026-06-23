// shell.h
#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <unordered_map>

class Shell {
public:
    Shell();
    void run();

private:
    std::string prompt;
    std::vector<std::string> history;

    std::string readInput();
    std::vector<std::string> parseInput(const std::string& input);

    void executeCommand(const std::vector<std::string>& args);
    void handleBuiltin(const std::vector<std::string>& args);
    bool isBuiltin(const std::string& cmd);

    void cmd_cd(const std::vector<std::string>& args);
    void cmd_history();
    void cmd_help();
    void cmd_jobs();
    void cmd_export(const std::vector<std::string>& args);

    static void signalHandler(int sig);
    void setupSignals();

    std::unordered_map<std::string, std::string> envVars;
};

#endif

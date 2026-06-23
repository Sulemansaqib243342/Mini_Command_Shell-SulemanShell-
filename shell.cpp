// shell.cpp
#include "shell.h"
#include "process.h"
#include "jobs.h"
#include "ipc.h"
#include "sync.h"
#include <iostream>
#include <sstream>
#include <unistd.h>
#include <csignal>
#include <cstring>
#include <algorithm>
#include <sys/wait.h>

Shell::Shell() {
    prompt = "SulemanShell> ";
    setupSignals();
}

void Shell::signalHandler(int sig) {
    if (sig == SIGINT) {
        std::cout << "\n(Ctrl+C caught — type 'exit' to quit)" << std::endl;
        std::cout << "SulemanShell> " << std::flush;
    } else if (sig == SIGTSTP) {
        std::cout << "\n(Ctrl+Z caught — job suspended)" << std::endl;
        std::cout << "SulemanShell> " << std::flush;
    } else if (sig == SIGCHLD) {
        int status;
        while (waitpid(-1, &status, WNOHANG) > 0);
    }
}

void Shell::setupSignals() {
    signal(SIGINT,  Shell::signalHandler);
    signal(SIGTSTP, Shell::signalHandler);
    signal(SIGCHLD, Shell::signalHandler);
}

void Shell::run() {
    std::string input;

    while (true) {
        std::cout << prompt;
        input = readInput();

        if (input.empty()) continue;

        if (input == "exit" || input == "quit") {
            std::cout << "Goodbye! Exiting SulemanShell." << std::endl;
            break;
        }

        history.push_back(input);

        std::vector<std::string> args = parseInput(input);
        if (args.empty()) continue;

        bool hasPipe = false;
        for (auto& arg : args) {
            if (arg == "|") { hasPipe = true; break; }
        }

        if (hasPipe) {
            IPC::executePipe(args);
        } else {
            executeCommand(args);
        }
    }
}

std::string Shell::readInput() {
    std::string input;
    std::getline(std::cin, input);

    size_t start = input.find_first_not_of(" \t");
    size_t end   = input.find_last_not_of(" \t");

    if (start == std::string::npos) return "";
    return input.substr(start, end - start + 1);
}

std::vector<std::string> Shell::parseInput(const std::string& input) {
    std::vector<std::string> args;
    std::istringstream stream(input);
    std::string token;

    while (stream >> token) {
        if (token[0] == '$') {
            std::string varName = token.substr(1);
            if (envVars.count(varName)) {
                token = envVars[varName];
            }
        }
        args.push_back(token);
    }
    return args;
}

void Shell::executeCommand(const std::vector<std::string>& args) {
    if (args.empty()) return;

    bool background = false;
    std::vector<std::string> cleanArgs = args;

    if (cleanArgs.back() == "&") {
        background = true;
        cleanArgs.pop_back();
        JobManager::addJob(cleanArgs[0]);
    }

    if (isBuiltin(cleanArgs[0])) {
        handleBuiltin(cleanArgs);
    } else {
        ProcessManager::execute(cleanArgs, background);
    }
}

bool Shell::isBuiltin(const std::string& cmd) {
    static const std::vector<std::string> builtins = {
        "cd", "history", "help", "jobs", "export", "clear",
        "fg", "bg", "zombie", "orphan", "schedule",
        "demo_pipe", "demo_shm", "demo_msgq", "demo_sem",
        "demo_threads", "demo_race", "demo_mutex",
        "demo_deadlock", "demo_nodead", "demo_rw"
    };
    return std::find(builtins.begin(), builtins.end(), cmd) != builtins.end();
}

void Shell::handleBuiltin(const std::vector<std::string>& args) {
    std::string cmd = args[0];

    if      (cmd == "cd")           cmd_cd(args);
    else if (cmd == "history")      cmd_history();
    else if (cmd == "help")         cmd_help();
    else if (cmd == "jobs")         cmd_jobs();
    else if (cmd == "export")       cmd_export(args);
    else if (cmd == "clear")        system("clear");
    else if (cmd == "fg"  && args.size() > 1) JobManager::bringToForeground(std::stoi(args[1]));
    else if (cmd == "bg"  && args.size() > 1) JobManager::sendToBackground(std::stoi(args[1]));
    else if (cmd == "zombie")       ProcessManager::demonstrateZombie();
    else if (cmd == "orphan")       ProcessManager::demonstrateOrphan();
    else if (cmd == "schedule")     JobManager::demonstrateScheduling();
    else if (cmd == "demo_pipe")    IPC::demonstratePipe();
    else if (cmd == "demo_shm")     IPC::demonstrateSharedMemory();
    else if (cmd == "demo_msgq")    IPC::demonstrateMessageQueue();
    else if (cmd == "demo_sem")     IPC::demonstrateSemaphore();
    else if (cmd == "demo_threads") SyncManager::demonstrateThreads();
    else if (cmd == "demo_race")    SyncManager::demonstrateRaceCondition();
    else if (cmd == "demo_mutex")   SyncManager::demonstrateMutex();
    else if (cmd == "demo_deadlock")SyncManager::demonstrateDeadlock();
    else if (cmd == "demo_nodead")  SyncManager::demonstrateDeadlockPrevention();
    else if (cmd == "demo_rw")      SyncManager::demonstrateReaderWriter();
}

void Shell::cmd_cd(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        chdir(getenv("HOME"));
    } else {
        if (chdir(args[1].c_str()) != 0) {
            perror("cd");
        }
    }
}

void Shell::cmd_history() {
    std::cout << "\n--- Command History ---" << std::endl;
    for (int i = 0; i < (int)history.size(); i++) {
        std::cout << "  " << i+1 << "  " << history[i] << std::endl;
    }
    std::cout << std::endl;
}

void Shell::cmd_help() {
    std::cout << "\n============= SulemanShell Help =============\n";
    std::cout << "  ls, pwd, cat ...    Run any Linux command\n";
    std::cout << "  cd <dir>            Change directory\n";
    std::cout << "  cmd &               Run in background\n";
    std::cout << "  cmd1 | cmd2         Pipe output\n";
    std::cout << "  export VAR=val      Set env variable\n";
    std::cout << "  jobs                Show background jobs\n";
    std::cout << "  fg <id>             Bring job to foreground\n";
    std::cout << "  bg <id>             Resume job in background\n";
    std::cout << "  history             Show command history\n";
    std::cout << "--------- OS Concept Demos ---------\n";
    std::cout << "  zombie              Zombie process demo\n";
    std::cout << "  orphan              Orphan process demo\n";
    std::cout << "  schedule            CPU scheduling demo\n";
    std::cout << "  demo_pipe           Pipe IPC demo\n";
    std::cout << "  demo_shm            Shared memory demo\n";
    std::cout << "  demo_msgq           Message queue demo\n";
    std::cout << "  demo_sem            Semaphore demo\n";
    std::cout << "  demo_threads        Threads demo\n";
    std::cout << "  demo_race           Race condition demo\n";
    std::cout << "  demo_mutex          Mutex fix demo\n";
    std::cout << "  demo_deadlock       Deadlock demo (Ctrl+C)\n";
    std::cout << "  demo_nodead         Deadlock prevention\n";
    std::cout << "  demo_rw             Reader-Writer demo\n";
    std::cout << "  exit                Quit SulemanShell\n";
    std::cout << "=============================================\n\n";
}

void Shell::cmd_jobs() {
    JobManager::listJobs();
}

void Shell::cmd_export(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: export VAR=value" << std::endl;
        return;
    }
    std::string pair = args[1];
    size_t eq = pair.find('=');
    if (eq == std::string::npos) {
        std::cout << "Invalid format. Use: export VAR=value" << std::endl;
        return;
    }
    std::string key = pair.substr(0, eq);
    std::string val = pair.substr(eq + 1);
    envVars[key] = val;
    setenv(key.c_str(), val.c_str(), 1);
    std::cout << "Exported: " << key << " = " << val << std::endl;
}

// process.cpp
#include "process.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <cstring>
#include <cerrno>
#include <cstdlib>

void ProcessManager::execute(const std::vector<std::string>& args, bool background) {
    std::vector<char*> cargs;
    for (const auto& arg : args) {
        cargs.push_back(const_cast<char*>(arg.c_str()));
    }
    cargs.push_back(nullptr);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return;
    }

    // CHILD PROCESS
    if (pid == 0) {
        std::cout << "[Child] PID: " << getpid()
                  << "  Parent PID: " << getppid() << std::endl;

        execvp(cargs[0], cargs.data());

        std::cerr << "Command not found: " << args[0] << std::endl;
        exit(EXIT_FAILURE);
    }

    // PARENT PROCESS
    if (background) {
        std::cout << "[Background] Job started with PID: " << pid << std::endl;
    } else {
        int status;
        pid_t result = waitpid(pid, &status, 0);

        if (result == -1) {
            perror("waitpid failed");
            return;
        }

        if (WIFEXITED(status)) {
            int exitCode = WEXITSTATUS(status);
            if (exitCode != 0) {
                std::cout << "[Process] Exited with code: " << exitCode << std::endl;
            }
        } else if (WIFSIGNALED(status)) {
            std::cout << "[Process] Killed by signal: "
                      << WTERMSIG(status) << std::endl;
        }
    }
}

void ProcessManager::demonstrateZombie() {
    std::cout << "\n=== ZOMBIE PROCESS DEMO ===" << std::endl;
    std::cout << "Child khatam hoga, parent wait nahi karega" << std::endl;
    std::cout << "Run: ps aux | grep Z  (doosre terminal mein)\n" << std::endl;

    pid_t pid = fork();

    if (pid == 0) {
        std::cout << "[Child] PID " << getpid()
                  << " khatam ho raha hai..." << std::endl;
        exit(0);
    } else {
        std::cout << "[Parent] PID: " << getpid() << std::endl;
        std::cout << "[Parent] Child PID " << pid
                  << " zombie ban gaya!" << std::endl;
        std::cout << "[Parent] 10 second ruk raha hai..." << std::endl;

        sleep(10);

        int status;
        waitpid(pid, &status, 0);
        std::cout << "[Parent] wait() kiya — zombie clean!\n" << std::endl;
    }
}

void ProcessManager::demonstrateOrphan() {
    std::cout << "\n=== ORPHAN PROCESS DEMO ===" << std::endl;

    pid_t pid = fork();

    if (pid == 0) {
        std::cout << "[Child] PID: " << getpid() << std::endl;
        std::cout << "[Child] Apna parent PID: " << getppid() << std::endl;

        sleep(3);

        std::cout << "[Child] Parent gone! New parent (init) PID: "
                  << getppid() << std::endl;
        std::cout << "[Child] Main orphan hoon — init ne adopt kiya!\n"
                  << std::endl;
        exit(0);
    } else {
        std::cout << "[Parent] PID: " << getpid() << std::endl;
        std::cout << "[Parent] Child PID: " << pid << std::endl;
        std::cout << "[Parent] Main exit kar raha hoon — child orphan banega!\n"
                  << std::endl;
        exit(0);
    }
}

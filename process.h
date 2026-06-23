// process.h
#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

class ProcessManager {
public:
    static void execute(const std::vector<std::string>& args, bool background);
    static void demonstrateZombie();
    static void demonstrateOrphan();

private:
    static void childWork(const std::vector<std::string>& args);
};

#endif

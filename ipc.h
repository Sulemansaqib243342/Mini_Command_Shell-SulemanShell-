// ipc.h
#ifndef IPC_H
#define IPC_H

#include <string>
#include <vector>

class IPC {
public:
    static void executePipe(const std::vector<std::string>& args);
    static void demonstratePipe();
    static void demonstrateSharedMemory();
    static void demonstrateMessageQueue();
    static void demonstrateSemaphore();
};

#endif

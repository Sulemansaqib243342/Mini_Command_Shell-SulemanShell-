// ipc.cpp
#include "ipc.h"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <cstring>
#include <cstdlib>
#include <vector>

// ============================================
// PIPES — cmd1 | cmd2
// ============================================
void IPC::executePipe(const std::vector<std::string>& args) {
    int pipeIdx = -1;
    for (int i = 0; i < (int)args.size(); i++) {
        if (args[i] == "|") { pipeIdx = i; break; }
    }
    if (pipeIdx == -1) return;

    std::vector<std::string> left (args.begin(), args.begin() + pipeIdx);
    std::vector<std::string> right(args.begin() + pipeIdx + 1, args.end());

    std::vector<char*> leftArgs, rightArgs;
    for (auto& s : left)  leftArgs.push_back(const_cast<char*>(s.c_str()));
    for (auto& s : right) rightArgs.push_back(const_cast<char*>(s.c_str()));
    leftArgs.push_back(nullptr);
    rightArgs.push_back(nullptr);

    int fd[2];
    if (pipe(fd) == -1) { perror("pipe failed"); return; }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execvp(leftArgs[0], leftArgs.data());
        perror("exec left");
        exit(EXIT_FAILURE);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        execvp(rightArgs[0], rightArgs.data());
        perror("exec right");
        exit(EXIT_FAILURE);
    }

    close(fd[0]);
    close(fd[1]);
    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);
}

void IPC::demonstratePipe() {
    std::cout << "\n=== PIPE DEMO ===" << std::endl;
    std::cout << "Parent → Child ko message bhejega pipe se\n" << std::endl;

    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid == 0) {
        close(fd[1]);
        char buffer[128] = {0};
        read(fd[0], buffer, sizeof(buffer));
        std::cout << "[Child]  Pipe se mila: \"" << buffer << "\"" << std::endl;
        close(fd[0]);
        exit(0);
    } else {
        close(fd[0]);
        const char* msg = "Hello from Parent via Pipe!";
        write(fd[1], msg, strlen(msg));
        std::cout << "[Parent] Pipe mein bheja: \"" << msg << "\"" << std::endl;
        close(fd[1]);
        waitpid(pid, nullptr, 0);
        std::cout << "[Done]   Pipe demo complete!\n" << std::endl;
    }
}

// ============================================
// SHARED MEMORY
// ============================================
void IPC::demonstrateSharedMemory() {
    std::cout << "\n=== SHARED MEMORY DEMO ===" << std::endl;
    std::cout << "Parent likhega, Child padhega — same memory block\n" << std::endl;

    key_t key   = ftok(".", 65);
    int   shmId = shmget(key, 1024, IPC_CREAT | 0666);
    if (shmId == -1) { perror("shmget failed"); return; }

    pid_t pid = fork();

    if (pid == 0) {
        sleep(1);
        char* sharedMem = (char*)shmat(shmId, nullptr, 0);
        if (sharedMem == (char*)-1) { perror("shmat child"); exit(1); }
        std::cout << "[Child]  Shared memory se padha: \""
                  << sharedMem << "\"" << std::endl;
        shmdt(sharedMem);
        exit(0);
    } else {
        char* sharedMem = (char*)shmat(shmId, nullptr, 0);
        if (sharedMem == (char*)-1) { perror("shmat parent"); return; }
        const char* msg = "OS Project by Suleman - Air University";
        strncpy(sharedMem, msg, 1024);
        std::cout << "[Parent] Shared memory mein likha: \""
                  << msg << "\"" << std::endl;
        waitpid(pid, nullptr, 0);
        shmdt(sharedMem);
        shmctl(shmId, IPC_RMID, nullptr);
        std::cout << "[Done]   Shared memory deleted!\n" << std::endl;
    }
}

// ============================================
// MESSAGE QUEUE
// ============================================
struct Message {
    long mtype;
    char mtext[256];
};

void IPC::demonstrateMessageQueue() {
    std::cout << "\n=== MESSAGE QUEUE DEMO ===" << std::endl;
    std::cout << "Parent 3 messages bhejega, Child receive karega\n" << std::endl;

    key_t key   = ftok(".", 75);
    int   msgId = msgget(key, IPC_CREAT | 0666);
    if (msgId == -1) { perror("msgget failed"); return; }

    pid_t pid = fork();

    if (pid == 0) {
        Message msg;
        for (int i = 1; i <= 3; i++) {
            msgrcv(msgId, &msg, sizeof(msg.mtext), i, 0);
            std::cout << "[Child]  Type " << i
                      << " message mila: \"" << msg.mtext << "\"" << std::endl;
        }
        exit(0);
    } else {
        Message msg;
        const char* messages[] = {
            "Pehla message — High Priority",
            "Doosra message — Normal",
            "Teesra message — Low Priority"
        };
        for (int i = 1; i <= 3; i++) {
            msg.mtype = i;
            strncpy(msg.mtext, messages[i-1], sizeof(msg.mtext));
            msgsnd(msgId, &msg, sizeof(msg.mtext), 0);
            std::cout << "[Parent] Type " << i
                      << " bheja: \"" << messages[i-1] << "\"" << std::endl;
            sleep(1);
        }
        waitpid(pid, nullptr, 0);
        msgctl(msgId, IPC_RMID, nullptr);
        std::cout << "[Done]   Message queue deleted!\n" << std::endl;
    }
}

// ============================================
// SEMAPHORE
// ============================================
void semWait(int semId) {
    struct sembuf op;
    op.sem_num = 0;
    op.sem_op  = -1;
    op.sem_flg = 0;
    semop(semId, &op, 1);
}

void semSignal(int semId) {
    struct sembuf op;
    op.sem_num = 0;
    op.sem_op  = 1;
    op.sem_flg = 0;
    semop(semId, &op, 1);
}

void IPC::demonstrateSemaphore() {
    std::cout << "\n=== SEMAPHORE DEMO ===" << std::endl;
    std::cout << "5 workers hain, sirf 2 ek saath kaam kar sakte hain\n" << std::endl;

    key_t key   = ftok(".", 85);
    int   semId = semget(key, 1, IPC_CREAT | 0666);
    semctl(semId, 0, SETVAL, 2);

    pid_t pids[5];
    for (int i = 0; i < 5; i++) {
        pids[i] = fork();
        if (pids[i] == 0) {
            std::cout << "[Worker " << i+1 << "] Waiting for slot..." << std::endl;
            semWait(semId);
            std::cout << "[Worker " << i+1 << "] >>> Kaam kar raha hoon <<<" << std::endl;
            sleep(2);
            std::cout << "[Worker " << i+1 << "] Khatam — slot free kiya" << std::endl;
            semSignal(semId);
            exit(0);
        }
    }

    for (int i = 0; i < 5; i++) waitpid(pids[i], nullptr, 0);

    semctl(semId, 0, IPC_RMID);
    std::cout << "[Done]   Semaphore demo complete!\n" << std::endl;
}

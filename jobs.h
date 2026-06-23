// jobs.h
#ifndef JOBS_H
#define JOBS_H

#include <string>
#include <vector>
#include <pthread.h>
#include <sys/types.h>

enum JobStatus {
    RUNNING,
    STOPPED,
    DONE
};

struct Job {
    int         jobId;
    pid_t       pid;
    std::string command;
    JobStatus   status;
};

class JobManager {
public:
    static void addJob(const std::string& command);
    static void addJobWithPid(pid_t pid, const std::string& command);
    static void listJobs();
    static void bringToForeground(int jobId);
    static void sendToBackground(int jobId);
    static void markDone(pid_t pid);
    static void demonstrateScheduling();

private:
    static std::vector<Job> jobList;
    static int              nextJobId;
    static pthread_mutex_t  jobMutex;
};

#endif

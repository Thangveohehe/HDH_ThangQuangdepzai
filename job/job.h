#ifndef JOB_H
#define JOB_H

#include <sys/types.h>

#define MAX_JOBS 64

typedef struct {
    int jid;          // Job ID (shell cấp)
    pid_t pid;        // Process ID
    char cmd[256];    // Lệnh
} job_t;

/* API cho job control */
void init_jobs();
void add_job(pid_t pid, const char *cmd);
void remove_job(pid_t pid);
void print_jobs();

#endif

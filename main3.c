#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define MAX_ITERATIONS 30
#define MAX_SLEEP 10

void child_process() {
    int i, iterations, sleep_time;
    
    // Seed random number generator with process ID for uniqueness
    srandom(getpid());
    
    // Generate random number of iterations (1 to MAX_ITERATIONS)
    iterations = (random() % MAX_ITERATIONS) + 1;
    
    for (i = 0; i < iterations; i++) {
        printf("Child Pid: %d is going to sleep!\n", getpid());
        
        // Sleep for random time (1 to MAX_SLEEP seconds)
        sleep_time = (random() % MAX_SLEEP) + 1;
        sleep(sleep_time);
        
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n", 
               getpid(), getppid());
    }
    
    exit(0);
}

int main() {
    pid_t pid1, pid2;
    int status;
    int completed_children;
    pid_t terminated_pid;
    
    // Seed the random number generator
    srandom(time(NULL));
    
    printf("Parent Pid: %d is starting...\n", getpid());
    
    // Create first child process
    pid1 = fork();
    
    if (pid1 < 0) {
        // Fork failed
        perror("First fork failed");
        exit(1);
    } else if (pid1 == 0) {
        // First child process
        child_process();
    }
    
    // Create second child process (only in parent)
    pid2 = fork();
    
    if (pid2 < 0) {
        // Fork failed
        perror("Second fork failed");
        exit(1);
    } else if (pid2 == 0) {
        // Second child process
        child_process();
    }
    
    // Only parent reaches here
    if (pid1 > 0 && pid2 > 0) {
        printf("Parent: First child created with Pid: %d\n", pid1);
        printf("Parent: Second child created with Pid: %d\n", pid2);
        
        // Parent waits for both children to complete
        completed_children = 0;
        
        while (completed_children < 2) {
            terminated_pid = wait(&status);
            if (terminated_pid > 0) {
                printf("Child Pid: %d has completed\n", terminated_pid);
                completed_children++;
            }
        }
        
        printf("Parent: All children have completed. Exiting.\n");
    }
    
    return 0;
}
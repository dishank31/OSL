#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_PROCESSES 10
#define MAX_RESOURCES 10

// Initializations
int n, m;
int available[MAX_RESOURCES];
int max[MAX_PROCESSES][MAX_RESOURCES];
int allocation[MAX_PROCESSES][MAX_RESOURCES];
int need[MAX_PROCESSES][MAX_RESOURCES];
int safe_sequence[MAX_PROCESSES];

// To print the current state of the system
void printState() {
    printf("\n--- Current System State ---\n");
    printf("Available: [");
    for(int i=0; i<m; i++) {
        printf("%d%s", available[i], (i == m-1) ? "" : " ");
    }
    printf("]\n");

    printf("Allocation Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            printf("%d ", allocation[i][j]);
        }
        printf("\n");
    }

    printf("Need Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }
}

// Safety Algorithm
bool isSafe() {
    int work[MAX_RESOURCES];
    bool finish[MAX_PROCESSES];
    int count = 0;
    int i, j;

    for (j = 0; j < m; j++) {
        work[j] = available[j];
    }
    for (i = 0; i < n; i++) {
        finish[i] = false;
    }   

    while (count < n) {
        bool found = false;
        for (i = 0; i < n; i++) {
            if (!finish[i]) {
                bool can_satisfy = true;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        can_satisfy = false;
                        break;
                    }
                }

                if (can_satisfy) {
                    for (j = 0; j < m; j++) {
                        work[j] += allocation[i][j];
                    }
                    safe_sequence[count] = i;
                    finish[i] = true;
                    found = true;
                    count++;
                }
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

// Accepting input from users
void initializeSystem() {
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    printf("Enter the number of resource types: ");
    scanf("%d", &m);

    printf("Enter the available resources:\n");
    for (int i = 0; i < m; i++) {
        printf("Resource %c: ", 'A' + i);
        scanf("%d", &available[i]);
    }

    printf("Enter the Max matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter the Allocation matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Process P%d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &allocation[i][j]);
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }
}

// Resource-Request Algorithm
void simulateRequest() {
    int process_id;
    int request[MAX_RESOURCES];
    
    printf("Enter the process ID making the request (0 to %d): ", n - 1);
    scanf("%d", &process_id);

    printf("Enter the request vector for P%d:\n", process_id);
    for (int i = 0; i < m; i++) {
        printf("Resource %c: ", 'A' + i);
        scanf("%d", &request[i]);
    }
    
    for (int i = 0; i < m; i++) {
        if (request[i] > need[process_id][i]) {
            printf("Error: Request exceeds the maximum claim of Process P%d.\n", process_id);
            return;
        }
    }

    for (int i = 0; i < m; i++) {
        if (request[i] > available[i]) {
            printf("Process P%d must wait. Resources are not currently available.\n", process_id);
            return;
        }
    }

    int temp_available[MAX_RESOURCES];
    int temp_allocation[MAX_PROCESSES][MAX_RESOURCES];
    int temp_need[MAX_PROCESSES][MAX_RESOURCES];

    for (int i = 0; i < m; i++) {
        temp_available[i] = available[i] - request[i];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            temp_allocation[i][j] = allocation[i][j];
            temp_need[i][j] = need[i][j];
        }
    }
    for (int i = 0; i < m; i++) {
        temp_allocation[process_id][i] += request[i];
        temp_need[process_id][i] -= request[i];
    }
    
    int temp_safe_sequence[MAX_PROCESSES];
    
    if (isSafe(temp_available, temp_allocation, temp_need, temp_safe_sequence)) {
        for (int i = 0; i < m; i++) {
            available[i] = temp_available[i];
            allocation[process_id][i] = temp_allocation[process_id][i];
            need[process_id][i] = temp_need[process_id][i];
        }
        printf("Request for P%d granted. The system is still in a safe state.\n", process_id);
    } else {
        printf("Request for P%d denied. Granting this request would lead to a deadlock.\n", process_id);
    }
}

int main() {
    int choice;
    bool system_initialized = false;

    while (1) {
        printf("\n--- Banker's Algorithm Menu ---\n");
        printf("1. Initialize System State\n");
        printf("2. Check for Safety\n");
        printf("3. Simulate Resource Request\n");
        printf("4. Print Current State\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                initializeSystem();
                system_initialized = true;
                break;
            case 2:
                if (!system_initialized) {
                    printf("Please initialize the system first (Option 1).\n");
                    break;
                }
                if (isSafe()) {
                    printf("The system is in a safe state.\n");
                    printf("Safe sequence: ");
                    for (int i = 0; i < n; i++) {
                        printf("P%d ", safe_sequence[i]);
                    }
                    printf("\n");
                } else {
                    printf("The system is in an unsafe state. A deadlock may occur.\n");
                }
                break;
            case 3:
                if (!system_initialized) {
                    printf("Please initialize the system first (Option 1).\n");
                    break;
                }
                simulateRequest();
                break;
            case 4:
                if (!system_initialized) {
                    printf("Please initialize the system first (Option 1).\n");
                    break;
                }
                printState();
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

#include <stdio.h>

void printGanttChart(int n, int ST[], int BT[]) {
    int i, j;

    printf(" ");
    for(i = 0; i < n; i++) {
        for(j = 0; j < BT[i]; j++)
            printf("--");
        printf(" ");
    }
    printf("\n|");

    for(i = 0; i < n; i++) {
        for(j = 0; j < BT[i] - 1; j++)
            printf(" ");
        printf("P%d", i+1);
        for(j = 0; j < BT[i] - 1; j++)
            printf(" ");
        printf("|");
    }
    printf("\n ");

    for(i = 0; i < n; i++) {
        for(j = 0; j < BT[i]; j++)
            printf("--");
        printf(" ");
    }
    printf("\n");

    printf("0");
    for(i = 0; i < n; i++) {
        int space = BT[i];
        for(j = 0; j < space; j++)
            printf("  ");
        printf("%d", ST[i] + BT[i]);
    }
    printf("\n");
}

int main() {
    int n, i;
    int AT[20], BT[20], ST[20], CT[20], TAT[20], WT[20];
    float avgTAT = 0, avgWT = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Times:\n");
    for(i = 0; i < n; i++) {
        printf("AT[%d]: ", i);
        scanf("%d", &AT[i]);
    }

    printf("Enter Burst Times:\n");
    for(i = 0; i < n; i++) {
        printf("BT[%d]: ", i);
        scanf("%d", &BT[i]);
    }

    ST[0] = AT[0];
    CT[0] = ST[0] + BT[0];

    for(i = 1; i < n; i++) {
        if (CT[i-1] < AT[i]) {
            ST[i] = AT[i];
        } else {
            ST[i] = CT[i-1];
        }
        CT[i] = ST[i] + BT[i];
    }

    printf("\nP\tAT\tBT\tST\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
        avgTAT += TAT[i];
        avgWT += WT[i];
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i+1, AT[i], BT[i], ST[i], CT[i], TAT[i], WT[i]);
    }

    printf("\nAverage Turnaround Time: %.2f\n", avgTAT/n);
    printf("Average Waiting Time: %.2f\n\n", avgWT/n);

    printGanttChart(n, ST, BT);

    return 0;
}

#include<stdio.h>

int main()
{
    int n, f, pf=0, hit, front=0;
    printf("Enter number of pages : ");
    scanf("%d", &n);
    int p[n];
    printf("Enter page reference sequence : ");
    for(int i=0 ; i<n ; i++)
        scanf("%d", &p[i]);
    printf("Enter number of frames : ");
    scanf("%d", &f);

    int mem[f];
    for(int i=0 ; i<f ; i++) mem[i] = -1;

    printf("\nPage\tFrames\tStatus\n");
    for(int i=0 ; i<n ; i++)
    {
        hit = 0;
        for(int j=0 ; j<f ; j++)
        {
            if(mem[j] == p[i])
            {
                hit = 1;
                break;
            }
        }

        if(!hit)
        {
            mem[front] = p[i];
            front = (front + 1) % f;
            pf++; 
        }

        printf("%d\t", p[i]);
        for(int j=0 ; j<f ; j++)
        {
            if(mem[j] == -1)
                printf("- ");
            else
                printf("%d ", mem[j]);
        }
        printf("\t%s\n", hit ? "HIT" : "MISS");
    }

    printf("\nTotal page faults: %d\n", pf);
    printf("Total page hits: %d\n\n",  n-pf);
    printf("Miss ratio: %.2f\n", (float)pf/n);
    printf("Hit Ratio: %.2f\n\n", (float)(n-pf)/n);
    return 0;
}

#include <stdio.h>

int main() {
    int n, f, pf=0, hits=0;
    printf("Enter the number of pages: ");
    scanf("%d",&n);
    int p[n]; 
    printf("Enter page reference sequence: ");
    for(int i=0;i<n;i++) scanf("%d",&p[i]);
    printf("Enter number of frames: ");
    scanf("%d",&f);

    int mem[f], last[f];
    for(int i=0;i<f;i++){ mem[i]=-1; last[i]=0; }

    printf("\nPage\tFrames\t\tStatus\n");
    for(int i=0;i<n;i++)
    {
        int hit=0, pos=-1, mn=1e9;

        // hit?
        for(int j=0;j<f;j++){
            if(mem[j]==p[i])
            { 
                hit=1; hits++; last[j]=i+1; break; 
            }
        }

        // miss: choose empty else least recent
        if(!hit)
        {
            for(int j=0;j<f;j++)
            {
                if(mem[j]==-1)
                { 
                    pos=j; break; 
                }
                if(last[j]<mn)
                { 
                    mn=last[j]; 
                    pos=j; 
                }
            }
            mem[pos]=p[i]; 
            last[pos]=i+1; 
            pf++;
        }

        printf("%d\t", p[i]);
        for(int j=0;j<f;j++)
        {
            if(mem[j] == -1)
                printf("- ");
            else
                printf("%d ", mem[j]);
        }
        printf("\t%s\n", hit ? "HIT" : "MISS");
    }

    printf("\nTotal Page Faults: %d\n", pf);
    printf("Total Page Hits: %d\n\n", hits);
    printf("Hit Ratio: %.2f\n", (float)hits/n);
    printf("Miss Ratio: %.2f\n\n", (float)pf/n);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex, wrt;
int sharedvar = 84 ;
int readcount = 0;
pthread_t readers[5], writers[5];

void *reader(void *arg)
{
    sem_wait(&mutex);
    readcount++;
    if (readcount == 1)
        sem_wait(&wrt);
    sem_post(&mutex);

    printf("Reader %d is reading. Value of sharedvar = %d\n", *((int *)arg), sharedvar);
    sleep(1);

    sem_wait(&mutex);
    readcount--;
    if (readcount == 0)
        sem_post(&wrt);
    sem_post(&mutex);

    return NULL;
}

void *writer(void *arg)
{
    printf("Writer %d is trying to enter\n", *((int *)arg));
    sem_wait(&wrt);

    sharedvar++;
    printf("Writer %d changed value of sharedvar to %d\n", *((int *)arg), sharedvar);
    sleep(1);

    sem_post(&wrt);
    printf("Writer %d is out of CS\n", *((int *)arg));

    return NULL;
}

int main()
{
    int n2, i;
    printf("Enter the number of readers & writers: ");
    scanf("%d", &n2);

    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    int ids[n2];
    for (i = 0; i < n2; i++)
    {
        ids[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &ids[i]);
        pthread_create(&readers[i], NULL, reader, &ids[i]);
    }

    for (i = 0; i < n2; i++)
    {
        pthread_join(writers[i], NULL);
        pthread_join(readers[i], NULL);
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    int pipefd[2];
    pid_t pid;
    char write_msg[100];
    char read_msg[100];

    if (pipe(pipefd) == -1) 
    {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    if (pid < 0) 
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) 
    {
        close(pipefd[0]);
        printf("Enter a message: ");
        
        if (fgets(write_msg, sizeof(write_msg), stdin) == NULL) 
        {
            perror("fgets");
            close(pipefd[1]);
            exit(EXIT_FAILURE);
        }
        
        size_t len = strlen(write_msg);
        if (len > 0 && write_msg[len-1] == '\n') 
        {
            write_msg[len-1] = '\0';
        }
        
        write(pipefd[1], write_msg, strlen(write_msg) + 1);
        close(pipefd[1]);
        wait(NULL);
        printf("Parent process terminating.\n");
    } 
    else 
    {
        close(pipefd[1]);
        ssize_t n = read(pipefd[0], read_msg, sizeof(read_msg));
        
        if (n == -1) 
        {
            perror("read");
            close(pipefd[0]);
            exit(EXIT_FAILURE);
        }
        
        read_msg[n] = '\0';
        close(pipefd[0]);
        printf("Child process received message: %s\n", read_msg);
        exit(EXIT_SUCCESS);
    }

    return 0;
}


#include <stdio.h>
#define MAX 20
#define INF 9999

void printGanttChart(int n, int timeline[], int proc[]) {
    int i, j;
    printf(" ");

    for (i = 0; i < n; i++) {
        for (j = 0; j < (timeline[i+1] - timeline[i]); j++)
            printf("--");
        printf(" ");
    }
    printf("\n|");

    for (i = 0; i < n; i++) {
        int len = timeline[i+1] - timeline[i];
        for (j = 0; j < len - 1; j++)
            printf(" ");
        if (proc[i] == -1)
            printf("Idle");
        else
            printf("P%d", proc[i] + 1);
        for (j = 0; j < len - 1; j++)
            printf(" ");
        printf("|");
    }
    printf("\n ");

    for (i = 0; i < n; i++) {
        for (j = 0; j < (timeline[i+1] - timeline[i]); j++)
            printf("--");
        printf(" ");
    }
    printf("\n");

    for (i = 0; i <= n; i++) {
        printf("%d", timeline[i]);
        for (j = 0; j < (i == n ? 0 : (timeline[i+1] - timeline[i])*2 - (timeline[i] >= 10 ? 2 : 1)); j++)
            printf(" ");
    }
    printf("\n");
}

int main() {
    int n, i, completed = 0, current_time = 0;
    int AT[MAX], BT[MAX], RT[MAX], CT[MAX], TAT[MAX], WT[MAX];
    float avgTAT = 0, avgWT = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Times:\n");
    for (i = 0; i < n; i++) {
        printf("AT[%d]: ", i);
        scanf("%d", &AT[i]);
    }

    printf("Enter Burst Times:\n");
    for (i = 0; i < n; i++) {
        printf("BT[%d]: ", i);
        scanf("%d", &BT[i]);
        RT[i] = BT[i];
    }

    int timeline[1000];
    int proc[1000];
    int idx = 0;
    int last_proc = -1;

    while (completed < n) {
        int min_rt = INF;
        int shortest = -1;

        for (i = 0; i < n; i++) {
            if (AT[i] <= current_time && RT[i] > 0 && RT[i] < min_rt) {
                min_rt = RT[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            if (last_proc != -1) {
                timeline[idx] = current_time;
                proc[idx] = -1;
                idx++;
                last_proc = -1;
            }
            current_time++;
        } else {
            if (shortest != last_proc) {
                timeline[idx] = current_time;
                proc[idx] = shortest;
                idx++;
                last_proc = shortest;
            }

            RT[shortest]--;
            current_time++;

            if (RT[shortest] == 0) {
                CT[shortest] = current_time;
                completed++;
            }
        }
    }
    timeline[idx] = current_time;

    for (i = 0; i < n; i++) {
        TAT[i] = CT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
        avgTAT += TAT[i];
        avgWT += WT[i];
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, AT[i], BT[i], CT[i], TAT[i], WT[i]);
    }

    printf("\nAverage Turnaround Time: %.2f\n", avgTAT / n);
    printf("Average Waiting Time: %.2f\n\n", avgWT / n);

    printGanttChart(idx, timeline, proc);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 150000

/******** Process Data Managing Structures ********/
//strcture for process data
typedef struct Process {
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int firstRanTime;
    int completionTime;

    struct Process *next;
} Process;

//structure for ready queue
typedef struct Queue {
    Process * front;
    Process * rear;
} Queue;

/******** Queue Managing Functions ********/
void emptyQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

int isEmpty(Queue *q) {
    if (q->front == NULL && q->rear == NULL) {
        return 1;
    }
    else return 0;
}

void enqueue(Queue *q, Process *p) {
    if (p == NULL) return;

    p->next = NULL;

    if (isEmpty(q)) {
        q->front = p;
    } else {
        q->rear->next = p;
    }
    q->rear = p;
}

Process* dequeue(Queue* q) {
    if (isEmpty(q)) return NULL;

    Process* p = q->front;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    p->next = NULL;

    return p;
}

/******** Round Robin Implementation ********/
int main (int argc, char* argv[]) {
    /******** Reading Data from Input Parameters ********/
    //if there are less than 2 parameters, exit
    if (argc < 2) {
        fprintf(stdout, "Error: invalid parameter(s)\n");
        exit(EXIT_FAILURE);
    }

    FILE *fptr;
    fptr = fopen(argv[1], "r");

    //if failed to open the input file, exit
    if (!fptr) {
        fprintf(stdout, "Error: file cannot be opened\n");
        exit(EXIT_FAILURE);
    }

    //array to keep all processes
    Process *processList[MAX_PROCESSES];
    int processCount = 0;

    //while it reaches to the end of the file,
    //read data in the file and add to the process list
    int tempArrival, tempBurst;
    while (fscanf(fptr, "%d,%d", &tempArrival, &tempBurst) == 2) {
        Process *p = (Process*) malloc (sizeof(Process));

        p->arrivalTime = tempArrival;
        p->burstTime = tempBurst;
        p->remainingTime = tempBurst;
        p->firstRanTime = -1;  //it did not ran yet
        p->completionTime = -1;  //it did not ran yet
        p->next = NULL;  //next pointer will be adjusted when it is enqueued to ready queue

        processList[processCount] = p;
        processCount++;
    }

    fclose (fptr);

    //error handling: if there is no data in input file, finish the program
    if (processCount == 0) return 0;

    int quantum = 10;  //by default
    //change if it is provided in parameter
    //since argv is a string, convert it to integer by atoi()
    if (argc >= 3) {
        quantum = atoi(argv[2]);
        //if the input parameter is invalid, exit
        if (quantum <= 0) {
            fprintf(stdout, "Error: invalid parameter(s) - quantum should be an integer > 0\n");
            exit(EXIT_FAILURE);
        }
    }

    int contextSwitch = 0;  //by default
    //change if is provided in parameter
    //since argv is a string, convert it to integer by atoi()
    if (argc >= 4) {
        contextSwitch = atoi(argv[3]);
        //if the input parameter is invalid, exit
        if (contextSwitch < 0) {
            fprintf(stdout, "Error: invalid parameter(s) - context switch should be an integer >= 0\n");
            exit(EXIT_FAILURE);
        }
    }

    /******** Round Robin Main Logic Implementation ********/
    //ready queue for saving processes to run
    Queue *readyQueue = (Queue*)malloc(sizeof(readyQueue));
    emptyQueue(readyQueue);  //initialize the queue

    int doneProcessCnt = 0;
    int currentTime = 0;
    int quantumLeft = quantum;
    Process* currentProcess = NULL;
    Process* lastProcess = NULL;
    int nextIndex = 0;  //index in processList of next process

    //while all processes are completed
    while (doneProcessCnt < processCount) {
        //if current time does not meet any processes' arrival, jump current time to the nearest process's arrival time
        //this step is for saving CPU wasting time
        if (currentProcess == NULL && isEmpty(readyQueue) && nextIndex < processCount) {
            if (currentTime < processList[nextIndex]->arrivalTime) {
                currentTime = processList[nextIndex]->arrivalTime;
                //since readyQueue is empty and no new process was started right after the last process exited,
                //lastProcess become NULL and context switch will not be cost
                lastProcess = NULL;
            }
        }

        //add all processes whose arrival <= current CPU clock to the ready queue
        while (nextIndex < processCount && processList[nextIndex]->arrivalTime <= currentTime) {
            enqueue(readyQueue, processList[nextIndex]);
            nextIndex++;
        }

        //if no process are running, run the first process picked up from the ready queue
        if (currentProcess == NULL && !isEmpty(readyQueue)) {
            currentProcess = dequeue(readyQueue);
            //the new process will be started; reset the quantum
            quantumLeft = quantum;

            //add context switch if the following cases are NOT true:
            //1. the process is running for the first time at t=0 or after the CPU was idle
            //2. the process exited and no new process was started immediately after
            //3. when there is a single process in the queue
            if (lastProcess != NULL && lastProcess != currentProcess) {
                currentTime += contextSwitch;
            }

            //set current process as new last process
            lastProcess = currentProcess;

            //record first ran time to calculate response time
            if (currentProcess->firstRanTime == -1) currentProcess->firstRanTime = currentTime;
        }

        //if the process has remaining burst time and quantum, running current process
        //decrement remaining time and quantum
        if (currentProcess != NULL) {
            currentProcess->remainingTime--;
            currentTime++;
            quantumLeft--;

            //since currentTime updated, update readyQueue
            while (nextIndex < processCount && processList[nextIndex]->arrivalTime <= currentTime) {
                enqueue(readyQueue, processList[nextIndex]);
                nextIndex++;
            }

            //if the process is finished, exit the process
            //and the process is removed from the ready queue
            if (currentProcess->remainingTime == 0) {
                currentProcess->completionTime = currentTime;
                doneProcessCnt++;
                currentProcess = NULL;
            }

            //if there is no remaining quantum, pre-empt the process
            //move the process to the end of the ready queue
            else if (quantumLeft == 0) {
                enqueue(readyQueue, currentProcess);
                currentProcess = NULL;
            }
        }
    }

    /******** Result Calculation ********/
    double avgTurnaround = 0;
    double avgWaiting = 0;
    double avgResponse = 0;

    double totalTurnaround = 0;
    double totalWaiting = 0;
    double totalResponse = 0;

    //add total turnaround/waiting/response time of all processses in the list
    for (int i = 0; i < processCount; i++) {
        double turnaround = processList[i]->completionTime - processList[i]->arrivalTime;
        double waiting = turnaround - processList[i]->burstTime;
        double response = processList[i]->firstRanTime - processList[i]->arrivalTime;

        totalTurnaround += turnaround;
        totalWaiting += waiting;
        totalResponse += response;
    }

    //calculate average
    avgTurnaround = (double) totalTurnaround / processCount;
    avgWaiting = (double) totalWaiting / processCount;
    avgResponse = (double) totalResponse / processCount;

    //print output with a proper format
    printf ("%.2f %.2f %.2f\n", avgTurnaround, avgWaiting, avgResponse);

    return 0;
}

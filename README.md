# Round Robin Scheduling Simulator

This program is written in Linux Environment.

## Overview

Round robin algorithm is an CPU scheduling algorithm focused on fair distribution of CPU usage for each process.

Processes are added to the queue(in my project, it is called readyQueue) as they arrive, and the first process in the queue is run for a given quantum or until the process is finished if remaining time to finish process is less than provided quantum time.

In my program, since time flows as the process runs, I updated ready queue everytime when current time increments. 
+ If given quantum is all used or the process is done, stop the process running and switch to the next process in the ready queue.
+ If given quantum is all used BUT the process is not done yet, re-enqueue the process to the ready queue. 
+ Repeat all steps above until there is no process left to run. 

In the algorithm, there is a concept called 'context switch', which is an optional parameter for the project. Context switch is a cost of time occurs when switching from the current process to the next process to run.

My project first reads the parameter(s) input when executing the program and read the data from the file with the given filename. 

It considers each dataset as one process and determines the time when will each process arrive/first run/complete and how much time the process needs to finish itself based on provided data. Based on these time data, the program simulates the workflow of Round Robin algorithm, calculates average turnaround, waiting, and response time of all processes listed in the input file and prints out the result. 


## Installation

There is a makefile for simple compilation and execution of the program. The makefile has the targets of:
+ __make__ : make the executable file for the program called rr
+ __make clean__ : delete all the object files and executable files and possible to rebuild the project


## Usage

The executable will be run with the command: __./rr <input.txt> [quantum value] [context switch value]__

+ Arguments in square brackets([]) are optional
   - 10 for quantum and 0 for context switch at default.
   - Quantum value should be bigger than 0.
   - Context switch value should be bigger than or equal to 0.

+ <input.txt> parameter is mandatory.
   - The name of the file which has processes' arrival time and burst time data in it should be provided.
   - Input files should have two integers in each line with the format of 'arrival_time,burst_time' and only posivie values are accepted.
      + Arrival time is the amount of time takes process to arrive to the ready queue.
      + Burst time is the amount of time that a process needs to finish its job. 
   - The lines should be sorted by arrival time in ascending order. The program is under all these assumptions.  

+ The outputs are formatted as: <average_turnaround_time> <average_waiting_time> <average_response_time>
   - Turnaround time is the amount of whole time takes to finish a process after its arrival. Can be obtained by:
      + process completion time - process arrival time
   - Waiting time is the amount of time the process waits in the ready queue to be run. Can be obtained by:
      + process turnaround time - process burst time
   - Response time is the amount of time take to start a process after its arrival. Can be obtained by:
      + process first ran time - process arrival time

__Sample Inputs & Outputs__

__Sample Input 1__

input4.txt

1,11

13,20

4,35

1,1

__Sample Output 1__

./rr input4.txt

35.00 18.25 12.75

__Sample Input 2__

test1.txt

0,23

7,54

0,17

__Sample Output 2__

./rr test1.txt

68.00 36.67 7.67

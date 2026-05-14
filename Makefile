make: roundRobin.c
	gcc -std=c99 -Wall -c -o roundRobin.o roundRobin.c
	gcc -std=c99 -Wall roundRobin.o -o rr

clean:
	rm -f roundRobin.o
	rm -f rr

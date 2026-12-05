CC = cc
CFLAGS = -Wall -Wextra
PTHREAD = -pthread

all: lab7 lab8 lab9 lab10 lab11

lab7: lab7/pipe_sum lab7/chat_a lab7/chat_b

lab7/pipe_sum: lab7/pipe_sum.c
	$(CC) $(CFLAGS) lab7/pipe_sum.c -o lab7/pipe_sum

lab7/chat_a: lab7/chat_a.c
	$(CC) $(CFLAGS) lab7/chat_a.c -o lab7/chat_a

lab7/chat_b: lab7/chat_b.c
	$(CC) $(CFLAGS) lab7/chat_b.c -o lab7/chat_b

lab8: lab8/ipc_socketpair lab8/server lab8/client

lab8/ipc_socketpair: lab8/ipc_socketpair.c
	$(CC) $(CFLAGS) lab8/ipc_socketpair.c -o lab8/ipc_socketpair

lab8/server: lab8/server.c
	$(CC) $(CFLAGS) lab8/server.c -o lab8/server

lab8/client: lab8/client.c
	$(CC) $(CFLAGS) lab8/client.c -o lab8/client

lab9: lab9/strrev lab9/matmul lab9/race

lab9/strrev: lab9/strrev.c
	$(CC) $(CFLAGS) $(PTHREAD) lab9/strrev.c -o lab9/strrev

lab9/matmul: lab9/matmul.c
	$(CC) $(CFLAGS) $(PTHREAD) lab9/matmul.c -o lab9/matmul

lab9/race: lab9/race.c
	$(CC) $(CFLAGS) $(PTHREAD) lab9/race.c -o lab9/race

lab10: lab10/count lab10/barrier

lab10/count: lab10/count.c
	$(CC) $(CFLAGS) $(PTHREAD) lab10/count.c -o lab10/count

lab10/barrier: lab10/barrier.c
	$(CC) $(CFLAGS) $(PTHREAD) lab10/barrier.c -o lab10/barrier

lab11: lab11/barrier_cond lab11/rwlock_basic lab11/rwlock_writer_prio

lab11/barrier_cond: lab11/barrier_cond.c
	$(CC) $(CFLAGS) $(PTHREAD) lab11/barrier_cond.c -o lab11/barrier_cond

lab11/rwlock_basic: lab11/rwlock_basic.c
	$(CC) $(CFLAGS) $(PTHREAD) lab11/rwlock_basic.c -o lab11/rwlock_basic

lab11/rwlock_writer_prio: lab11/rwlock_writer_prio.c
	$(CC) $(CFLAGS) $(PTHREAD) lab11/rwlock_writer_prio.c -o lab11/rwlock_writer_prio

clean:
	rm -f lab7/pipe_sum lab7/chat_a lab7/chat_b lab7/fifo1 lab7/fifo2 \
	      lab8/ipc_socketpair lab8/server lab8/client \
	      lab9/strrev lab9/matmul lab9/race \
	      lab10/count lab10/barrier \
	      lab11/barrier_cond lab11/rwlock_basic lab11/rwlock_writer_prio

.PHONY: all lab7 lab8 lab9 lab10 lab11 clean

# SO Labs (Lab 7 - Lab 11) — OpenBSD

Rezolvari complete pentru laboratoarele 7, 8, 9, 10 si 11 de Sisteme de Operare, compatibile cu OpenBSD (`cc` / BSD `make`).

## 1. Copiere pe masina virtuala OpenBSD (din PowerShell)

```powershell
scp -P 2222 -r .\so-labs root@127.0.0.1:~/
```

## 2. Compilare pe OpenBSD

```sh
cd ~/so-labs
make
```

Pentru a curata executabilele:
```sh
make clean
```

## 3. Rulare exercitii

### Lab 7 — Pipes & FIFO
- **Ex 1 (pipe anonim — suma):**
  ```sh
  cd ~/so-labs/lab7
  ./pipe_sum 10 20 30 40
  ```
- **Ex 2 (chat cu 2 FIFO-uri — necesita 2 terminale/sesiuni SSH):**
  - Terminal 1: `cd ~/so-labs/lab7 && ./chat_a`
  - Terminal 2: `cd ~/so-labs/lab7 && ./chat_b`

### Lab 8 — Socket-uri & IPC
- **Ex 1 (socketpair local):**
  ```sh
  cd ~/so-labs/lab8
  ./ipc_socketpair
  ```
- **Ex 2 (TCP echo server + client — necesita 2 terminale/sesiuni SSH):**
  - Terminal 1: `cd ~/so-labs/lab8 && ./server`
  - Terminal 2: `cd ~/so-labs/lab8 && ./client`

### Lab 9 — Fire de executie (pthread)
- **Ex 1 (inversare sir):** `cd ~/so-labs/lab9 && ./strrev hello`
- **Ex 2 (inmultire matrice):** `./matmul`
- **Ex 3 (race condition):** `./race`

### Lab 10 — Sincronizare (Mutex & Semafor)
- **Ex 1 (resurse cu mutex):** `cd ~/so-labs/lab10 && ./count`
- **Ex 2 (bariera cu mutex + semafor):** `./barrier`

### Lab 11 — Variabile conditie & Read-Write locks
- **Ex 1 (bariera cu variabila conditie):** `cd ~/so-labs/lab11 && ./barrier_cond`
- **Ex 2 (cititori/scriitori cu pthread_rwlock_t):** `./rwlock_basic`
- **Ex 3 (prioritate scriitori, fara starvation):** `./rwlock_writer_prio`

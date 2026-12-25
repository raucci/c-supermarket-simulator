# Supermarket Checkout Simulator (C)

Discrete-time supermarket checkout and queue simulator developed in **C** for **Data Structures (*Estruturas de Dados*)** at **ESTGV / Polytechnic University of Viseu (UPV)**.

**Author:** Luca Ferreira Raucci (2-student academic team project)

## Data Structures & Features

- **FIFO Checkout Queues (`FILA` / `NO`):** Linked-list customer queues per active checkout counter (`CAIXA`), with dynamic linked product lists per customer (`CLIENTE -> NO_PRODUTO`).
- **Chained Hash Table (`NO_HASH *tabela[TAM_HASH]`):** 100-bucket hash index using DJB2 for average O(1) customer lookup by name across active checkout lanes (`PesquisarPessoa`).
- **Dynamic Counter Scaling (`GerirCaixasDinamicas`):** Automatically opens or closes checkout counters based on configured minimum/maximum queue lengths (`MIN_FILA`, `MAX_FILA`) and maximum wait thresholds (`MAX_ESPERA`).
- **Simulation Telemetry & Persistence:** Runs in 10-second simulation ticks (`Relogio.c`), tracks revenue, complimentary items granted when `MAX_ESPERA` is exceeded, memory footprint / unused-allocation inspection (`MostrarMemoria`, `MostrarMemoriaDesperdicada`), and exports event logs to CSV (`historico.csv`).

## Design Decisions & Limitations

- **Graceful Lane Closing:** When a counter closes, customers already queued finish checkout normally while new arrivals are blocked. Rebalancing live pointers across queues was intentionally avoided to preserve queue integrity and hash-table references.
- **No Live Manual Re-queuing:** Moving customers manually between counters mid-simulation was omitted for the same pointer-safety reasons.
- **Terminal Summary:** Event history is exported to `historico.csv`, while final session statistics are printed to stdout.

## Project Structure

- `main.c`: Simulation loop & interactive menu
- `Supermercado.h` / `Supermercado.c`: Hash table, queues, dynamic lane scaling, memory telemetry & CSV logging
- `Pessoa.h`: `PRODUTO`, `NO_PRODUTO`, `CLIENTE`, `FUNCIONARIO` definitions
- `Relogio.h` / `Relogio.c`: Simulation clock utilities
- `Uteis.h` / `Uteis.c`: Helper utilities
- `configuracao.txt`, `clientes.txt`, `produtos.txt`, `funcionarios.txt`: Input datasets & simulation parameters
- `supermarket_simulator.cbp`: Code::Blocks project file

*(The original academic PDF report was excluded from the public repository because its cover page included student IDs and teammate metadata.)*

## Build & Run

Using **Code::Blocks** (`supermarket_simulator.cbp`) or **GCC**:

```bash
gcc main.c Supermercado.c Relogio.c Uteis.c -o supermarket_sim
./supermarket_sim
```

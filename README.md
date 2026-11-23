# Supermarket Checkout Simulator (C)

Discrete-time supermarket checkout and queue simulator developed in **C** for **Data Structures (*Estruturas de Dados*)** at **ESTGV — Polytechnic University of Viseu (UPV)**.

**Authors:** Luca Ferreira Raucci (`32269`) & Afonso Figueiredo Corte Real (`32987`)

## Data Structures & Features

- **FIFO Checkout Queues (`FILA` / `NO`):** Linked-list customer queues per active checkout counter (`CAIXA`), with dynamic linked product lists per customer (`CLIENTE -> NO_PRODUTO`).
- **Chained Hash Table (`NO_HASH *tabela[TAM_HASH]`):** 100-bucket hash index for fast customer lookup by name across active checkout lanes (`PesquisarPessoa`).
- **Dynamic Counter Scaling (`GerirCaixasDinamicas`):** Automatically opens or closes checkout counters based on configured minimum/maximum queue lengths (`MIN_FILA`, `MAX_FILA`) and maximum wait thresholds (`MAX_ESPERA`).
- **Simulation Telemetry & Persistence:** Tracks simulated time (`Relogio.c`), revenue, complimentary items given after timeout thresholds, memory footprint / unused-allocation inspection (`MostrarMemoria`, `MostrarMemoriaDesperdicada`), and exports event logs to CSV (`historico.csv`).

## Project Structure

- `main.c` — Simulation loop & interactive menu
- `Supermercado.h` / `Supermercado.c` — Hash table, queues, dynamic lane scaling, memory telemetry & CSV logging
- `Pessoa.h` — `PRODUTO`, `NO_PRODUTO`, `CLIENTE`, `FUNCIONARIO` definitions
- `Relogio.h` / `Relogio.c` — Simulation clock utilities
- `Uteis.h` / `Uteis.c` — Helper utilities
- `configuracao.txt`, `clientes.txt`, `produtos.txt`, `funcionarios.txt` — Input datasets & simulation parameters
- `RelatorioED.pdf` — Academic technical report

## Build & Run

Using **Code::Blocks** (`32269_32987.cbp`) or **GCC**:

```bash
gcc main.c Supermercado.c Relogio.c Uteis.c -o supermarket_sim
./supermarket_sim
```

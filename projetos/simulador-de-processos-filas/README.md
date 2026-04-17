# Simulador de Filas de Processadores

Trabalho prático da disciplina de **Estrutura de Dados I** — FIPP/Unoeste.

Simulador visual em tempo real de escalonamento de tarefas com fila de prioridade, desenvolvido em C/C++ com interface de console.

---

## O que o programa faz

O programa lê um arquivo de tarefas (`Tarefas.txt`) e simula o processamento entre 1 e 5 processadores, configurável pelo usuário no início. A simulação avança tick a tick (1 segundo real por tick) e exibe em tempo real a tarefa em execução em cada processador, a fila de espera ordenada por prioridade, indicadores de entrada e saída, e o tempo global. Ao encerrar, exibe estatísticas completas por processador.

---

## Estrutura de arquivos

```
├── Programa.cpp   — lógica principal, interface visual e controle da simulação
├── Tad.h          — TAD da fila com prioridade
└── Tarefas.txt    — arquivo de entrada com as tarefas
```

---

## Estruturas de dados

**`TpTarefa`** — representa uma tarefa com nome, tempo de execução, prioridade e tick de chegada.

**`TpFila`** — vetor estático de até 1030 tarefas com um índice `Fim` (começa em -1). Não é uma fila FIFO comum: é mantida **sempre ordenada por prioridade** a cada inserção, de forma que `Tarefas[0]` é sempre a mais urgente.

**`TpProcessador`** — agrupa a fila, a tarefa em execução, tempo restante, flag de ocupação, flag de remoção pendente e contadores de estatísticas.

---

## Prioridade

| Valor | Tipo |
|-------|------|
| 1 | Gravação em dispositivo interno |
| 2 | Gravação em dispositivo externo |
| 3 | Leitura |
| 4 | Impressão |

Quanto menor o número, maior a urgência. Tarefas com mesma prioridade respeitam a ordem de chegada.

---

## Lógica da fila — Tad.h

### Inserção ordenada

A tarefa é inserida no final do vetor e depois empurrada para a esquerda enquanto o elemento anterior tiver prioridade maior (menos urgente), usando insertion sort inline. Ao final, a fila permanece ordenada sem nenhuma operação extra.

```c
F.Tarefas[++F.Fim] = T;
i = F.Fim - 1;

while (i >= 0 && F.Tarefas[i].Prioridade > T.Prioridade) {
    aux              = F.Tarefas[i];
    F.Tarefas[i]     = F.Tarefas[i + 1];
    F.Tarefas[i + 1] = aux;
    i--;
}
```

### Remoção

Remove sempre `Tarefas[0]` (a mais urgente) e desloca todos os elementos uma posição para a esquerda para manter `[0]` como ponto fixo de saída. Custo O(n).

---

## Lógica da simulação — Programa.cpp

A cada tick o programa:

1. Lê uma nova tarefa do arquivo se `tick == 0` ou `tick % tempEntrada == 0`
2. Insere a tarefa no processador com a **menor fila** no momento (`MenorFila`)
3. Decrementa o tempo restante de cada processador ocupado; se chegou a zero, libera e contabiliza
4. Processadores livres puxam automaticamente a próxima tarefa da própria fila
5. Redesenha a tela e aguarda 1 segundo

O intervalo de chegada começa em 4 ticks. A cada 20 ticks, se metade ou mais dos processadores estiver ociosa, o intervalo é reduzido em 1 para manter o sistema ocupado.

A simulação encerra quando o arquivo foi lido por completo, todas as filas estão vazias e nenhum processador está executando.

### Remoção dinâmica de processadores

Pelo menu de pausa é possível adicionar ou remover processadores durante a execução. Um processador removido é marcado com `Removendo = 1` e só sai efetivamente ao terminar a tarefa atual, evitando interrupção brusca.

---

## Formato do arquivo de entrada

```
NomeDaTarefa;TempoExecucao;Prioridade
```

Exemplo:
```
Gravacao em dispositivo interno;5;1
Gravacao em dispositivo externo;8;2
Leitura;4;3
Impressao;3;4
```

---

## Como compilar

O projeto usa **Dev-C++ com TDM-GCC 4.7.1 32-bit** e a biblioteca `conio2`.

Nas opções do compilador (Project > Project Options > Parameters), adicione nas opções do linker:

```
-static-libgcc -lconio
```

A biblioteca `conio2` deve estar configurada nos diretórios do compilador. O arquivo `Tarefas.txt` deve estar na mesma pasta do executável.
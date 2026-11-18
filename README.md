# CPU Explorer

CPU Explorer est un petit processeur simulé en C. Il exécute des instructions de 16 bits stockées en mémoire et fournit quatre registres généraux (`V0` à `V3`).

## Compiler et lancer

```sh
make
make run
```

Le programme d'exemple est dans `src/main.c`. Pour lancer les tests d'instructions :

```sh
make test
```

## Comment une instruction est encodée

Chaque instruction fait 16 bits, soit deux octets. Les octets sont stockés en mémoire du plus significatif au moins significatif. Le processeur lit le premier octet, puis le second.

Pour `MOV`, `ADD`, `SUB`, `DIV` et `MUL`, les bits sont répartis ainsi :

```text
15             12 11              8 7                0
+-----------------+-----------------+------------------+
| opcode (4 bits) | mode X (4 bits) | opérande NN (8 bits) |
+-----------------+-----------------+------------------+
```

L'opcode identifie l'instruction. Le champ `X` sélectionne le mode d'adressage et, selon ce mode, le registre de destination. `NN` contient une constante, un index de registre ou une adresse mémoire.

La forme générale est :

```text
instruction = (opcode << 12) | (X << 8) | NN
```

Par exemple, `MOV V0, 5` utilise l'opcode `1`, le mode `0` et la valeur `5` :

```text
0x1005 = (0x1 << 12) | (0x0 << 8) | 0x05
```

En mémoire, `0x1005` s'écrit `0x10, 0x05`.

## Instructions disponibles

L'opcode est le chiffre hexadécimal de poids fort de l'instruction.

| Opcode | Instruction | Description |
|---:|---|---|
| `0x0` | `HALT` | Arrête le processeur. L'instruction doit être exactement `0x0000`. |
| `0x1` | `MOV` | Copie une constante, un registre ou une valeur mémoire. |
| `0x2` | `ADD` | Ajoute une constante, un registre ou une valeur mémoire à un registre. |
| `0x3` | `SUB` | Soustrait une constante, un registre ou une valeur mémoire d'un registre. |
| `0x4` | `DIV` | Divise un registre par une constante, un registre ou une valeur mémoire. |
| `0x5` | `MUL` | Multiplie un registre par une constante, un registre ou une valeur mémoire. |
| `0xA` | `LOAD_IR` | Charge les 12 bits de poids faible de l'instruction dans `IR`. |

Les autres opcodes ne sont pas implémentés. Leur exécution affiche une erreur et arrête le processeur. Une division par zéro arrête également l'exécution.

### Modes de `MOV`

Pour `MOV`, le mode `X` détermine les opérandes :

| `X` | Forme | Description |
|---:|---|---|
| `0x0`–`0x3` | `MOV Vx, NN` | Charge la constante `NN` dans `Vx`. |
| `0x4`–`0x7` | `MOV Vd, Vs` | Copie `V[NN & 0x03]` dans `V[X - 4]`. |
| `0x8`–`0xB` | `MOV Vd, [NN]` | Copie l'octet `RAM[NN]` dans `V[X - 8]`. |
| `0xC`–`0xF` | `MOV [NN], Vd` | Copie `V[X - 0xC]` dans `RAM[NN]`. |

### Modes de `ADD`, `SUB`, `DIV` et `MUL`

Ces instructions utilisent les trois premiers modes. Pour `X` de `0xC` à `0xF`, elles sont invalides et arrêtent le processeur.

| `X` | Forme | Description |
|---:|---|---|
| `0x0`–`0x3` | `OP Vx, NN` | Effectue l'opération entre `Vx` et la constante `NN`, puis stocke le résultat dans `Vx`. |
| `0x4`–`0x7` | `OP Vd, Vs` | Effectue l'opération entre `V[X - 4]` et `V[NN & 0x03]`, puis stocke le résultat dans le registre de destination. |
| `0x8`–`0xB` | `OP Vd, [NN]` | Effectue l'opération entre `V[X - 8]` et l'octet `RAM[NN]`, puis stocke le résultat dans le registre de destination. |

`OP` représente `ADD`, `SUB`, `DIV` ou `MUL`. La soustraction et la division suivent l'ordre des opérandes : `Vd - opérande` et `Vd / opérande`.

### `LOAD_IR`

`LOAD_IR` utilise les 12 derniers bits comme valeur immédiate :

```text
0xA000 | immediate12
```

Par exemple, `LOAD_IR 0x123` s'encode en `0xA123` et charge `0x123` dans `IR`.

## Écrire un programme

Un programme est une suite d'octets placée dans la mémoire à partir de `CODE_START` (`0x0400`). Chaque instruction est écrite sur deux octets. Le programme doit se terminer par `HALT` (`0x00, 0x00`).

Exemples d'encodage :

| Instruction | Opcode 16 bits | Octets en mémoire |
|---|---:|---|
| `MOV V0, 5` | `0x1005` | `0x10, 0x05` |
| `MOV V1, V2` | `0x1502` | `0x15, 0x02` |
| `MOV V0, [0x0A]` | `0x180A` | `0x18, 0x0A` |
| `MOV [0x0B], V1` | `0x1D0B` | `0x1D, 0x0B` |
| `ADD V0, 3` | `0x2003` | `0x20, 0x03` |
| `SUB V1, 2` | `0x3102` | `0x31, 0x02` |
| `MUL V0, V1` | `0x2401` | `0x24, 0x01` |
| `DIV V0, 2` | `0x4002` | `0x40, 0x02` |
| `LOAD_IR 0x123` | `0xA123` | `0xA1, 0x23` |
| `HALT` | `0x0000` | `0x00, 0x00` |

Voici un programme C minimal qui charge puis exécute `MOV V0, 5`, `ADD V0, 3` et `HALT` :

```c
#include <stdint.h>
#include "../include/cpu.h"

int main(void)
{
    const uint8_t program[] = {
        0x10, 0x05, /* MOV V0, 5 */
        0x20, 0x03, /* ADD V0, 3 */
        0x00, 0x00  /* HALT */
    };

    CPU cpu;
    init_cpu(&cpu);

    for (unsigned int i = 0; i < sizeof(program); ++i) {
        cpu.ram[CODE_START + i] = program[i];
    }

    while (cpu.running) {
        cycle(&cpu);
    }

    /* V0 vaut maintenant 8. */
    return 0;
}
```

Pour modifier l'exemple fourni par le projet, remplacez les octets chargés dans `src/main.c`, puis lancez `make run`.

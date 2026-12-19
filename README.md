# Projecto Pratico: Monitor de Sensores
**Instituicao:** UNISOM - Universidade Sociotecnica de Mocambique
**Curso:** Engenharia Electronica - 1.o Ano | **Disciplina:** Programacao II
**Docente:** dr. Daniel Gimo

### Membros do Grupo:
* Chánia Eduardo Machava
* Eduardo Machava
* Jorge Zacarias

## 1. Descricao do Projecto
Sistema em linguagem C para monitorizacao de sensores de temperatura em 
laboratorio. O programa gere sensores dinamicamente atraves de lista ligada, 
recebe leituras numa fila circular, armazena os dados numa matriz horaria (24h), 
regista alarmes numa pilha LIFO e gera relatorios estatisticos.
## 2. Organizacao dos Modulos
- src/sensor.h e src/sensor.c: Lista ligada de sensores, pesquisa binaria, 
ordenacao pela media e calculo recursivo do maximo.
- src/estruturas.h e src/estruturas.c: Fila circular de leituras (FIFO), matriz 
24h (sensor x hora) e pilha de alarmes (LIFO).
- src/main.c: Interface de menu, validacao de entradas, persistencia em 
ficheiros e libertacao de memoria dinamica.
- dados/sensores.csv e dados/leituras.csv: Ficheiros CSV de teste.
- tests/testes.c: Testes unitarios com assert.
## 3. Como Compilar e Executar
### No Embarcadero Dev-C++
1. Criar um projecto de consola em C (Projeto C) na raiz do projecto.
2. Adicionar os ficheiros da pasta src/ (sensor.h, sensor.c, estruturas.h, 
estruturas.c, main.c).
3. Pressionar F11 (Compilar e Executar).
### Via Terminal (GCC)
- Programa principal: gcc src/main.c src/sensor.c src/estruturas.c -o 
monitor.exe
- Testes unitarios: gcc tests/testes.c src/sensor.c src/estruturas.c -o 
testes.exe
## 4. Complexidade das Operacoes Principais (Notacao O)
- Lista Ligada (inserir no fim, remover, listar): O(n) | Insercao no inicio: 
O(1)
- Fila Circular (enfileirar e desenfileirar leituras): O(1)
- Pilha de Alarmes (empilhar, consultar topo, retirar): O(1)
- Maximo Recursivo por Sensor (24 horas): O(H) com H = 24 -> O(1)
- Pesquisa Binaria por ID: O(log n)
- Ordenacao pela Media: O(n^2)

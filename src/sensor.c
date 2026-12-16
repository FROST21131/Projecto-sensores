#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sensor.h"
#define SEM_LEITURA -9999.0f
void inicializar_matriz(float matriz[MAX_SENSORES][HORAS_DIA]) {
 for (int i = 0; i < MAX_SENSORES; i++) {
 for (int h = 0; h < HORAS_DIA; h++) {
 matriz[i][h] = SEM_LEITURA;
 }
 }
}
Sensor* procurar_sensor_lista(Sensor *lista, int id) {
 Sensor *atual = lista;
 while (atual != NULL) {
 if (atual->id == id) return atual;
 atual = atual->prox;
 }
 return NULL;
}
Sensor* inserir_sensor(Sensor *lista, int id, const char *nome, float limite, int *prox_indice) {
 if (procurar_sensor_lista(lista, id) != NULL) {
 printf("Aviso: Sensor com ID %d ja existe.\n", id);
 return lista;
 }
 if (*prox_indice >= MAX_SENSORES) {
 printf("Erro: Limite maximo de sensores (%d) atingido.\n", MAX_SENSORES);
 return lista;
 }
 Sensor *novo = (Sensor*)malloc(sizeof(Sensor));
 if (novo == NULL) {
 perror("Erro de memoria ao alocar sensor");
 return lista;
 }
 novo->id = id;
 strncpy(novo->nome, nome, MAX_NOME - 1);
 novo->nome[MAX_NOME - 1] = '\0';
 novo->limite = limite;
 novo->indice_matriz = (*prox_indice)++;
 novo->prox = lista;
 return novo;
}
Sensor* carregar_sensores(const char *caminho, Sensor *lista, int *prox_indice) {
 FILE *f = fopen(caminho, "r");
 if (f == NULL) {
 perror("Erro ao abrir ficheiro de sensores");
 return lista;
 }
 char linha[256];
 int id;
 char nome[MAX_NOME];
 float limite;
 while (fgets(linha, sizeof(linha), f) != NULL) {
 if (sscanf(linha, "%d;%63[^;];%f", &id, nome, &limite) == 3) {
 lista = inserir_sensor(lista, id, nome, limite, prox_indice);
 }
 }
 fclose(f);
 return lista;
}
Sensor* remover_sensor(Sensor *lista, int id, int *removido) {
 *removido = 0;
 Sensor *atual = lista;
 Sensor *anterior = NULL;
 while (atual != NULL && atual->id != id) {
 anterior = atual;
 atual = atual->prox;
 }
 if (atual == NULL) return lista;
 if (anterior == NULL) {
 lista = atual->prox;
 } else {
 anterior->prox = atual->prox;
 }
 free(atual);
 *removido = 1;
 return lista;
}
void listar_sensores(Sensor *lista) {
 if (lista == NULL) {
 printf("Nenhum sensor registado.\n");
 return;
 }
 printf("\n--- LISTA DE SENSORES ---\n");
 Sensor *atual = lista;
 while (atual != NULL) {
 printf("ID: %d | Nome: %-20s | Limite: %.2f C\n", atual->id, atual->nome, atual->limite);
 atual = atual->prox;
 }
}
void libertar_sensores(Sensor *lista) {
 Sensor *atual = lista;
 while (atual != NULL) {
 Sensor *temp = atual;
 atual = atual->prox;
 free(temp);
 }
}
float max_recursivo(const float vetor[], int n) {
 if (n == 1) {
 return vetor[0];
 }
 float max_restante = max_recursivo(vetor, n - 1);
 return (vetor[n - 1] > max_restante) ? vetor[n - 1] : max_restante;
}
void calcular_estatisticas(Sensor *s, float matriz[MAX_SENSORES][HORAS_DIA], float *media, float 
*minimo, float *maximo) {
 float validos[HORAS_DIA];
 int count = 0;
 float soma = 0.0f;
 for (int h = 0; h < HORAS_DIA; h++) {
 float val = matriz[s->indice_matriz][h];
 if (val != SEM_LEITURA) {
 validos[count] = val;
 if (count == 0 || val < *minimo) {
 *minimo = val;
 }
 soma += val;
 count++;
 }
 }
 if (count == 0) {
 *media = 0.0f;
 *minimo = 0.0f;
 *maximo = 0.0f;
 } else {
 *media = soma / count;
 *maximo = max_recursivo(validos, count);
 }
}
void mostrar_estatisticas_todos(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA]) {
 if (lista == NULL) {
 printf("Nenhum sensor registado.\n");
 return;
 }
 printf("\n--- ESTATISTICAS POR SENSOR ---\n");
 Sensor *atual = lista;
 while (atual != NULL) {
 float media, min, max;
 calcular_estatisticas(atual, matriz, &media, &min, &max);
 printf("ID: %d (%s) -> Media: %.2f | Min: %.2f | Max: %.2f\n",
 atual->id, atual->nome, media, min, max);
 atual = atual->prox;
 }
}
int gerar_vetor_resumo(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], ResumoSensor **vetor) {
 int n = 0;
 Sensor *atual = lista;
 while (atual != NULL) {
 n++;
 atual = atual->prox;
 }
 if (n == 0) {
 *vetor = NULL;
 return 0;
 }
 *vetor = (ResumoSensor*)malloc(n * sizeof(ResumoSensor));
 if (*vetor == NULL) {
 perror("Erro de memoria ao criar vetor resumo");
 return 0;
 }
 atual = lista;
 for (int i = 0; i < n; i++) {
 (*vetor)[i].id = atual->id;
 strcpy((*vetor)[i].nome, atual->nome);
 (*vetor)[i].limite = atual->limite;
 calcular_estatisticas(atual, matriz, &(*vetor)[i].media, &(*vetor)[i].minimo, &(*vetor)
[i].maximo);
 atual = atual->prox;
 }
 return n;
}
void ordenar_por_id(ResumoSensor vetor[], int n) {
 for (int i = 1; i < n; i++) {
 ResumoSensor chave = vetor[i];
 int j = i - 1;
 while (j >= 0 && vetor[j].id > chave.id) {
 vetor[j + 1] = vetor[j];
 j--;
 }
 vetor[j + 1] = chave;
 }
}
int pesquisa_binaria_id(const ResumoSensor vetor[], int n, int id_procurado) {
 int esq = 0, dir = n - 1;
 while (esq <= dir) {
 int meio = esq + (dir - esq) / 2;
 if (vetor[meio].id == id_procurado) return meio;
 if (vetor[meio].id < id_procurado) esq = meio + 1;
 else dir = meio - 1;
 }
 return -1;
}
void ordenar_por_media(ResumoSensor vetor[], int n) {
 for (int i = 0; i < n - 1; i++) {
 for (int j = 0; j < n - i - 1; j++) {
 if (vetor[j].media < vetor[j + 1].media) {
 ResumoSensor temp = vetor[j];
 vetor[j] = vetor[j + 1];
 vetor[j + 1] = temp;
 }
 }
 }
}
void listar_ordenados_media(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA]) {
 ResumoSensor *vetor = NULL;
 int n = gerar_vetor_resumo(lista, matriz, &vetor);
 if (n == 0) {
 printf("Nenhum sensor para ordenar.\n");
 return;
 }
 ordenar_por_media(vetor, n);
 printf("\n--- SENSORES ORDENADOS PELA MEDIA (DECRESCENTE) ---\n");
 for (int i = 0; i < n; i++) {
 printf("%d. ID: %d | %-20s | Media: %.2f C (Min: %.2f | Max: %.2f)\n",
 i + 1, vetor[i].id, vetor[i].nome, vetor[i].media, vetor[i].minimo, vetor[i].maximo);
 }
 free(vetor);
}
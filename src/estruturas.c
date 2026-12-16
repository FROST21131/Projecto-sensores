#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estruturas.h"
void inicializar_fila(FilaCircular *f) {
 f->inicio = 0;
 f->fim = 0;
 f->quantidade = 0;
}
int fila_vazia(const FilaCircular *f) {
 return f->quantidade == 0;
}
int fila_cheia(const FilaCircular *f) {
 return f->quantidade == TAM_FILA;
}
int enfileirar_leitura(FilaCircular *f, Leitura l) {
 if (fila_cheia(f)) {
 printf("Aviso: Fila circular cheia. Leitura descartada.\n");
 return 0;
 }
 f->itens[f->fim] = l;
 f->fim = (f->fim + 1) % TAM_FILA;
 f->quantidade++;
 return 1;
}
int desenfileirar_leitura(FilaCircular *f, Leitura *l) {
 if (fila_vazia(f)) return 0;
 *l = f->itens[f->inicio];
 f->inicio = (f->inicio + 1) % TAM_FILA;
 f->quantidade--;
 return 1;
}
void carregar_leituras_fila(const char *caminho, FilaCircular *f) {
 FILE *arq = fopen(caminho, "r");
 if (arq == NULL) {
 perror("Erro ao abrir ficheiro de leituras");
 return;
 }
 char linha[256];
 Leitura l;
 int carregadas = 0;
 while (fgets(linha, sizeof(linha), arq) != NULL) {
 if (sscanf(linha, "%d;%d;%f", &l.id_sensor, &l.hora, &l.valor) == 3) {
 if (l.hora >= 0 && l.hora < HORAS_DIA) {
 if (enfileirar_leitura(f, l)) {
 carregadas++;
 }
 }
 }
 }
 fclose(arq);
 printf("%d leituras carregadas na fila circular.\n", carregadas);
}
void empilhar_alarme(Alarme **topo, int id, const char *nome, int hora, float valor, float limite) {
 Alarme *novo = (Alarme*)malloc(sizeof(Alarme));
 if (novo == NULL) {
 perror("Erro de memoria ao criar alarme");
 return;
 }
 novo->id_sensor = id;
 strncpy(novo->nome_sensor, nome, MAX_NOME - 1);
 novo->nome_sensor[MAX_NOME - 1] = '\0';
 novo->hora = hora;
 novo->valor = valor;
 novo->limite = limite;
 novo->prox = *topo;
 *topo = novo;
}
int desempilhar_alarme(Alarme **topo, Alarme *removido) {
 if (*topo == NULL) return 0;
 Alarme *temp = *topo;
 if (removido != NULL) {
 *removido = *temp;
 removido->prox = NULL;
 }
 *topo = temp->prox;
 free(temp);
 return 1;
}
int ver_topo_alarme(const Alarme *topo, Alarme *consulta) {
 if (topo == NULL) return 0;
 if (consulta != NULL) {
 *consulta = *topo;
 consulta->prox = NULL;
 }
 return 1;
}
void listar_alarmes(const Alarme *topo) {
 if (topo == NULL) {
 printf("Nenhum alarme na pilha.\n");
 return;
 }
 printf("\n--- PILHA DE ALARMES (MAIS RECENTE NO TOPO) ---\n");
 const Alarme *atual = topo;
 while (atual != NULL) {
 printf("[Sensor %d - %s] Hora: %02dh | Valor: %.2f > Limite: %.2f\n",
 atual->id_sensor, atual->nome_sensor, atual->hora, atual->valor, atual->limite);
 atual = atual->prox;
 }
}
void libertar_alarmes(Alarme **topo) {
 Alarme temp;
 while (desempilhar_alarme(topo, &temp));
}
void processar_fila_leituras(FilaCircular *f, Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], 
Alarme **topo_alarmes, const char *caminho_log) {
 if (fila_vazia(f)) {
 printf("A fila de leituras esta vazia.\n");
 return;
 }
 FILE *log = fopen(caminho_log, "a");
 if (log == NULL) {
 perror("Erro ao abrir ficheiro de log de alarmes");
 }
 Leitura l;
 int processadas = 0, alarmes_gerados = 0;
 while (desenfileirar_leitura(f, &l)) {
 Sensor *s = procurar_sensor_lista(lista, l.id_sensor);
 if (s != NULL && l.hora >= 0 && l.hora < HORAS_DIA) {
 matriz[s->indice_matriz][l.hora] = l.valor;
 processadas++;
 if (l.valor > s->limite) {
 empilhar_alarme(topo_alarmes, s->id, s->nome, l.hora, l.valor, s->limite);
 alarmes_gerados++;
 if (log != NULL) {
 fprintf(log, "ALARME | Sensor %d (%s) | Hora: %02dh | Valor: %.2f | Limite: %.2f\n",
 s->id, s->nome, l.hora, l.valor, s->limite);
 }
 }
 }
 }
 if (log != NULL) fclose(log);
 printf("Processamento concluido: %d leituras aplicadas, %d alarmes registados.\n", processadas, 
alarmes_gerados);
}
void gerar_relatorio_final(const char *caminho, Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], 
const Alarme *topo_alarmes) {
 FILE *rel = fopen(caminho, "w");
 if (rel == NULL) {
 perror("Erro ao criar relatorio.txt");
 return;
 }
 fprintf(rel, "====================================================\n");
 fprintf(rel, " RELATORIO FINAL DE MONITORIZACAO DE SENSORES \n");
 fprintf(rel, "====================================================\n\n");
 fprintf(rel, "1. ESTATISTICAS DOS SENSORES:\n");
 Sensor *s = lista;
 while (s != NULL) {
 float media, min, max;
 calcular_estatisticas(s, matriz, &media, &min, &max);
 fprintf(rel, "- ID %d (%s) | Limite: %.2f | Media: %.2f | Min: %.2f | Max: %.2f\n",
 s->id, s->nome, s->limite, media, min, max);
 s = s->prox;
 }
 fprintf(rel, "\n2. ALARMES ATIVOS NA PILHA:\n");
 if (topo_alarmes == NULL) {
 fprintf(rel, "Nenhum alarme ativo.\n");
 } else {
 const Alarme *a = topo_alarmes;
 while (a != NULL) {
 fprintf(rel, "- Sensor %d (%s) as %02dh: %.2f (Limite: %.2f)\n",
 a->id_sensor, a->nome_sensor, a->hora, a->valor, a->limite);
 a = a->prox;
 }
 }
 fclose(rel);
 printf("Relatorio guardado com sucesso em '%s'.\n", caminho);
}
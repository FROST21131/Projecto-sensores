#include <stdio.h>
#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H
#include "sensor.h"
#define TAM_FILA 100
typedef struct {
 int id_sensor;
 int hora;
 float valor;
} Leitura;
typedef struct {
 Leitura itens[TAM_FILA];
 int inicio;
 int fim;
 int quantidade;
} FilaCircular;
typedef struct Alarme {
 int id_sensor;
 char nome_sensor[MAX_NOME];
 int hora;
 float valor;
 float limite;
 struct Alarme *prox;
} Alarme;
void inicializar_fila(FilaCircular *f);
int fila_vazia(const FilaCircular *f);
int fila_cheia(const FilaCircular *f);
int enfileirar_leitura(FilaCircular *f, Leitura l);
int desenfileirar_leitura(FilaCircular *f, Leitura *l);
void carregar_leituras_fila(const char *caminho, FilaCircular *f);
void empilhar_alarme(Alarme **topo, int id, const char *nome, int hora, float valor, float limite);
int desempilhar_alarme(Alarme **topo, Alarme *removido);
int ver_topo_alarme(const Alarme *topo, Alarme *consulta);
void listar_alarmes(const Alarme *topo);
void libertar_alarmes(Alarme **topo);
void processar_fila_leituras(FilaCircular *f, Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], 
Alarme **topo_alarmes, const char *caminho_log);
void gerar_relatorio_final(const char *caminho, Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], 
const Alarme *topo_alarmes);
#endif
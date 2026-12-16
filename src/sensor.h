#include <stdio.h>
#ifndef SENSOR_H
#define SENSOR_H
#define MAX_NOME 64
#define HORAS_DIA 24
#define MAX_SENSORES 100
typedef struct Sensor {
 int id;
 char nome[MAX_NOME];
 float limite;
 int indice_matriz;
 struct Sensor *prox;
} Sensor;
typedef struct {
 int id;
 char nome[MAX_NOME];
 float limite;
 float media;
 float minimo;
 float maximo;
} ResumoSensor;
void inicializar_matriz(float matriz[MAX_SENSORES][HORAS_DIA]);
Sensor* carregar_sensores(const char *caminho, Sensor *lista, int *prox_indice);
Sensor* inserir_sensor(Sensor *lista, int id, const char *nome, float limite, int *prox_indice);
Sensor* remover_sensor(Sensor *lista, int id, int *removido);
Sensor* procurar_sensor_lista(Sensor *lista, int id);
void listar_sensores(Sensor *lista);
void libertar_sensores(Sensor *lista);
float max_recursivo(const float vetor[], int n);
void calcular_estatisticas(Sensor *s, float matriz[MAX_SENSORES][HORAS_DIA], float *media, float 
*minimo, float *maximo);
void mostrar_estatisticas_todos(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA]);
int gerar_vetor_resumo(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA], ResumoSensor **vetor);
void ordenar_por_id(ResumoSensor vetor[], int n);
int pesquisa_binaria_id(const ResumoSensor vetor[], int n, int id_procurado);
void ordenar_por_media(ResumoSensor vetor[], int n);
void listar_ordenados_media(Sensor *lista, float matriz[MAX_SENSORES][HORAS_DIA]);
#endif
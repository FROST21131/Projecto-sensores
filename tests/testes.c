#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "../src/sensor.h"
#include "../src/estruturas.h"
int main() {
 printf("A executar testes unitarios com assert...\n");
 float leituras_teste[] = {12.5f, 45.2f, 30.0f, 88.9f, 19.1f};
 float max_val = max_recursivo(leituras_teste, 5);
 assert(fabs(max_val - 88.9f) < 0.001f);
 FilaCircular f;
 inicializar_fila(&f);
 assert(fila_vazia(&f) == 1);
 Leitura l1 = {101, 10, 50.0f};
 Leitura l2 = {102, 11, 25.0f};
 assert(enfileirar_leitura(&f, l1) == 1);
 assert(enfileirar_leitura(&f, l2) == 1);
 Leitura out;
 assert(desenfileirar_leitura(&f, &out) == 1);
 assert(out.id_sensor == 101 && out.hora == 10);
 assert(desenfileirar_leitura(&f, &out) == 1);
 assert(out.id_sensor == 102 && out.hora == 11);
 assert(fila_vazia(&f) == 1);
 Alarme *topo = NULL;
 empilhar_alarme(&topo, 101, "Caldeira", 1, 90.0f, 85.0f);
 empilhar_alarme(&topo, 103, "Camara", 2, 6.0f, 4.0f);
 Alarme consulta;
 assert(ver_topo_alarme(topo, &consulta) == 1);
 assert(consulta.id_sensor == 103);
 assert(desempilhar_alarme(&topo, &consulta) == 1);
 assert(consulta.id_sensor == 103);
 assert(desempilhar_alarme(&topo, &consulta) == 1);
 assert(consulta.id_sensor == 101);
 assert(topo == NULL);
 ResumoSensor vec[3] = {
 {30, "S3", 50.0f, 15.0f, 10.0f, 20.0f},
 {10, "S1", 50.0f, 40.0f, 35.0f, 45.0f},
 {20, "S2", 50.0f, 25.0f, 20.0f, 30.0f}
 };
 ordenar_por_id(vec, 3);
 assert(pesquisa_binaria_id(vec, 3, 20) == 1);
 assert(pesquisa_binaria_id(vec, 3, 99) == -1);
 ordenar_por_media(vec, 3);
 assert(vec[0].id == 10);
 printf("TODOS OS TESTES PASSARAM COM SUCESSO!\n");
 return 0;
}
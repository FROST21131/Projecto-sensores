#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sensor.h"
#include "estruturas.h"
void limpar_buffer() {
 int c;
 while ((c = getchar()) != '\n' && c != EOF);
}
int main() {
 Sensor *lista_sensores = NULL;
 float matriz_leituras[MAX_SENSORES][HORAS_DIA];
 FilaCircular fila;
 Alarme *pilha_alarmes = NULL;
 int prox_indice = 0;
 inicializar_matriz(matriz_leituras);
 inicializar_fila(&fila);
 int opcao = -1;
 while (opcao != 0) {
 printf("\n================ MENU MONITORIZACAO ================\n");
 printf("1. Carregar sensores (dados/sensores.csv)\n");
 printf("2. Inserir novo sensor\n");
 printf("3. Remover sensor por ID\n");
 printf("4. Listar sensores\n");
 printf("5. Carregar leituras para fila (dados/leituras.csv)\n");
 printf("6. Processar fila de leituras (atualizar matriz e alarmes)\n");
 printf("7. Consultar topo da pilha de alarmes (peek)\n");
 printf("8. Retirar alarme mais recente (pop)\n");
 printf("9. Ver estatisticas por sensor (media, min, max recursivo)\n");
 printf("10. Pesquisar sensor por ID (Pesquisa Binaria)\n");
 printf("11. Listar sensores ordenados pela media\n");
 printf("12. Gerar relatorio final (relatorio.txt)\n");
 printf("0. Sair\n");
 printf("Escolha uma opcao: ");
 if (scanf("%d", &opcao) != 1) {
 printf("Entrada invalida! Digite um numero.\n");
 limpar_buffer();
 opcao = -1;
 continue;
 }
 limpar_buffer();
 switch (opcao) {
 case 1:
 lista_sensores = carregar_sensores("dados/sensores.csv", lista_sensores, 
&prox_indice);
 printf("Operacao de carregamento concluida.\n");
 break;
 case 2: {
 int id;
 char nome[MAX_NOME];
 float limite;
 printf("ID do sensor: ");
 if (scanf("%d", &id) != 1) { limpar_buffer(); printf("ID invalido.\n"); break; }
 limpar_buffer();
 printf("Nome do sensor: ");
 if (fgets(nome, sizeof(nome), stdin) != NULL) {
 nome[strcspn(nome, "\r\n")] = '\0';
 }
 printf("Limite de alarme: ");
 if (scanf("%f", &limite) != 1) { limpar_buffer(); printf("Limite invalido.\n"); 
break; }
 limpar_buffer();
 lista_sensores = inserir_sensor(lista_sensores, id, nome, limite, &prox_indice);
 break;
 }
 case 3: {
 int id, removido = 0;
 printf("ID do sensor a remover: ");
 if (scanf("%d", &id) != 1) { limpar_buffer(); printf("ID invalido.\n"); break; }
 limpar_buffer();
 lista_sensores = remover_sensor(lista_sensores, id, &removido);
 if (removido) printf("Sensor %d removido.\n", id);
 else printf("Sensor %d nao encontrado.\n", id);
 break;
 }
 case 4:
 listar_sensores(lista_sensores);
 break;
 case 5:
 carregar_leituras_fila("dados/leituras.csv", &fila);
 break;
 case 6:
 processar_fila_leituras(&fila, lista_sensores, matriz_leituras, &pilha_alarmes, 
"alarmes.log");
 break;
 case 7: {
 Alarme topo;
 if (ver_topo_alarme(pilha_alarmes, &topo)) {
 printf("TOPO DA PILHA -> Sensor %d (%s) | Hora: %02dh | Valor: %.2f > Limite: %.2f\n",
 topo.id_sensor, topo.nome_sensor, topo.hora, topo.valor, topo.limite);
 } else {
 printf("Pilha de alarmes vazia.\n");
 }
 break;
 }
 case 8: {
 Alarme rem;
 if (desempilhar_alarme(&pilha_alarmes, &rem)) {
 printf("Alarme retirado -> Sensor %d (%s) | Hora: %02dh | Valor: %.2f\n",
 rem.id_sensor, rem.nome_sensor, rem.hora, rem.valor);
 } else {
 printf("Pilha de alarmes vazia.\n");
 }
 break;
 }
 case 9:
 mostrar_estatisticas_todos(lista_sensores, matriz_leituras);
 break;
 case 10: {
 ResumoSensor *vetor = NULL;
 int n = gerar_vetor_resumo(lista_sensores, matriz_leituras, &vetor);
 if (n == 0) {
 printf("Nenhum sensor disponivel para pesquisa.\n");
 break;
 }
 int id_busca;
 printf("Digite o ID para pesquisa binaria: ");
 if (scanf("%d", &id_busca) != 1) {
 limpar_buffer();
 printf("ID invalido.\n");
 free(vetor);
 break;
 }
 limpar_buffer();
 ordenar_por_id(vetor, n);
 int idx = pesquisa_binaria_id(vetor, n, id_busca);
 if (idx != -1) {
 printf("ENCONTRADO -> ID: %d | Nome: %s | Limite: %.2f | Media: %.2f | Min: %.2f | Max: %.2f\n",
 vetor[idx].id, vetor[idx].nome, vetor[idx].limite,
 vetor[idx].media, vetor[idx].minimo, vetor[idx].maximo);
 } else {
 printf("Sensor com ID %d nao encontrado.\n", id_busca);
 }
 free(vetor);
 break;
 }
 case 11:
 listar_ordenados_media(lista_sensores, matriz_leituras);
 break;
 case 12:
 gerar_relatorio_final("relatorio.txt", lista_sensores, matriz_leituras, 
pilha_alarmes);
 break;
 case 0:
 printf("A libertar memoria e encerrar...\n");
 break;
 default:
 printf("Opcao invalida.\n");
 }
 }
 libertar_sensores(lista_sensores);
 libertar_alarmes(&pilha_alarmes);
 return 0;
}
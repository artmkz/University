#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned int codigo;
  char nome[50];
  float *nota;
  int qtdeNotas;
} Aluno;

int* novoVetor(int n, int valor) {
  int* vetor = (int*)malloc(n * sizeof(int));
  for(int i = 0; i < n; i++) {
    vetor[i] = valor;
  }
  return vetor;
}

void printVetor(int* vetor, int n) {
  printf("[");
  for(int i = 0; i < n; i++) {
    printf("%d", vetor[i]);
    if(i < n - 1) {
      printf(",");
    }
  }
  printf("]");
}

int vetor_dobraTamanho(int** vetor, int tamanho) {
  int novoTamanho = 2 * tamanho;
  int* vNovo = (int*)malloc(novoTamanho * sizeof(int));

  if(vNovo == NULL) {
    printf("Erro de alocação de memória\n");
    return -1;
  }

  for(int i = 0; i < tamanho; i++) {
    vNovo[i] = (*vetor)[i];
  }

  for(int i = tamanho; i < novoTamanho; i++) {
    vNovo[i] = 0;
  }

  free(*vetor);
  *vetor = vNovo;

  return novoTamanho;
}

Aluno* criarAluno(unsigned int codigo, char *nome, int qtdeNotas) {
  Aluno *novoAluno = (Aluno*)malloc(sizeof(Aluno));

  if(novoAluno != NULL) {
    novoAluno->codigo = codigo;
    strcpy(novoAluno->nome, nome);
    novoAluno->qtdeNotas = qtdeNotas;
    novoAluno->nota = (float*)malloc(qtdeNotas * sizeof(float));
  }

  return novoAluno;
}

void printAluno(Aluno* aluno) {
  printf("Código: %u\n", aluno->codigo);
  printf("Nome: %s\n", aluno->nome);
  printf("Notas: ");
  for(int i = 0; i < aluno->qtdeNotas; i++) {
    printf("%.2f ", aluno->nota[i]);
  }
  printf("\n");
}

char* string_clone(const char* str) {
  char* clone = (char*)malloc((strlen(str) + 1) * sizeof(char));

  if(clone != NULL) {
    strcpy(clone, str);
  }

  return clone;
}

void vetor_incrementa(int* v, int n) {
  for(int i = 0; i < n; i++) {
    v[i]++;
  }
}

void vetor_dobra(int* v, int n) {
  for(int i = 0; i < n; i++) {
    v[i] *= 2;
  }
}

int main(){
  printf("exe 1\n");

  int* v1 = novoVetor(3, -1);
  int* v2 = novoVetor(5, 9);

  printVetor(v1, 3);
  printf("\n");
  printVetor(v2, 5);
  printf("\n\n");


  printf("exe 2\n");
  int* v3 = (int*)calloc(3, sizeof(int));

  v3[0] = 2;
  v3[1] = 4;
  v3[2] = 6;

  printVetor(v3, 3);

  
  int novoTamanho = vetor_dobraTamanho(&v3, 3);
  printVetor(v3, novoTamanho);
  printf("\n\n");

  printf("exe 3\n");
  Aluno *aluno1 = criarAluno(123, "João Silva", 3);
  if(aluno1 != NULL) {
    aluno1->nota[0] = 7.5;
    aluno1->nota[1] = 8.0;
    aluno1->nota[2] = 9.0;
    printAluno(aluno1);
  }
  printf("\n");


  printf("exe 4\n");
  char str[20] = "ABC";
  char* copia = string_clone(str);
  printf("original: %s\n", str);
  printf("clonada: %s\n", copia);
  printf("\n");


  printf("exe 5\n");
  int v4[5] = {10, 20, 30, 40, 50};
  int v5[5] = {1, 2, 3, 4, 5};

  printVetor(v4, 5);
  vetor_incrementa(v4, 5);

  printVetor(v4, 5);
  printf("\n\n");

  printVetor(v5, 5);
  vetor_dobra(v5, 5);

  printVetor(v5, 5);
  printf("\n\n");

  free(v1);
  free(v2);
  free(v3);
  free(aluno1->nota);
  free(aluno1);
  free(copia);

  v1 = NULL;
  v2 = NULL;
  v3 = NULL;
  aluno1 = NULL;
  copia = NULL;


  return 0;
}
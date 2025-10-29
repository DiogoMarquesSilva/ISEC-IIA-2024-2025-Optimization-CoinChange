#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "algoritmo.h"
#include "utils.h"


// Inicializa o gerador de números aleatórios
void init_rand()
{
	srand((unsigned)time(NULL));
}

// init_data para o algoritmo evolutivo e híbrido
// Parâmetro de entrada: Nome do ficheiro com os dados do problema
// Parâmetro de saída: Estrutura com os dados do problema
// Inicializa a estrutura com os dados do problema
struct info init_data(char *filename, int mat[][2])
{
    struct info x;
    FILE *f;
    int i;
    float V_aux;
    float moedas_aux[MAX_OBJ];

    f = fopen(filename, "rt");
    if (!f)
    {
        printf("File not found\n");
        exit(1);
    }

    // Leitura dos parâmetros do problema
    fscanf(f, "%d %f", &x.numCoins, &V_aux);
    x.V = (int)(V_aux * 100);                     // Multiplica por 100 e converte para int

    for (i = 0; i < x.numCoins; i++)
    {
        fscanf(f, "%f", &moedas_aux[i]);
        x.moedas[i] = (int)(moedas_aux[i] * 100); // Multiplica por 100 e converte para int
    }

	printf("Numero de moedas: %d\n", x.numCoins);
	printf("Valor desejado: %d\n", x.V);
	printf("Moedas: ");
	for (i = 0; i < x.numCoins; i++)
		printf("%d ", x.moedas[i]);
	printf("\n");


    // Definir outros parâmetros
    x.popsize = 100;        // Exemplo de tamanho da população
    x.pm = 0.01;            // Exemplo de probabilidade de mutação
    x.pr = 0.7;             // Exemplo de probabilidade de recombinação
    x.tsize = 1;            // Exemplo de tamanho do torneio
    x.numGenerations = 5000;// Exemplo de número de gerações

    fclose(f);
    return x;
}

// flip
// Simula o lançamento de uma moeda, retornando o valor 0 ou 1
int flip()
{
	if ((((float)rand()) / RAND_MAX) < 0.5)
		return 0;
	else
		return 1;
}

// init_pop para o algoritmo evolutivo e híbrido
// Parâmetro de entrada: Estrutura com os dados do problema
// Parâmetro de saída: População inicial
// Inicializa a população inicial
pchrom init_pop(struct info d)
{
    int i, j;
    pchrom indiv;

    indiv = malloc(sizeof(chrom) * d.popsize);
    if (indiv == NULL)
    {
        printf("Erro na alocacao de memoria\n");
        exit(1);
    }

	// Itera sobre a população
    for (i = 0; i < d.popsize; i++)
    {
		// Itera sobre as moedas
        for (j = 0; j < d.numCoins; j++)
        {
            indiv[i].p[j] = random_l_h(0, (int)(d.V / d.moedas[j])); // Gera um número aleatório de moedas
        }
    }

    return indiv;
}

// get_best para o algoritmo evolutivo e híbrido
// Parâmetros de entrada: População atual (pop), estrutura com os dados do problema (d) e melhor solução encontrada
// Parâmetro de saída: Melhor solução encontrada
// Devolve a melhor solução encontrada
chrom get_best(pchrom pop, struct info d, chrom best)
{
    int i;

	// Itera sobre a população
    for (i = 0; i < d.popsize; i++)
    {
        if (best.fitness > pop[i].fitness)
            best = pop[i];
    }
    return best;
}

// Devolve um valor inteiro distribuido uniformemente entre min e max
int random_l_h(int min, int max)
{
	return min + rand() % (max-min+1);
}

// Devolve um valor real distribuido uniformemente entre 0 e 1
float rand_01()
{
	return ((float)rand())/RAND_MAX;
}

// write_best para o algoritmo evolutivo e híbrido
// Parâmetros de entrada: Melhor solução encontrada (x) e estrutura com os dados do problema (d)
// Escreve a melhor solução encontrada
void write_best(chrom x, struct info d)
{
    int i;

    printf("\nMelhor indivíduo: %4.1f\n", x.fitness);
    for (i = 0; i < d.numCoins; i++)
        printf("Moeda %d (Valor: %d): %d\n", i, d.moedas[i], x.p[i]);
}

// substitui para o algoritmo trepa colinas
// Parâmetros de entrada: Vetor a, vetor b e tamanho do vetor n
// Substitui o vetor a pelo vetor b
void substitui(int a[], int b[], int n)
{
	int i;
	for (i = 0; i < n; i++)
		a[i] = b[i];
}



// ler_instancia para o algoritmo trepa colinas
// Parâmetros de entrada: Nome do ficheiro, Número de moedas, Valor desejado e Valores das moedas
// Lê os valores das moedas e o valor desejado do ficheiro
void ler_instancia(char *nome, int *n, int *v, int **moedas) {
	FILE *f = fopen(nome, "r");
	if (!f) {
		perror("Erro ao abrir o ficheiro");
		exit(1);
	}

	double aux;

	// Leitura dos parâmetros do problema
	fscanf(f, "%d %lf", n, &aux);
	*v = (int)(aux * 100);                              // Multiplica por 100 e converte para int

	*moedas = malloc(sizeof(double) * (*n));
	if (*moedas == NULL) {
		printf("Erro ao alocar memória\n");
		fclose(f);
		exit(1);
	}

	// Lê os valores das moedas
	double *auxiliarMoedas = malloc(sizeof(double) * (*n));
	if (auxiliarMoedas == NULL) {
		printf("Erro ao alocar memória\n");
		fclose(f);
		exit(1);
	}
	for (int i = 0; i < *n; i++) {
		fscanf(f, "%lf", &auxiliarMoedas[i]);
		(*moedas)[i] = (int)(auxiliarMoedas[i] * 100);  // Multiplica por 100 e converte para int
	}
	free(auxiliarMoedas);

	fclose(f);
}

// gera_sol_inicial para o algoritmo trepa colinas
// Parâmetros de entrada: Solução, sol, Número de moedas, n
// Gera a solução inicial
void gera_sol_inicial(int *sol, int n)
{
	for (int i = 0; i < n; i++)
		sol[i] = random_l_h(0, 10); // Gera uma quantidade aleatória de cada moeda
}

// escreve_sol para o algoritmo trepa colinas
// Escreve a solução no ecrã
// Parâmetros de entrada: Solução, sol, Valores das moedas, moedas, Número de moedas, n
void escreve_sol(int *sol, int *moedas, int n) {
	printf("\nSolução atual:\n");
	int valor_total = 0; // Soma acumulada para validar a solução
	int num_moedas = 0;  // Contagem do número total de moedas

	for (int i = 0; i < n; i++) {
		if (sol[i] > 0) {
			printf("- Moeda de %d cêntimos: %d unidades\n", moedas[i], sol[i]);
			valor_total += moedas[i] * sol[i];
			num_moedas += sol[i];
		}
	}

	printf("\nValor total da solução: %d cêntimos\n", valor_total);
	printf("Número total de moedas usadas: %d\n", num_moedas);
}

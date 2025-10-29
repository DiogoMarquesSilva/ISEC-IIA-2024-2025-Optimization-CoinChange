#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "algoritmo.h"
#include "funcao.h"
#include "utils.h"

#define DEFAULT_RUNS	10

parameters param;


int main(int argc, char *argv[])
{
	char nome_fich[100]; int runs;
	//TYPES
	// 0 - trepa colinas
	// 1 - algoritmo evolutivo
	// 2 - Hibrido, pesquisa local é usada para criar as soluções da população inicial
	// 3 - Hibrido, pesquisa local é usada para refinar as soluções da última população
	param.type = 3;

	// Parâmetros do trepa colinas
	param.trepaArgs.numInter = 5000;     // Número de iterações

	// 1 - usa geravizinho1
	// 2 - usa geravizinho2
	param.trepaArgs.vizinhancas = 2;       // Método de geração de vizinhos

	// 0 - não permite custo igual
	// 1 - permite custo igual
	param.trepaArgs.custoIgual = 0;        // Permite custo igual


	// Parâmetros do algoritmo evolutivo
	param.evolutArgs.pop = 100;            // Tamanho da população
	param.evolutArgs.numGenerations = 5000;// Número de gerações

	// 1 - Recombinação com um ponto de corte
	// 2 - Recombinação com dois pontos de corte
	param.evolutArgs.recombinacao = 2;     // Método de recombinação
	param.evolutArgs.pr = 0.5;             // Probabilidade de recombinação

	// 1 - Mutaçao por substituição
	// 2 - Mutaçao por troca
	param.evolutArgs.mutacao = 2;          // Método de mutação
	param.evolutArgs.pm = 0.05;            // Probabilidade de mutação

	// 1 - Seleção por torneio
	// 2 - Seleção por torneio generalizado
	param.evolutArgs.selecao = 2;
	param.evolutArgs.tsize = 2;			   // Tamanho do torneio

	// 1 - Penalização
	// 2 - Reparação
	param.evolutArgs.tipo = 2;             // Tipo (reparação ou penalização)



	if (argc == 3)
	{
		runs = atoi(argv[2]);
		strcpy(nome_fich, argv[1]);
	}
	else if (argc == 2)
	{
		runs = DEFAULT_RUNS;
		strcpy(nome_fich, argv[1]);
	}
	else
	{
		runs = DEFAULT_RUNS;
		printf("Nome do Ficheiro: ");
		gets(nome_fich);
	}

	if (runs <= 0)
		return 0;
	if(param.type >= 1)                                     // Algoritmo evolutivo e híbrido
	{
		struct info EA_param;
		pchrom pop = NULL, parents = NULL;
		chrom best_run, best_ever;
		int gen_actual, r, i, inv;
		float mbf = 0.0;

		init_rand();    								            // Inicializa a geração dos números aleatórios
		EA_param = init_data(nome_fich, NULL);              // Inicializa a estrutura com os dados do problema
		EA_param.param = &param;
		EA_param.popsize = param.evolutArgs.pop;
		EA_param.pm = param.evolutArgs.pm;
		EA_param.pr = param.evolutArgs.pr;
		EA_param.tsize = param.evolutArgs.tsize;
		EA_param.numGenerations = param.evolutArgs.numGenerations;

		// Realiza várias repetições
		for (r = 0; r < runs; r++)
		{
			printf("\nRepeticao %d:\n", r + 1);
			pop = init_pop(EA_param);   					       // Inicializa a população inicial
			evaluate(pop, EA_param);                            // Avalia a qualidade de cada solução da população

			if(param.type == 2)                                    // Hibrido, pesquisa local é usada para criar as soluções da população inicial
				trepa_colinas_hibrido(best_run.p, &best_run.valido, EA_param, param.trepaArgs.numInter);

			gen_actual = 1;                                        // Inicializa o contador de gerações
			best_run = pop[0];                                     // Inicializa a melhor solução encontrada
			best_run = get_best(pop, EA_param, best_run);
			parents = malloc(sizeof(chrom) * EA_param.popsize);
			if (parents == NULL)
			{
				printf("Erro na alocacao de memoria\n");
				exit(1);
			}

			// Realiza o ciclo de gerações
			while (gen_actual <= EA_param.numGenerations)
			{
				// Seleciona os pais para a próxima geração
				if(param.evolutArgs.selecao == 1)
					tournament(pop, EA_param, parents);
				else
					tournament_geral(pop, EA_param, parents);

				// Aplica os operadores genéticos para gerar a nova população
				genetic_operators(parents, EA_param, pop);

				// Avalia a qualidade de cada solução da população
				evaluate(pop, EA_param);


				best_run = get_best(pop, EA_param, best_run);// Devolve a melhor solução encontrada
				gen_actual++;
			}

			if(param.type == 3)                                     // Hibrido, pesquisa local é usada para refinar as soluções da última população
				trepa_colinas_hibrido(best_run.p, &best_run.valido, EA_param, param.trepaArgs.numInter);

			// Avalia a qualidade de cada solução da população
			for (inv = 0, i = 0; i < EA_param.popsize; i++)
				if (pop[i].valido == 0)
					inv++;


			write_best(best_run, EA_param);
			printf("\nPercentagem Invalidos: %f\n", 100 * (float)inv / EA_param.popsize);
			mbf += best_run.fitness;
			if (r == 0 || best_run.fitness < best_ever.fitness)     // Guarda a melhor solução encontrada
				best_ever = best_run;

			free(parents);
			free(pop);
		}

		printf("\n\nMBF: %f\n", mbf / runs);
		printf("\nMelhor solucao encontrada\n");
		write_best(best_ever, EA_param);

	} else {                                                        // Trepa colinas
		int *moedas;
		int V;
		int n;

		ler_instancia(nome_fich, &n, &V, &moedas);            // Lê os valores das moedas e o valor desejado do ficheiro

		for (int i = 0; i < n; i++) {
			printf("Moeda %d: %d\n", i, moedas[i]);
		}
		printf("Valor desejado (V): %d\n", V);
		printf("Numero de moedas (n): %d\n", n);


		int num_iter = param.trepaArgs.numInter;
		int runs = DEFAULT_RUNS;
		int *sol, *best;
		int custo, best_custo;
		float mbf = 0.0;


		init_rand();                                                // Inicializa a geração dos números aleatórios

		sol = malloc(sizeof(int) * n);
		best = malloc(sizeof(int) * n);
		if (sol == NULL || best == NULL)
		{
			printf("Erro na alocacao de memoria");
			exit(1);
		}

		// Realiza várias repetições
		for (int k = 0; k < runs; k++)
		{

			gera_sol_inicial(sol, n);                            // Gera a solução inicial

			custo = trepa_colinas(sol, moedas, n, V, num_iter, param);

			printf("\nRepeticao %d:", k);
			escreve_sol(sol, moedas, n);
			printf("Custo final: %2d\n", custo);

			mbf += custo;                                           // Acumula o custo das soluções encontradas

			if (k == 0 || best_custo > custo)                       // Guarda a melhor solução encontrada
			{
				best_custo = custo;
				substitui(best, sol, n);
			}
		}

		printf("\n\nMBF: %f\n", mbf / runs);		            // Calcula e mostra a média dos custos de todas as melhores soluções encontradas

		printf("\nMelhor solucao encontrada\n");
		for (int i = 0; i < n; i++)
		{
			printf("Moeda %d: %d\n", moedas[i], best[i]);
		}
		printf("Custo final: %d\n", best_custo);
		// Liberta a memória usada
		free(sol);
		free(best);
		return 0;
	}
}
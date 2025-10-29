#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <stdlib.h>
#include "algoritmo.h"
#include "utils.h"
#include "funcao.h"

// Tournament
// Parâmetros de entrada: população (pop), estrutura com parâmetros (d) e pais
// Parâmetros de saída: pais
// Seleciona os pais para a próxima geração
// Seleciona entre 2 indivíduos aleatórios o melhor para ser pai
void tournament(pchrom pop, struct info d, pchrom parents)
{
	int i, x1, x2;

	// Realiza popsize torneios
	for (i = 0; i < d.popsize; i++)                           // Para cada indivíduo da população
	{
		x1 = random_l_h(0, d.popsize - 1);          // Escolhe aleatoriamente um indivíduo
		do
			x2 = random_l_h(0, d.popsize - 1);      // Escolhe aleatoriamente outro indivíduo
		while (x1 == x2);                                     // Garante que os dois indivíduos são diferentes
		if (pop[x1].fitness < pop[x2].fitness)                // Verifica qual dos dois indivíduos é o melhor
			parents[i] = pop[x1];
		else
			parents[i] = pop[x2];
	}
}

// Generalized Tournament
// Parâmetros de entrada: população (pop), estrutura com parâmetros (d) e pais
// Parâmetros de saída: pais
// Seleciona os pais para a próxima geração
// Seleciona entre tsize indivíduos aleatórios o melhor para ser pai
void tournament_geral(pchrom pop, struct info d, pchrom parents)
{
	int i, j, k, sair, best, *pos;

	pos = malloc(d.tsize * sizeof(int));
	// Realiza popsize torneios
	for (i = 0; i < d.popsize; i++)                           // Para cada indivíduo da população
	{
		best = -1;
		// Seleciona tsize soluções diferentes para entrarem em torneio de seleção
		for (j = 0; j < d.tsize; j++)                         // Para cada indivíduo do torneio
		{
			do
			{
				pos[j] = random_l_h(0, d.popsize - 1);         // Escolhe aleatoriamente um indivíduo
				// Verifica se a nova posição escolhida é igual a alguma das outras posições escolhidas
				sair = 0;
				for (k = 0; k < j; k++)
				{
					if (pos[k] == pos[j])
						sair = 1;
				}
			} while (sair);
			// Guarda a posição da melhor solução válida de todas as que entraram em torneio
			if (best == -1 || (pop[pos[j]].valido && pop[pos[j]].fitness < pop[pos[best]].fitness))
				best = j;
		}
		// Se não encontrou nenhum indivíduo válido, seleciona o melhor inválido
		if (best == -1)
		{
			for (j = 0; j < d.tsize; j++)
			{
				if (best == -1 || pop[pos[j]].fitness < pop[pos[best]].fitness)// Verifica qual dos dois indivíduos é o melhor
					best = j;
			}
		}
		parents[i] = pop[pos[best]];                                           // Guarda o melhor indivíduo
	}
	free(pos);
}

// Genetic Operators
// Parâmetros de entrada: pais, estrutura com parâmetros (d) e descendentes
// Parâmetros de saída: descendentes
// Aplica os operadores genéticos para gerar a nova população
void genetic_operators(pchrom parents, struct info d, pchrom offspring)
{
    // Verifica o método de recombinação a ser utilizado
    if(d.param->evolutArgs.recombinacao == 1)
        // Recombinação com um ponto de corte
        crossover(parents, d, offspring);
    else
        // Recombinação com dois pontos de corte
        recombinacao_dois_pontos_corte(parents, d, offspring);

    // Verifica o método de mutação a ser utilizado
    if(d.param->evolutArgs.mutacao == 1)
        // Mutação por substituição
        mutation(offspring, d);
    else
        // Mutação por troca
        mutacao_por_troca(offspring, d);
}

// Crossover
// Parâmetros de entrada: pais, estrutura com parâmetros (d) e descendentes
// Parâmetros de saída: descendentes
// Realiza a recombinação dos pais para gerar a nova geração
// Seleciona um ponto de corte aleatório e realiza a recombinação até esse ponto
void crossover(pchrom parents, struct info d, pchrom offspring)
{
    int i, j, point;

    // Itera sobre a população em pares
    for (i = 0; i < d.popsize; i += 2)
    {
        // Verifica se a recombinação deve ocorrer com base na probabilidade pr
        if (rand_01() < d.pr)
        {
            point = random_l_h(0, d.numCoins - 1);          // Escolhe aleatoriamente um ponto de corte
            // Realiza a recombinação até o ponto de corte
            for (j = 0; j < point; j++)
            {
                offspring[i].p[j] = parents[i].p[j];
                offspring[i + 1].p[j] = parents[i + 1].p[j];
            }
            // Realiza a recombinação após o ponto de corte
            for (j = point; j < d.numCoins; j++)
            {
                offspring[i].p[j] = parents[i + 1].p[j];
                offspring[i + 1].p[j] = parents[i].p[j];
            }
        }
        else
        {
            // Se a recombinação não ocorrer, copia os pais diretamente para a nova geração
            offspring[i] = parents[i];
            offspring[i + 1] = parents[i + 1];
        }
    }
}

// Two-Point Crossover
// Parâmetros de entrada: pais, estrutura com parâmetros (d) e descendentes
// Parâmetros de saída: descendentes
// Realiza a recombinação dos pais para gerar a nova geração
// Seleciona dois pontos de corte aleatórios e realiza a recombinação entre esses pontos
void recombinacao_dois_pontos_corte(pchrom parents, struct info d, pchrom offspring)
{
	int i, j, point1, point2;

	// Itera sobre a população em pares
	for (i=0; i<d.popsize; i+=2)
	{
		// Verifica se a recombinação deve ocorrer com base na probabilidade pr
		if (rand_01() < d.pr)
		{
			point1 = random_l_h(0, d.numCoins-2);       // Escolhe aleatoriamente o primeiro ponto de corte
			point2 = random_l_h(point1+1, d.numCoins-1);// Escolhe aleatoriamente o segundo ponto de corte
			// Realiza a recombinação até o primeiro ponto de corte
			for (j=0; j<point1; j++)
			{
				offspring[i].p[j] = parents[i].p[j];
				offspring[i+1].p[j] = parents[i+1].p[j];
			}
			// Realiza a recombinação entre os dois pontos de corte
			for (j=point1; j<point2; j++)
			{
				offspring[i].p[j]= parents[i+1].p[j];
				offspring[i+1].p[j] = parents[i].p[j];
			}
			// Realiza a recombinação após o segundo ponto de corte
			for (j=point2; j<d.numCoins; j++)
			{
				offspring[i].p[j] = parents[i].p[j];
				offspring[i+1].p[j] = parents[i+1].p[j];
			}
		}
		else
		{
			// Se a recombinação não ocorrer, copia os pais diretamente para a nova geração
			offspring[i] = parents[i];
			offspring[i+1] = parents[i+1];
		}
	}
}


// Mutation
// Parâmetros de entrada: descendentes, estrutura com parâmetros (d)
// Parâmetros de saída: descendentes
// Aplica a mutação aos descendentes
// Gera um número aleatório de moedas para cada indivíduo com base na probabilidade pm
void mutation(pchrom offspring, struct info d)
{
    int i, j;

	// Itera sobre a população
    for (i = 0; i < d.popsize; i++)
    {
		// Itera sobre as moedas
        for (j = 0; j < d.numCoins; j++)
        {
            if (rand_01() < d.pm)   // Verifica se a mutação deve ocorrer com base na probabilidade pm
            {
	            // Gera um número aleatório de moedas
                offspring[i].p[j] = random_l_h(0, (int)(d.V / d.moedas[j]));
            }
        }
    }
}

// Swap Mutation
// Parâmetros de entrada: descendentes, estrutura com parâmetros (d)
// Parâmetros de saída: descendentes
// Aplica a mutação por troca aos descendentes
// Troca a quantidade de duas moedas aleatórias
void mutacao_por_troca(pchrom offspring, struct info d)
{
    int i, pos1, pos2, aux;

	// Itera sobre a população
    for (i = 0; i < d.popsize; i++)
    {
        if (rand_01() < d.pm)  // Verifica se a mutação deve ocorrer com base na probabilidade pm
        {
            int attempts = 0;
            do
            {
                pos1 = random_l_h(0, d.numCoins - 1);                 // Escolhe aleatoriamente a primeira moeda
                attempts++;
            } while (offspring[i].p[pos1] == 1 && attempts < d.numCoins);       // Garante que a moeda escolhida não é nula

            attempts = 0;
            do
            {
                pos2 = random_l_h(0, d.numCoins - 1);                 // Escolhe aleatoriamente a segunda moeda
                attempts++;
            } while (offspring[i].p[pos2] == 0 && attempts < d.numCoins);       // Garante que a moeda escolhida não é nula

            if (offspring[i].p[pos1] != 1 && offspring[i].p[pos2] != 0)         // Garante que as moedas escolhidas não são nulas
            {
				// Troca a quantidade de moedas entre as duas moedas
                aux = offspring[i].p[pos1];
                offspring[i].p[pos1] = offspring[i].p[pos2];
                offspring[i].p[pos2] = aux;
            }
        }
    }
}

// gera_vizinho
// Parâmetros de entrada: solução atual (a), solução vizinha (b) e número de moedas (n)
// Parâmetros de saída: solução vizinha
// Gera uma solução vizinha a partir da solução atual
// Seleciona aleatoriamente uma moeda e altera a quantidade de moedas de forma controlada
void gera_vizinho(int a[], int b[], int n)
{
	int i, p;

	// Copia a solução atual para a solução vizinha
	for(i = 0; i < n; i++)
		b[i] = a[i];
	// Encontra aleatoriamente a posição de uma moeda
	p = random_l_h(0, n-1);
	// Altera a quantidade da moeda na posição encontrada de forma controlada
	b[p] = a[p] + random_l_h(-1, 1);
	if (b[p] < 0) b[p] = 0; // Garante que a quantidade de moedas não seja negativa
}

// gera_vizinho2
// Parâmetros de entrada: solução atual (a), solução vizinha (b) e número de moedas (n)
// Parâmetros de saída: solução vizinha
// Gera uma solução vizinha a partir da solução atual
// Seleciona aleatoriamente duas moedas diferentes e altera a quantidade de moedas de forma controlada
void gera_vizinho2(int a[], int b[], int n)
{
	int i, p1, p2;

	// Copia a solução atual para a solução vizinha
	for(i = 0; i < n; i++)
		b[i] = a[i];

	p1 = random_l_h(0, n-1);                // Encontra aleatoriamente a posição de uma moeda

	// Altera a quantidade da moeda na posição encontrada de forma controlada
	b[p1] = a[p1] + random_l_h(-1, 1);
	if (b[p1] < 0) b[p1] = 0; // Garante que a quantidade de moedas não seja negativa

	// Encontra aleatoriamente a posição de outra moeda, diferente da primeira
	do
		p2 = random_l_h(0, n-1);
	while(p2 == p1);

	// Altera a quantidade da moeda na posição encontrada de forma controlada
	b[p2] = a[p2] + random_l_h(-1, 1);
	if (b[p2] < 0) b[p2] = 0; // Garante que a quantidade de moedas não seja negativa
}

// trepa_colinas
// Parâmetros de entrada: solução inicial (sol), valores das moedas (moedas), número de moedas (n), valor desejado (V), número de iterações (num_iter) e parâmetros
// Parâmetros de saída: custo
// Gera uma solução vizinha, avalia-a e substitui a solução atual se a nova solução for melhor
int trepa_colinas(int sol[], int moedas[], int n, int V, int num_iter, parameters param)
{
	int *nova_sol, custo, custo_viz, i;

	nova_sol = malloc(sizeof(int) * n);
	if (nova_sol == NULL)
	{
		printf("Erro na alocacao de memoria");
		exit(1);
	}

	custo = calcula_fit(sol, moedas, n, V);                 // Calcula o custo da solução inicial
	for(i = 0; i < num_iter; i++)
	{
		// Gera solução vizinha
		if(param.trepaArgs.vizinhancas == 1)
			gera_vizinho(sol, nova_sol, n);
		else
			gera_vizinho2(sol, nova_sol, n);

		custo_viz = calcula_fit(nova_sol, moedas, n, V);// Calcula o custo da solução vizinha

		if(param.trepaArgs.custoIgual == 0) {
			// Verifica se a solução vizinha é melhor que a atual
			if (custo_viz < custo) {
				substitui(sol, nova_sol, n);
				custo = custo_viz;
			}
		} else {
			// Verifica se a solução vizinha é melhor ou igual à atual
			if (custo_viz <= custo)
			{
				substitui(sol, nova_sol, n);
				custo = custo_viz;
			}
		}
	}

	free(nova_sol);
	return custo;
}

// trepa_colinas_hibrido
// Parâmetros de entrada: solução inicial (sol), valores das moedas (moedas), estrutura com parâmetros (d) e número de iterações (num_iter)
// Parâmetros de saída: custo
// Gera uma solução vizinha, avalia-a e substitui a solução atual se a nova solução for melhor
int trepa_colinas_hibrido(int sol[], int *v, struct info d, int num_iter)
{
    int *nova_sol, custo, custo_viz, i;

    nova_sol = malloc(sizeof(int) * d.numCoins);
    if (nova_sol == NULL)
    {
        printf("Erro na alocacao de memoria");
        exit(1);
    }

	// Calcula o custo da solução inicial
	if(d.param->evolutArgs.tipo == 1)
		custo = eval_individual_penalizado(sol, d, v);
	else
		custo = eval_individual_reparado(sol, d, v);

    for(i = 0; i < num_iter; i++)
    {

	    // Gera solução vizinha
		if(d.param->trepaArgs.vizinhancas == 1)
			gera_vizinho(sol, nova_sol, d.numCoins);
		else
            gera_vizinho2(sol, nova_sol, d.numCoins);

	    // Calcula o custo da solução vizinha
	    if(d.param->evolutArgs.tipo == 1)
		    custo_viz = eval_individual_penalizado(nova_sol, d, v);
	    else
		    custo_viz = eval_individual_reparado(nova_sol, d, v);

	    if(d.param->trepaArgs.custoIgual == 0) {
		    // Verifica se a solução vizinha é melhor que a atual
		    if (custo_viz < custo) {
			    substitui(sol, nova_sol, d.numCoins);
			    custo = custo_viz;
		    }
	    } else {
		    // Verifica se a solução vizinha é melhor ou igual à atual
		    if (custo_viz <= custo)
		    {
			    substitui(sol, nova_sol, d.numCoins);
			    custo = custo_viz;
		    }
	    }
    }

    free(nova_sol);
    return custo;
}
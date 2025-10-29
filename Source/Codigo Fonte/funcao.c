#define _CRT_SECURE_NO_WARNINGS 1
#include "algoritmo.h"
#include "funcao.h"
#include "math.h"
#include "utils.h"

// eval_individual_penalizado
// Parâmetros de entrada: solução (sol), estrutura com parâmetros (d) e número de objetos válidos (v)
// Parâmetros de saída: qualidade da solução (se o valor total for excedido, devolve uma penalização)
// Calcula a qualidade de uma solução com penalização

// Se o valor total for igual ao valor desejado, devolve o número de moedas
// Se o valor total for diferente do valor desejado, devolve o número de moedas mais a diferença entre o valor total e o valor desejado
int eval_individual_penalizado(int sol[], struct info d, int *v)
{
    int total_moedas = 0;
    int valor_total = 0;

	// Calcula o total de moedas e o valor total
    for (int i = 0; i < d.numCoins; i++)
    {
        total_moedas += sol[i];
        valor_total += sol[i] * d.moedas[i];
    }

	// Verifica se o valor total é igual ao valor desejado
    if (valor_total == d.V)
    {
        *v = 1; // Solução válida
        return total_moedas;
    }
    else
    {
        *v = 0; // Solução inválida
        return total_moedas + abs(d.V - valor_total); // Penaliza soluções inválidas
    }
}

// eval_individual_reparado
// Parâmetros de entrada: solução (sol), estrutura com parâmetros (d) e número de objetos válidos (v)
// Parâmetros de saída: qualidade da solução (se o valor total for excedido, devolve uma penalização)
// Calcula a qualidade de uma solução com reparação

// Se o valor total for igual ao valor desejado, devolve o número de moedas
// Se o valor total for diferente do valor desejado, ajusta a solução até que o valor total seja igual ao valor desejado
int eval_individual_reparado(int sol[], struct info d, int *v)
{
    int total_moedas = 0;
    int valor_total = 0;

    // Calcula o total de moedas e o valor total
    for (int i = 0; i < d.numCoins; i++)
    {
        total_moedas += sol[i];
        valor_total += sol[i] * d.moedas[i];
    }

    // Processo de reparação
	while (valor_total > d.V || valor_total < d.V)
	{

	    if (valor_total > d.V)              // Se o valor total for superior ao valor desejado
	    {
	        int i = random_l_h(0, d.numCoins - 1);  // Escolhe uma moeda aleatoriamente

	        // Remove uma moeda da solução e ajusta os somatórios do valor total e do número de moedas
	        if (sol[i] > 0)
	        {
	            sol[i]--;
	            total_moedas--;
	            valor_total -= d.moedas[i];
	        }
	    }
	    else                                // Se o valor total for inferior ao valor desejado
	    {
	        int i = random_l_h(0, d.numCoins - 1);  // Escolhe uma moeda aleatoriamente

	        // Adiciona uma moeda à solução e ajusta os somatórios do valor total e do número de moedas
	        sol[i]++;
	        total_moedas++;
	        valor_total += d.moedas[i];
	    }
	}


        *v = 1; // Solução válida
        return total_moedas;
}

// evaluate
// Parâmetros de entrada: população (pop) e estrutura com parâmetros (d)
// Parâmetros de saída: atualiza a qualidade de cada solução da população
// Avalia a qualidade de cada solução da população
void evaluate(pchrom pop, struct info d)
{
    for (int i = 0; i < d.popsize; i++)
    {
		if(d.param->evolutArgs.tipo == 1)
            pop[i].fitness = eval_individual_penalizado(pop[i].p, d, &pop[i].valido);
	    else
			pop[i].fitness = eval_individual_reparado(pop[i].p, d, &pop[i].valido);
    }
}


// calcula_fit
// Parâmetros de entrada: solução (sol), valores das moedas (moedas), número de moedas (n) e valor desejado (V)
// Parâmetros de saída: qualidade da solução
// Calcula a qualidade de uma solução com penalização

// Se o valor total for igual ao valor desejado, devolve o número de moedas
// Se o valor total for diferente do valor desejado, devolve o número de moedas mais a diferença entre o valor total e o valor desejado
int calcula_fit(int sol[], int moedas[], int n, int V)
{
	int total_moedas = 0;
	int valor_total = 0;

	// Calcula o total de moedas e o valor total
	for (int i = 0; i < n; i++)
	{
		total_moedas += sol[i];
		valor_total += sol[i] * moedas[i];
	}

	// Verifica se o valor total é igual ao valor desejado
	if (valor_total == V)
	{
		return total_moedas;
	}
	else
	{
		return total_moedas + abs(V - valor_total); // Penaliza soluções inválidas
	}
}

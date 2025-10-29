#define MAX_OBJ 1000	// Numero maximo de objectos

typedef struct {
	int numInter;		// Número de iterações
	int vizinhancas;	// Número de vizinhanças
	int custoIgual;		// Permitir custo igual
} trepaARGS;

typedef struct {
	int pop;		    // Tamanho da população
	int numGenerations; // Número de gerações
	int recombinacao;	// Metodo de recombinacao
	float pr;	        // Probabilidade de recombinação
	int mutacao;        // Metodo de mutação
	float pm;		    // Probabilidade de mutação
	int selecao;        // Metodo de seleção
	int tipo;		    // Tipo (reparação ou penalização)
	int tsize;		    // Tamanho do torneio

} evolutARGS;

typedef struct {
	//TYPES
	// 0 - trepa colinas
	// 1 - algoritmo evolutivo
	// 2 - Hibrido, pesquisa local é usada para criar as soluções da população inicial
	// 3 - Hibrido, pesquisa local é usada para refinar as soluções da última população
	int type;
	trepaARGS trepaArgs;
	evolutARGS evolutArgs;
} parameters;

// EStrutura para armazenar parametros
struct info
{
    int popsize;       // Tamanho da população
    float pm;          // Probabilidade de mutação
    float pr;          // Probabilidade de recombinação
    int tsize;         // Tamanho do torneio para seleção do pai da próxima geração
    float ro;          // Constante para avaliação com penalização
    int numCoins;      // Número de moedas
    int numGenerations;// Número de gerações
    int V;             // Valor desejado
    int moedas[MAX_OBJ]; // Valores das moedas
	parameters *param;
};

// Individuo (solução)
typedef struct individual chrom, *pchrom;

// Individuo (solução)
typedef struct individual chrom, *pchrom;

struct individual
{
    // Solução (número de moedas de cada tipo)
    int p[MAX_OBJ];
    // Valor da qualidade da solução
    float fitness;
    // 1 se for uma solução válida e 0 se não for
    int valido;
};

void tournament(pchrom pop, struct info d, pchrom parents);

void tournament_geral(pchrom pop, struct info d, pchrom parents);

void genetic_operators(pchrom parents, struct info d, pchrom offspring);

void crossover(pchrom parents, struct info d, pchrom offspring);

void recombinacao_dois_pontos_corte(pchrom parents, struct info d, pchrom offspring);

void mutation(pchrom offspring,struct info d);

void mutacao_por_troca(pchrom offspring, struct info d);

int trepa_colinas(int sol[], int moedas[], int n, int V, int num_iter, parameters param);

int trepa_colinas_hibrido(int sol[], int *v, struct info d, int num_iter);
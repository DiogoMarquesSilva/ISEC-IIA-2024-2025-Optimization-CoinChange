struct info init_data(char *s, int mat[][2]);

pchrom init_pop(struct info d);

void print_pop(pchrom pop, struct info d);

chrom get_best(pchrom pop, struct info d, chrom best);

void write_best(chrom x, struct info d);

void init_rand();

int random_l_h(int min, int max);

float rand_01();

int flip();

void substitui(int a[], int b[], int n);

void ler_instancia(char *nome, int *n, int *v, int **moedas);
void gera_sol_inicial(int *sol, int v);
void escreve_sol(int *sol, int *moedas, int n);


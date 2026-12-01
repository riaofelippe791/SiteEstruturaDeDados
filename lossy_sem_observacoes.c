#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>

#define MAX_ENTRADAS 20000   
#define MAX_ITENS 10000      

typedef struct {
    int item;
    long freq;    
    long delta;   
} Entrada;

Entrada tabela[MAX_ENTRADAS];   
int qtd = 0;                    
int pico = 0;                   
long N = 0;                     
long largura;                   
double epsilon;

void inicializa(double eps) {
    epsilon = eps;
    largura = (long) ceil(1.0 / eps);
    qtd = 0;
    pico = 0;
    N = 0;
}

int procura(int item) {
    for (int i = 0; i < qtd; i++) {
        if (tabela[i].item == item) {
            return i;
        }
    }
    return -1;
}

void poda(long balde) {
    int j = 0;   
    for (int i = 0; i < qtd; i++) {
        if (tabela[i].freq + tabela[i].delta > balde) {
            tabela[j] = tabela[i];
            j++;
        }
    }
    qtd = j;
}

void processa(int item) {
    N++;
    long balde = (long) ceil((double) N / largura);   

    int pos = procura(item);
    if (pos != -1) {
        tabela[pos].freq++;               
    } else {
        if (qtd == MAX_ENTRADAS) {
            printf("Erro: tabela cheia\n");
            exit(1);
        }
        tabela[qtd].item = item;          
        tabela[qtd].freq = 1;
        tabela[qtd].delta = balde - 1;
        qtd++;
        if (qtd > pico) {
            pico = qtd;
        }
    }

    if (N % largura == 0) {               
        poda(balde);
    }
}

void ordena() {
    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - 1 - i; j++) {
            if (tabela[j].freq < tabela[j + 1].freq) {
                Entrada aux = tabela[j];
                tabela[j] = tabela[j + 1];
                tabela[j + 1] = aux;
            }
        }
    }
}

long real[MAX_ITENS];   

int gera_item() {
    double u = rand() / (RAND_MAX + 1.0);
    return (int) (pow(u, 3.0) * MAX_ITENS);
}

void roda_stream(long total, double eps) {
    memset(real, 0, sizeof(real));
    inicializa(eps);
    for (long t = 0; t < total; t++) {
        int x = gera_item();
        real[x]++;
        processa(x);
    }
}

void demo() {
    double eps = 0.001, s = 0.01;
    srand(42);
    roda_stream(1000000, eps);

    int distintos = 0;
    for (int i = 0; i < MAX_ITENS; i++) {
        if (real[i] > 0) distintos++;
    }
    printf("N=%ld  w=%ld  pico=%d entradas (%.1f KB)  distintos=%d\n",
           N, largura, pico, pico * sizeof(Entrada) / 1024.0, distintos);

    ordena();
    printf("itens com frequencia >= %.0f%%:\n", s * 100);
    printf("  item        f     real   f+eps*N\n");
    for (int i = 0; i < qtd; i++) {
        if (tabela[i].freq >= (s - eps) * N) {
            printf("  %4d %9ld %8ld %9.0f\n", tabela[i].item, tabela[i].freq,
                   real[tabela[i].item], tabela[i].freq + eps * N);
        }
    }
}

void teste1() {
    inicializa(0.5);
    processa('a');
    processa('b');
    assert(qtd == 0);       
    processa('a');          
    assert(qtd == 1);
    assert(tabela[0].freq == 1 && tabela[0].delta == 1);
    printf("teste1 OK (poda e delta)\n");
}

void teste2() {
    char *s = "aaabaaab";
    inicializa(0.25);
    for (int i = 0; s[i] != '\0'; i++) {
        processa(s[i]);
    }
    assert(qtd == 1);
    assert(tabela[0].item == 'a' && tabela[0].freq == 6);
    printf("teste2 OK (item frequente sobrevive)\n");
}

void teste3() {
    long total = 200000;
    double eps = 0.001, s = 0.01;
    srand(7);
    roda_stream(total, eps);

    for (int x = 0; x < MAX_ITENS; x++) {
        int pos = procura(x);
        if (pos != -1) {
            assert(tabela[pos].freq <= real[x]);                  
            assert(real[x] <= tabela[pos].freq + eps * total);    
        } else {
            assert(real[x] <= eps * total);                       
        }
        if (real[x] >= s * total) {                               
            assert(pos != -1);
            assert(tabela[pos].freq >= (s - eps) * total);
        }
    }

    double limite = (1.0 / eps) * (log(eps * total) + 1.0);
    printf("  pico medido = %d entradas, limite teorico ~ %.0f\n", pico, limite);
    assert(pico <= limite);
    printf("teste3 OK (garantias do artigo)\n");
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "teste") == 0) {
        teste1();
        teste2();
        teste3();
        printf("todos os testes passaram\n");
    } else {
        demo();
    }
    return 0;
}

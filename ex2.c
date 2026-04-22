#include <stdio.h>
#include <stdlib.h>

// Variável global que rasteira posição atual
char *entrada;

void A();
void B();
void C();
void D();

void D() {
    if (*entrada == 'd') {
        entrada++;
        if (*entrada == 'a') {
            entrada++;
        } else {
            printf("\nerro em D (esperava 'a')\n");
            exit(1);
        }
    } else {
        printf("\nerro em D (esperava 'd')\n");
        exit(1);
    }
}

void C() {
    // Regra: C -> aA | ε
    if (*entrada == 'a') {
        entrada++; 
        A();      
    } 
    // Se não for 'a', só podemos derivar ε se o caractere atual for 'b'.
    else if (*entrada == 'b') {
        // C deriva ε (vazio), não consome a entrada pois o 'b' será consumido por A()
    } 
    else {
        printf("\nerro em C (esperava 'a' ou 'b')\n");
        exit(1);
    }
}

void B() {
    // Regra: B -> cC | eD
    switch (*entrada) {
        case 'c':
            entrada++; 
            C();       
            break;
        case 'e':
            entrada++; 
            D();       
            break;
        default:
            printf("\nerro em B (esperava 'c' ou 'e')\n");
            exit(1);
    }
}

void A() {
    // Regra: A -> bBb
    if (*entrada == 'b') {
        entrada++; 
        B();       
        
        if (*entrada == 'b') {
            entrada++; 
        } else {
            printf("\nerro em A (esperava 'b' final)\n");
            exit(1);
        }
    } else {
        printf("\nerro em A (esperava 'b' inicial)\n");
        exit(1);
    }
}

int main() {
    char str[100];
    
    printf("Digite a sentenca: ");
    // para prever um overflow no buffer.
    scanf("%99s", str);
    
    entrada = str; 
    
    printf("analisando a entrada: %s\n", entrada);
    
    A(); // Símbolo inicial da gramática é A
    
    //A palavra pertence à linguagem, se não ele retorna um print com erro.
    if (*entrada == '\0') {
        printf("\npalavra pertence a gramatica.\n");
    } else {
        printf("\nerro: entrada nao consumida totalmente.\n");
    }
        
    printf("\nfim de programa.\n");
    return 0;
}
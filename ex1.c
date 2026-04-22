#include <stdio.h>
#include <stdlib.h>

// Variável global 
char *entrada;

void E();

void E() {
    // Regra: E -> +EE | *EE | a | b
    
    if (*entrada == '+') {
        entrada++; // usa o '+'
        E();       
        E();       
    } 
    else if (*entrada == '*') {
        entrada++; // usa o '*'
        E();       
        E();       
    } 
    else if (*entrada == 'a') {
        entrada++; // usa o 'a'
    } 
    else if (*entrada == 'b') {
        entrada++; // usa o 'b'
    } 
    else {
        // Se não for nenhum dos terminais esperados, é um erro sintático
        printf("\nerro em E (esperava '+', '*', 'a' ou 'b')\n");
        exit(1);
    }
}

int main() {
    char str[100];
    
    printf("Digite a sentenca (notacao prefixa): ");
    // essa porra aqui que previne overflow
    scanf("%99s", str);
    
    entrada = str;
    
    printf("analisando a entrada: %s\n", entrada);
    
    E(); // Símbolo inicial da gramática

    // Se a função E() terminou de rodar e o ponteiro chegou no 0, a palavra está ok
    if (*entrada == '\0') {
        printf("\npalavra pertence a gramatica.\n");
    } else {
        printf("\nerro: entrada nao consumida totalmente.\n");
    }
        
    printf("\nfim de programa.\n");
    return 0;
}
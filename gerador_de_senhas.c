#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TAM 128

/* Lê uma resposta s/n do usuário */
int perguntar(const char *msg) {
    char resp[16];

    while (1) {
        printf("%s (s/n): ", msg);
        if (fgets(resp, sizeof(resp), stdin) == NULL) {
            return 0;
        }
        if (resp[0] == 's' || resp[0] == 'S') return 1;
        if (resp[0] == 'n' || resp[0] == 'N') return 0;
        printf("Resposta inválida. Digite 's' ou 'n'.\n");
    }
}

/* Lê um inteiro dentro de um intervalo */
int ler_tamanho(int min, int max) {
    char linha[32];
    int valor;

    while (1) {
        printf("Tamanho da senha (%d a %d): ", min, max);
        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return min;
        }
        if (sscanf(linha, "%d", &valor) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("Valor inválido. Tente novamente.\n");
    }
}

int main(void) {
    const char minusculas[] = "abcdefghijklmnopqrstuvwxyz";
    const char maiusculas[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char numeros[]    = "0123456789";
    const char simbolos[]   = "!@#$%&*()-_=+[]{};:,.<>?";

    char conjunto[128] = "";
    char senha[MAX_TAM + 1];
    int tamanho, usar_maiusc, usar_num, usar_simb;
    int i, qtd_conjuntos = 0;

    srand((unsigned int) time(NULL));

    printf("=== GERADOR DE SENHAS ===\n\n");

    tamanho = ler_tamanho(4, MAX_TAM);
    usar_maiusc = perguntar("Incluir letras maiusculas?");
    usar_num    = perguntar("Incluir numeros?");
    usar_simb   = perguntar("Incluir simbolos?");

    /* Monta o conjunto de caracteres (minúsculas sempre incluídas) */
    strcpy(conjunto, minusculas);
    qtd_conjuntos = 1;

    if (usar_maiusc) { strcat(conjunto, maiusculas); qtd_conjuntos++; }
    if (usar_num)    { strcat(conjunto, numeros);    qtd_conjuntos++; }
    if (usar_simb)   { strcat(conjunto, simbolos);   qtd_conjuntos++; }

    int pos = 0;

    /* Garante pelo menos um caractere de cada tipo escolhido */
    senha[pos++] = minusculas[rand() % strlen(minusculas)];
    if (usar_maiusc) senha[pos++] = maiusculas[rand() % strlen(maiusculas)];
    if (usar_num)    senha[pos++] = numeros[rand() % strlen(numeros)];
    if (usar_simb)   senha[pos++] = simbolos[rand() % strlen(simbolos)];

    /* Preenche o restante com caracteres aleatórios do conjunto */
    int tam_conjunto = (int) strlen(conjunto);
    while (pos < tamanho) {
        senha[pos++] = conjunto[rand() % tam_conjunto];
    }

    /* Embaralha (Fisher-Yates) para que os obrigatórios não fiquem no início */
    for (i = tamanho - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char tmp = senha[i];
        senha[i] = senha[j];
        senha[j] = tmp;
    }

    senha[tamanho] = '\0';

    printf("\nSenha gerada: %s\n", senha);

    return 0;
}
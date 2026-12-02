#include <stdio.h>
#include <math.h>

// Função que calcula o IMC de acordo com a fórmula
float calcularIMC(float peso, float altura) {
    return peso / (altura * altura);  
}

// Função que exibe a classificação de acordo com o valor do IMC
void classificarIMC(float imc) {
    if (imc < 18.5) {
        printf("Classificacao: Abaixo do peso\n");
    } else if (imc < 25.0) {
        printf("Classificacao: Peso normal\n");
    } else if (imc < 30.0) {
        printf("Classificacao: Sobrepeso\n");
    } else if (imc < 35.0) {
        printf("Classificacao: Obesidade grau I\n");
    } else if (imc < 40.0) {
        printf("Classificacao: Obesidade grau II\n");
    } else {
        printf("Classificacao: Obesidade grau III\n");
    }
}

int main() {
    float peso, altura, imc;  

    printf("Digite seu peso (em kg): ");
    scanf("%f", &peso);

    printf("Digite sua altura (em metros): ");
    scanf("%f", &altura);

    // Validação de dados, garante que o peso e altura são maiores que zero
    if (peso <= 0 || altura <= 0) {
        printf("Valores invalidos! Peso e altura devem ser maiores que zero.\n");
        return 1; 
    }

    // Chama a função para calcular o IMC
    imc = calcularIMC(peso, altura);

    // Exibe o resultado com duas casas decimais
    printf("\nSeu IMC e: %.2f\n", imc);

    // Chama a função para mostrar a classificação
    classificarIMC(imc);

    return 0;  
}
#include <stdio.h>   // Biblioteca padrão de entrada e saída. Permite usar funções como printf(), scanf(), fgets(), etc.
#include <stdlib.h>  // Biblioteca para funções utilitárias como conversão de tipos (atoi()), alocação de memória, controle de processos, etc.
#include <string.h>  // Biblioteca para manipulação de strings. Permite usar strlen(), strcpy(), strcmp(), strcspn(), etc.
#include <ctype.h>   // Biblioteca para verificação e manipulação de caracteres. Permite usar isdigit(), isalpha(), tolower(), etc.

int main() {
    float peso, altura, imc;
    char continuar, nome[100], sexo[10];
    int idade, opcaoSexo, valido;
    char idadeStr[10]; // <- usado para validar entrada da idade como string

    float somaIMC = 0;       // Acumula os IMCs para calcular a média
    int totalUsuarios = 0;   // Conta quantos usuários foram processados

    printf("=================================\n");
    printf("=========CALCULADORA IMC=========\n");
    printf("=================================\n");

    // Entrada de dados
    // A entrada de dados deve-se usar "SEMPRE PONTO NO LUGAR DE VIRGÚLA"
    do {
        // Menu adicional para dados pessoais
        printf("\nDigite seu nome: ");
        fgets(nome, sizeof(nome), stdin); // Lê nome com espaços
        nome[strcspn(nome, "\n")] = '\0'; // Remove o \n que vem junto com o Enter

        // Validação da idade para aceitar apenas números
        do {
            valido = 1;
            printf("Digite sua idade (Só números): ");
            fgets(idadeStr, sizeof(idadeStr), stdin); // Lê linha completa
            idadeStr[strcspn(idadeStr, "\n")] = '\0'; // Remove o \n que vem junto com o Enter

            // Verifica se todos os caracteres são dígitos
            // isdigit() retorna verdadeiro se o caractere for um número de 0 a 9
            for (int i = 0; i < strlen(idadeStr); i++) {
                if (!isdigit(idadeStr[i])) {
                    valido = 0;
                    break; // Interrompe o loop se encontrar caractere inválido
                }
            }

            // strlen(idadeStr) == 0 evita que o usuário apenas aperte Enter
            if (!valido || strlen(idadeStr) == 0) {
                printf("=====================================================\n");
                printf("Entrada inválida! Digite apenas números para a idade.\n");
                printf("=====================================================\n");
            }
        } while (!valido || strlen(idadeStr) == 0);

        idade = atoi(idadeStr); // Converte string para inteiro. Ex: "25" vira 25

        // Menu de seleção para sexo
        do {
            printf("Qual o seu sexo:\n");
            printf("[1] Homem\n");
            printf("[2] Mulher\n");
            printf("Escolha uma opção (1 ou 2): ");
            scanf("%d", &opcaoSexo);

            if (opcaoSexo == 1) {
                sprintf(sexo, "Homem");
            } else if (opcaoSexo == 2) {
                sprintf(sexo, "Mulher");
            } else {
                printf("=================================================================\n");
                printf("Opção inválida. Por favor, escolha 1 para HOMEM ou 2 para MULHER.\n");
                printf("=================================================================\n");
            }
        } while (opcaoSexo != 1 && opcaoSexo != 2);

        // Limpa o buffer antes de ler float
        getchar(); // <- Limpa o \n deixado pelo scanf anterior

        printf("Digite o seu Peso em KG (Use ponto): "); 
        scanf("%f", &peso);

        printf("Digite sua Altura em metros: "); 
        scanf("%f", &altura);

        // Verifica se a altura parece estar em centímetros
        if (altura > 3.0) {
            altura = altura / 100; // Converte para metros
        }

        // Fórmula para calcular o IMC: peso dividido pela altura ao quadrado
        imc = peso / (altura * altura);

        somaIMC += imc;          // Soma o IMC atual
        totalUsuarios++;         // Conta mais um usuário

        // Aqui exibe o resultado:
        printf("\n========= RESULTADO =========\n");
        printf("Nome: %s\n", nome);
        printf("Sexo: %s\n", sexo);
        printf("Idade: %d anos\n", idade);
        printf("Peso: %.1f kg\n", peso);
        printf("Altura: %.2f m\n", altura);
        printf("Seu imc é: %.1f\n", imc);

        // Classificação:
        if (imc < 18.5) {
            printf("Classificação: Abaixo do peso\n");
        } else if (imc < 25.0) {
            printf("Classificação: Peso normal\n");
        } else if (imc < 30.0) {
            printf("Classificação: Sobrepeso\n");
        } else if (imc < 35.0) {
            printf("Classificação: Obesidade grau I\n");
        } else if (imc < 40.0) {
            printf("Classificação: Obesidade grau II\n");
        } else {
            printf("Classificação: Obesidade grau III\n");
        }
        printf("=============================\n");

        // Pergunta se deseja continuar
        printf("\nDeseja calcular novamente? (s/n):"); 
        scanf(" %c", &continuar); // ~> O espaço antes do " %c" evita erro com o (enter).
        getchar(); // <- Limpa o buffer após leitura do caractere
    } while ( continuar == 's' || continuar == 'S');

    if (totalUsuarios > 0) {
        float mediaIMC = somaIMC / totalUsuarios;
        printf("\nMédia geral dos IMCs calculados: %.1f\n", mediaIMC); // Mostra a média dos usuários
    }

    printf("\nPrograma encerrado. Obrigado por usar a calculadora IMC!\n"); // Encerramento do programa

    return 0;
}

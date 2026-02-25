#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
	int qtdAmostras = 900;
	float idade[qtdAmostras];
	float horas[qtdAmostras];
	float nota[qtdAmostras];
	float ehApto[qtdAmostras];

	float taxaDeAprendizado = 0.1;
	int epocas = 10;

	float vies = 0;
	// INICIALIZAÇÃO DE PESOS XAVIER NORMALIZADO
	float pXavierMin = -(sqrt(6) / 2);
	float pXavierMax = (sqrt(6) / 2);

	// A função rand não introduz aleatoriedade
	// real ao pesos, mas vamos imaginar que sim.
	// A equação gera valores entre 0 e 1
	float pIdadeRand = ((float)rand() / (float)RAND_MAX);
	float pHorasRand = ((float)rand() / (float)RAND_MAX);
	float pNotaRand  = ((float)rand() / (float)RAND_MAX);

	float pIdade = pXavierMin + pIdadeRand * (pXavierMax - pXavierMin);
	float pHoras = pXavierMin + pHorasRand * (pXavierMax - pXavierMin);
	float pNota  = pXavierMin + pNotaRand  * (pXavierMax - pXavierMin);

	printf("Iniciando rede neural...\n");
	printf("Pesos iniciais: %.2f, %.2f, %.2f\n", pIdade, pHoras, pNota);
	printf("Vies inicial: %.2f\n", vies);
	printf("Taxa de aprendizado: %.2f\n", taxaDeAprendizado);
	printf("Treinando por %d epocas...\n", epocas);
	printf("\n");

	// ------------------------ OBTENÇÃO DOS DADOS -------------------------------
	FILE *ref = fopen("./dataset_aprendizado_900.txt", "r");
	if (ref == NULL) {
		printf("erro ao abrir arquivo\n");
		return 1;
	}

	char linha[50];
	fgets(linha, sizeof(linha), ref);

	int maiorIdade = 0;
	int maiorHoras = 0;
	float maiorNota = 0;
	for (int amostra = 0; amostra < qtdAmostras; amostra++) {
		fscanf(ref, "%f,", &idade[amostra]);
		fscanf(ref, "%f,", &horas[amostra]);
		fscanf(ref, "%f,", &nota[amostra]);
		fscanf(ref, "%f", &ehApto[amostra]);
		fgets(linha, sizeof(linha), ref);

		if (idade[amostra] > maiorIdade)
			maiorIdade = idade[amostra];
		if (horas[amostra] > maiorHoras)
			maiorHoras = horas[amostra];
		if (nota[amostra] > maiorNota)
			maiorNota = nota[amostra];
	}
	fclose(ref);

	// ---------------------- NORMALIZAÇÃO DOS DADOS -----------------------------
	for (int id_amostra = 0; id_amostra < qtdAmostras; id_amostra++) {
		idade[id_amostra] = idade[id_amostra] / maiorIdade;
		horas[id_amostra] = horas[id_amostra] / maiorHoras;
		nota[id_amostra]  = nota[id_amostra]  / maiorNota;
	}

	// ---------------------------- TREINAMENTO ----------------------------------
	for (int treino = 0; treino < epocas; treino++) {
		for (int amostra = 0; amostra < qtdAmostras; amostra++) {
			float contribIdade = idade[amostra] * pIdade;
			float contribHoras = horas[amostra] * pHoras;
			float contribNota  = nota[amostra]  * pNota;
			float somaPonderada = contribIdade + contribHoras + contribNota + vies;
			// Nossa função de ativação do neurônio, a sigmoidal
			float saidaPrevista = 1 / (1 + exp(-somaPonderada));
			float erro = ehApto[amostra] - saidaPrevista;

			// Numa rede neural "de verdade" esses pesos e vieses seriam modificados
			// não pelo erro, mas sim pelo função custo. E nao por cada amostra, mas
			// por todas as amostras de uma epoca de uma vez, a fim de encontrar o
			// mínimo da funçao custo.
			// Mas pra uma camada e um neurônio bom o suficiente para problemas de
			// classificação binária.
			pIdade += taxaDeAprendizado * erro * idade[amostra];
			pHoras += taxaDeAprendizado * erro * horas[amostra];
			pNota  += taxaDeAprendizado * erro * nota[amostra];
			vies   += taxaDeAprendizado * erro;
		}
	}
	printf("Pesos finais: %.2f, %.2f, %.2f\n", pIdade, pHoras, pNota);
	printf("Vies final: %.2f\n", vies);

	// ------------------- TESTE COM ENTRADAS DO USUÁRIO -------------------------
	while (1) {
		float idadeUsuario = 0;
		float horasUsuario = 0;
		float notaUsuario = 0;

		printf("Digite a idade:\n");
		scanf("%f", &idadeUsuario);
		if (idadeUsuario < 0) {
			break;
		}

		printf("Digite as horas de estudo:\n");
		scanf("%f", &horasUsuario);
		if (horasUsuario < 0) {
			break;
		}

		printf("Digite a nota da prova:\n");
		scanf("%f", &notaUsuario);
		if (notaUsuario < 0) {
			break;
		}

		// Normalizando entradas do usuário
		idadeUsuario = idadeUsuario / maiorIdade;
		horasUsuario = horasUsuario / maiorHoras;
		notaUsuario  = notaUsuario  / maiorNota;

		// Mesma coisa que o treinamento, mas sem alterar pesos ou vieses.
		float contribIdade = idadeUsuario * pIdade;
		float contribHoras = horasUsuario * pHoras;
		float contribNota  = notaUsuario  * pNota;
		float somaPonderada = contribIdade + contribHoras + contribNota + vies;
		float saidaPrevista = 1 / (1 + exp(-somaPonderada));

		printf("Saida prevista: %.1f -->  Classificação: ", saidaPrevista);
		if (saidaPrevista > 0.5) {
			printf("APTO\n");
		} else {
			printf("NAO APTO\n");
		}
	}
	return 0;
}

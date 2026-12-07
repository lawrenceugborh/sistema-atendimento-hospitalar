#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_PACIENTES 50
#define ANDARES 5
#define TIPOS_LEITO 4

// Struct do paciente
typedef struct Paciente {
	int id;         
	char nome[100]; 
} Paciente;

// Nó que usado na fila e na pilha
typedef struct No {
	Paciente dados;  
	struct No *prox; 
} No;

// FILA (pacientes comuns)
typedef struct Fila {
	No *inicio;
	No *fim;
} Fila;

// PILHA (pacientes prioritários)
typedef struct Pilha {
	No *topo;
} Pilha;

// FUNÇÕES FILA

// Inicializa a fila vazia.
void inicializarFila(Fila *fila) {
	fila->inicio = NULL;
	fila->fim = NULL;
}

// Verifica se a fila está vazia.
int filaVazia(Fila *fila) {
	return fila->inicio == NULL;
}

// Adiciona paciente ao final da fila
void enfileirar(Fila *fila, Paciente paciente) {
	No *novo = (No*) malloc(sizeof(No));

	if(novo == NULL)
	{
		printf("Erro de alocacao de memoria.\n");
		return;
	}

	novo->dados = paciente;

	novo->prox = NULL;

	if(filaVazia(fila)){
		fila->inicio = novo;
		fila->fim = novo;
	}
	else{
		fila->fim->prox = novo;
		fila->fim = novo;
	}
}

// Remove o primeiro paciente da fila
int desenfileirar(Fila *fila, Paciente *paciente) {

	if(filaVazia(fila))
	{
		return 0;
	}

	No *remover = fila->inicio;

	*paciente = remover->dados;

	fila->inicio = remover->prox;

	if(fila->inicio == NULL)
	{
		fila->fim = NULL;
	}

	free(remover);

	return 1;
}

// Consulta o primeiro paciente da fila sem remover
int peekFila(Fila *fila, Paciente *paciente) {
	if(filaVazia(fila)) {
		return 0;
	}

	*paciente = fila->inicio->dados;

	return 1;
}

//FUNÇÕES PILHA (pacientes prioritários)

void inicializarPilha(Pilha *pilha) {
	pilha->topo = NULL;
}

int pilhaVazia(Pilha *pilha) {
	return pilha->topo == NULL;
}

// Adiciona paciente no topo da pilha
void empilhar(Pilha *pilha, Paciente paciente) {
	No *novo = (No*) malloc(sizeof(No));

	if(novo == NULL)
	{
		printf("Erro de alocacao de memoria.\n");
		return;
	}

	novo->dados = paciente;

	// O novo nó aponta para o antigo topo
	novo->prox = pilha->topo;
	pilha->topo = novo;
}

// Remove paciente que está no topo
Paciente desempilhar(Pilha *pilha) {
	Paciente vazio = {0, ""};

	if(pilhaVazia(pilha))
	{
		return vazio;
	}

	No *removido = pilha->topo;

	Paciente paciente = removido->dados;

	pilha->topo = removido->prox;

	free(removido);

	return paciente;
}

// Consulta o paciente do topo da pilha sem removê-lo
int peekPilha(Pilha *pilha, Paciente *paciente) {
	if(pilhaVazia(pilha))
	{
		return 0;
	}

	*paciente = pilha->topo->dados;

	return 1;
}

// Controle dos Leitos hospitalares - MATRIZ LEITO

// Inicializa todos os leitos vazios
void inicializarLeitos(char leitos[ANDARES][TIPOS_LEITO][100]) {
	int i, j;

	for(i = 0; i < ANDARES; i++) {
		for(j = 0; j < TIPOS_LEITO; j++) {
			leitos[i][j][0] = '\0';
		}
	}
}

// Aloca o paciente no primeiro leito disponível
int alocarLeito(char leitos[ANDARES][TIPOS_LEITO][100], Paciente paciente) {
	int i, j;

	for(i = 0; i < ANDARES; i++) {

		for(j = 0; j < TIPOS_LEITO; j++) {
			if(leitos[i][j][0] == '\0') {
				strcpy(leitos[i][j], paciente.nome);

				printf("Paciente alocado no Andar %d | Leito %d\n", i + 1, j + 1);

				return 1;
			}
		}
	}

	// Sem leitos
	return 0;
}

// Mostra ocupação dos leitos
void mostrarLeitos(char leitos[ANDARES][TIPOS_LEITO][100]) {
	int i, j;

	printf("\n OCUPACAO DOS LEITOS \n");

	for(i = 0; i < ANDARES; i++) {

		printf("\nAndar %d:\n", i + 1);

		for(j = 0; j < TIPOS_LEITO; j++) {

			if(leitos[i][j][0] == '\0') {
				printf("Leito %d: Livre\n", j + 1);
			}
			else {
				printf("Leito %d: %s\n", j + 1, leitos[i][j]);
			}
		}
	}
}

// MAIN 

int main() {
	setlocale(LC_ALL, "Portuguese");

	Fila filaComum;
	Pilha pilhaPrioritaria;

	Paciente pacientes[MAX_PACIENTES];

	char leitos[ANDARES][TIPOS_LEITO][100];

	int totalPacientes = 0;
	int proximoId = 1;
	int opcao;

	inicializarFila(&filaComum);
	inicializarPilha(&pilhaPrioritaria);
	inicializarLeitos(leitos);

	do
	{

		printf("\n===== SISTEMA HOSPITALAR =====\n");

		printf("1 - Adicionar paciente comum\n");
		printf("2 - Adicionar paciente prioritário\n");
		printf("3 - Atender próximo paciente\n");
		printf("4 - Mostrar ocupação dos leitos\n");
		printf("5 - Mostrar pacientes cadastrados\n");
		printf("6 - Visualizar próximo paciente\n");
		printf("0 - Sair\n");

		printf("Escolha: ");
		scanf("%d", &opcao);

		getchar();

		
		switch(opcao) {

			// Cadastro de paciente comum
			case 1: {

				if(totalPacientes >= MAX_PACIENTES) {
					printf("\nLimite de pacientes atingido.\n");
					break;
				}

				Paciente paciente;

				paciente.id = proximoId++;

				printf("\nNome do paciente: ");
				fgets(paciente.nome, 100, stdin);

				// Remove o ENTER inserido pelo fgets
				paciente.nome[strcspn(paciente.nome, "\n")] = '\0';

				pacientes[totalPacientes] = paciente;
				totalPacientes++;

				// Pacientes comuns são adicionados ao final da fila
				enfileirar(&filaComum, paciente);

				printf("\nPaciente comum adicionado na fila.\n");

				break;
			}

			// Cadastro de paciente prioritário
			case 2: {

				if(totalPacientes >= MAX_PACIENTES) {
					printf("\nLimite de pacientes atingido.\n");
					break;
				}

				Paciente paciente;

				paciente.id = proximoId++;

				printf("\nNome do paciente: ");
				fgets(paciente.nome, 100, stdin);

				paciente.nome[strcspn(paciente.nome, "\n")] = '\0';

				pacientes[totalPacientes] = paciente;
				totalPacientes++;

				// Pacientes prioritários são adicionados ao topo da pilha
				empilhar(&pilhaPrioritaria, paciente);

				printf("\nPaciente prioritário adicionado na pilha.\n");

				break;
			}

			// Atendimento de pacientes
			case 3: {

				Paciente atendido;
				int encontrou = 0;

				// Pacientes prioritários têm preferência no atendimento
				if(!pilhaVazia(&pilhaPrioritaria)) {

					atendido = desempilhar(&pilhaPrioritaria);

					printf("\nAtendendo paciente prioritário: %s\n", atendido.nome);

					encontrou = 1;
				}

				// Na ausência de prioritários, atende o próximo da fila comum
				else if(!filaVazia(&filaComum)) {

					desenfileirar(&filaComum, &atendido);

					printf("\nAtendendo paciente comum: %s\n", atendido.nome);

					encontrou = 1;
				}

				if(!encontrou) {
					printf("\nNão há pacientes aguardando.\n");
				}
				else {
					if(!alocarLeito(leitos, atendido)) {
						printf("\nNão há leitos disponíveis.\n");
					}
				}

				break;
			}

			// Exibição da ocupação dos leitos
			case 4:
				mostrarLeitos(leitos);
				break;

			// Exibição dos pacientes cadastrados
			case 5: {

				int i;

				printf("\n===== PACIENTES CADASTRADOS =====\n");

				for(i = 0; i < totalPacientes; i++) {
					printf("\nID: %d | Nome: %s\n",
						pacientes[i].id,
						pacientes[i].nome);
				}

				break;
			}

			// Consulta do próximo paciente
			case 6: {

				Paciente paciente;

				// Verifica primeiro a pilha de pacientes prioritários
				if(peekPilha(&pilhaPrioritaria, &paciente)) {
					printf("\nPróximo paciente prioritário: %s\n",
						paciente.nome);
				}

				// Se não houver prioritários, consulta a fila comum
				else if(peekFila(&filaComum, &paciente)) {
					printf("\nPróximo paciente comum: %s\n",
						paciente.nome);
				}

				else {
					printf("\nNão há pacientes aguardando.\n");
				}

				break;
			}

			// Encerramento do programa
			case 0:
				printf("\nEncerrando programa...\n");
				break;

			default:
				printf("Opção inválida!\n");
		}

		} while(opcao != 0);

		return 0;

}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 5

typedef struct
{
	char tipo;
	int id;
} Peca;

typedef struct
{
	Peca itens[MAX];
	int inicio;
	int fim;
	int total;
} Fila;

void inicializarFila(Fila *f)
{
	f->inicio = 0;
	f->fim = 0;
	f->total = 0;
}

int estaVazia(Fila *f)
{
	return (f->total == 0);
}

int estaCheia(Fila *f)
{
	return (f->total == MAX);
}

void enqueue(Fila *f, Peca p)
{
	if (!estaCheia(f))
	{
		f->itens[f->fim] = p;
		f->fim = (f->fim + 1) % MAX;
		f->total++;
	}
	else
	{
		printf("Erro: Fila cheia!\n");
	}
}

Peca dequeue(Fila *f)
{
	Peca pErro = {'?', -1};
	if (!estaVazia(f))
	{
		Peca p = f->itens[f->inicio];
		f->inicio = (f->inicio + 1) % MAX;
		f->total--;
		return p;
	}
	else
	{
		printf("Erro: Fila vazia!\n");
		return pErro;
	}
}

Peca gerarPeca(int id)
{
	char tipos[] = {'I', 'O', 'T', 'L'};
	Peca nova;
	nova.tipo = tipos[rand() % 4];
	nova.id = id;
	return nova;
}

void exibirFila(Fila *f)
{
	printf("\nFila de peças:\n");
	int pos = f->inicio;
	for (int i = 0; i < f->total; i++)
	{
		printf("[%c %d] ", f->itens[pos].tipo, f->itens[pos].id);
		pos = (pos + 1) % MAX;
	}
	printf("\n");
}

int main()
{
	srand(time(NULL));
	Fila fila;
	int contadorId = 0;
	int opcao;

	inicializarFila(&fila);

	// Preencher fila inicial com 5 peças
	for (int i = 0; i < MAX; i++)
	{
		enqueue(&fila, gerarPeca(contadorId++));
	}

	do
	{
		exibirFila(&fila);

		printf("\nOpções:\n");
		printf("1 - Jogar peça (dequeue)\n");
		printf("2 - Inserir nova peça (enqueue)\n");
		printf("3 - Sair\n");
		printf("Escolha: ");
		scanf("%d", &opcao);

		switch (opcao)
		{
		case 1:
		{
			Peca removida = dequeue(&fila);
			if (removida.id != -1)
			{
				printf("Peça jogada: [%c %d]\n", removida.tipo, removida.id);
			}
			break;
		}
		case 2:
		{
			if (!estaCheia(&fila))
			{
				enqueue(&fila, gerarPeca(contadorId++));
			}
			else
			{
				printf("Não é possível adicionar, fila cheia!\n");
			}
			break;
		}
		case 3:
			printf("Encerrando...\n");
			break;
		default:
			printf("Opção inválida!\n");
		}
	} while (opcao != 3);

	return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

typedef struct
{
	char tipo;
	int id;
} Peca;

typedef struct
{
	Peca itens[MAX_FILA];
	int inicio;
	int fim;
	int total;
} Fila;

typedef struct
{
	Peca itens[MAX_PILHA];
	int topo;
} Pilha;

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
	return (f->total == MAX_FILA);
}

void enqueue(Fila *f, Peca p)
{
	if (!estaCheia(f))
	{
		f->itens[f->fim] = p;
		f->fim = (f->fim + 1) % MAX_FILA;
		f->total++;
	}
}

Peca dequeue(Fila *f)
{
	Peca pErro = {'?', -1};
	if (!estaVazia(f))
	{
		Peca p = f->itens[f->inicio];
		f->inicio = (f->inicio + 1) % MAX_FILA;
		f->total--;
		return p;
	}
	return pErro;
}

void inicializarPilha(Pilha *p)
{
	p->topo = -1;
}

int pilhaVazia(Pilha *p)
{
	return (p->topo == -1);
}

int pilhaCheia(Pilha *p)
{
	return (p->topo == MAX_PILHA - 1);
}

void empilhar(Pilha *p, Peca peca)
{
	if (!pilhaCheia(p))
	{
		p->itens[++(p->topo)] = peca;
	}
}

Peca desempilhar(Pilha *p)
{
	Peca pErro = {'?', -1};
	if (!pilhaVazia(p))
	{
		return p->itens[(p->topo)--];
	}
	return pErro;
}

Peca gerarPeca(int id)
{
	char tipos[] = {'I', 'O', 'T', 'L'};
	Peca nova;
	nova.tipo = tipos[rand() % 4];
	nova.id = id;
	return nova;
}

void exibirEstado(Fila *f, Pilha *p)
{
	printf("\n=== ESTADO ATUAL ===\n");

	printf("Fila de peças futuras (%d/%d):\n", f->total, MAX_FILA);
	if (estaVazia(f))
	{
		printf("Fila vazia\n");
	}
	else
	{
		int pos = f->inicio;
		for (int i = 0; i < f->total; i++)
		{
			printf("[%c %d] ", f->itens[pos].tipo, f->itens[pos].id);
			pos = (pos + 1) % MAX_FILA;
		}
		printf("\n");
	}

	printf("Pilha de reserva (%d/%d):\n", p->topo + 1, MAX_PILHA);
	if (pilhaVazia(p))
	{
		printf("Pilha vazia\n");
	}
	else
	{
		for (int i = p->topo; i >= 0; i--)
		{
			printf("[%c %d] ", p->itens[i].tipo, p->itens[i].id);
		}
		printf("\n");
	}
	printf("===================\n");
}

int main()
{
	srand(time(NULL));
	Fila fila;
	Pilha pilha;
	int contadorId = 0;
	int opcao;

	inicializarFila(&fila);
	inicializarPilha(&pilha);

	// Preencher fila inicial com 5 peças
	for (int i = 0; i < MAX_FILA; i++)
	{
		enqueue(&fila, gerarPeca(contadorId++));
	}

	do
	{
		exibirEstado(&fila, &pilha);

		printf("\nOpções:\n");
		printf("1 - Jogar peça\n");
		printf("2 - Reservar peça\n");
		printf("3 - Usar peça reservada\n");
		printf("4 - Sair\n");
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
				// Adiciona nova peça para manter filla cheia
				enqueue(&fila, gerarPeca(contadorId++));
			}
			else
			{
				printf("Erro: Fila vazia!\n");
			}
			break;
		}
		case 2:
		{
			if (estaVazia(&fila))
			{
				printf("Erro: Fila vazia, não há peça para reservar!\n");
			}
			else if (pilhaCheia(&pilha))
			{
				printf("Erro: Pilha de reserva cheia!\n");
			}
			else
			{
				Peca paraReservar = dequeue(&fila);
				empilhar(&pilha, paraReservar);
				printf("Peça reservada: [%c %d]\n", paraReservar.tipo, paraReservar.id);
				// Adiciona nova peça para manter fila cheia
				enqueue(&fila, gerarPeca(contadorId++));
			}
			break;
		}
		case 3:
		{
			if (pilhaVazia(&pilha))
			{
				printf("Erro: Pilha de reserva vazia!\n");
			}
			else
			{
				Peca usada = desempilhar(&pilha);
				printf("Peça reservada usada: [%c %d]\n", usada.tipo, usada.id);
			}
			break;
		}
		case 4:
			printf("Encerrando...\n");
			break;
		default:
			printf("Opção inválida!\n");
		}
	} while (opcao != 4);

	return 0;
}
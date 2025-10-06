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

// Funções da Fila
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

// Funções da Pilha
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

// Função para visualizar o topo da pilha sem remover
Peca verTopo(Pilha *p)
{
	Peca pErro = {'?', -1};
	if (!pilhaVazia(p))
	{
		return p->itens[p->topo];
	}
	return pErro;
}

// Função de geração de peças
Peca gerarPeca(int id)
{
	char tipos[] = {'I', 'O', 'T', 'L'};
	Peca nova;
	nova.tipo = tipos[rand() % 4];
	nova.id = id;
	return nova;
}

// Função para trocar peça da frente da fila com topo da pilha
void trocarFrenteComTopo(Fila *f, Pilha *p)
{
	if (estaVazia(f) || pilhaVazia(p))
	{
		printf("Erro: Não é possível trocar - fila vazia ou pilha vazia!\n");
		return;
	}

	// Remove a frente da fila e o topo da pilha
	Peca frenteFila = dequeue(f);
	Peca topoPilha = desempilhar(p);

	// Coloca o topo da pilha na fila e a frente da fila na pilha
	enqueue(f, topoPilha);
	empilhar(p, frenteFila);

	printf("Troca realizada: [%c %d] (fila) <-> [%c %d] (pilha)\n",
				 frenteFila.tipo, frenteFila.id, topoPilha.tipo, topoPilha.id);
}

// Função para trocar bloco de 3 pecas
void trocarBlocoTres(Fila *f, Pilha *p)
{
	if (f->total < 3 || p->topo < 2)
	{
		printf("Erro: Ambos devem ter pelo menos 3 peças para troca múltipla!\n");
		return;
	}

	printf("Realizando troca múltipla entre 3 peças...\n");

	// Arrays temporarios para armazenar as peças
	Peca tempFila[3];
	Peca tempPilha[3];

	// Remove 3 peças da frente da fila
	for (int i = 0; i < 3; i++)
	{
		tempFila[i] = dequeue(f);
	}

	// Remove 3 peças do topo da pilha
	for (int i = 0; i < 3; i++)
	{
		tempPilha[i] = desempilhar(p);
	}

	// Coloca as peças da pilha na fila - na ordem original
	for (int i = 0; i < 3; i++)
	{
		enqueue(f, tempPilha[i]);
	}

	// Coloca as peças da fila na pilha - na ordem inversa para manter LIFO
	for (int i = 2; i >= 0; i--)
	{
		empilhar(p, tempFila[i]);
	}

	printf("Troca múltipla realizada com sucesso!\n");
}

// Função de exibição do estado
void exibirEstado(Fila *f, Pilha *p)
{
	printf("\n=== ESTADO ATUAL ===\n");

	// Exibe fila de peças futuras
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

	// Exibe pilha de reserva
	printf("Pilha de reserva (%d/%d) - Topo -> Base:\n", p->topo + 1, MAX_PILHA);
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
		printf("1 - Jogar peça da frente da fila\n");
		printf("2 - Enviar peça da fila para a pilha de reserva\n");
		printf("3 - Usar peça da pilha de reserva\n");
		printf("4 - Trocar peça da frente da fila com o topo da pilha\n");
		printf("5 - Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
		printf("6 - Sair\n");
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
		{
			trocarFrenteComTopo(&fila, &pilha);
			break;
		}
		case 5:
		{
			trocarBlocoTres(&fila, &pilha);
			break;
		}
		case 6:
			printf("Encerrando o jogo...\n");
			break;
		default:
			printf("Opção inválida!\n");
		}
	} while (opcao != 6);

	return 0;
}
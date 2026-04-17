#define MAX_FILA 1030

struct TpTarefa{
	char NomeTarefa[33];
	int TempoExecucao;
		int Prioridade; /* 1-Grav Interna | 2-Grav Externa | 3-Leitura | 4-Impressao */
	int TempoChegada; /* Instante em que a tarefa foi inserida na fila */
};

struct TpFila{
	int Fim;
	TpTarefa Tarefas[MAX_FILA];
};

/* PROTOTIPOS */

void Inicializar(TpFila &F);
char FilaVazia(int fim);
char FilaCheia(int fim);
void Inserir(TpFila &F, TpTarefa T);
TpTarefa Retirar(TpFila &F);
TpTarefa ElementoInicio(TpFila F);
TpTarefa ElementoFim(TpFila F);

/* IMPLEMENTACAO */

void Inicializar(TpFila &F){
	F.Fim = -1;
}

char FilaVazia(int fim){
	return fim == -1;
}

char FilaCheia(int fim){
	return fim == MAX_FILA - 1;
}

// INSERE ORDENADO
void Inserir(TpFila &F, TpTarefa T){
	TpTarefa aux;
	int i;

	F.Tarefas[++F.Fim] = T;

	i = F.Fim - 1;

	while(i >= 0 && F.Tarefas[i].Prioridade > T.Prioridade){
		aux = F.Tarefas[i];
		F.Tarefas[i] = F.Tarefas[i+1];
		F.Tarefas[i+1] = aux;
		i--;
	}
}

// REMOVE DO INICIO (maior prioridade)
TpTarefa Retirar(TpFila &F){
	TpTarefa aux = F.Tarefas[0];

	int i;

	for(i = 0; i < F.Fim; i++){
		F.Tarefas[i] = F.Tarefas[i + 1];
	}

	F.Fim--;

	return aux;
}

TpTarefa ElementoInicio(TpFila F){
	return F.Tarefas[0];
}

TpTarefa ElementoFim(TpFila F){
	return F.Tarefas[F.Fim];
}



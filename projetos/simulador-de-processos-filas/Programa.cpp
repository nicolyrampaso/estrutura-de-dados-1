/*
	262412225 - Fabio Eduardo Ali Dos Santo
	262413175 - Nicoly Rampaso Marinho 
	262413310 - Vitor Micael De Araujo
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio2.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>
#include "Tad.h"
#define MAXPROCESSADORES 5

struct TpProcessador{
	TpFila Fila; 

	TpTarefa Atual; 
	int Ocupado; /*0-Nao|1-Sim*/
	int TempoRestante; 
	int Removendo; /*0-Normal|1-Aguardando remocao*/

	/*ESTATISTICAS*/
	int TotalExecutadas; 
	int TotalTempoTipo[4]; /*Soma do tempo de execução por tipo*/
	int TotalQtdTipo[4]; /*Quantidade de tarefas executadas por tipo*/
	int SomaTempo; /*Soma total do tempo de execução*/
};

/* Prototipos - Frontend*/

void FrontAtualizaContagemPorTipoProc(int pos, int cLeitura, int cImpressao, int cGravInt, int cGravExt);
void FrontAtualizaStatusProc(int pos, int status, int tarefasExec, int tarefasNaFila, float tmpMedExec);
void FrontAtualizaTempoPorTipoProc(int pos, float tLeitura, float tImpressao, float tGravInt, float tGravExt);
void FrontAtualizaTotalGeralEstatisticas(int totalGeral);
void FrontBordaFixa();
void FrontBox();
void FrontBoxMensagem(int num);
void FrontChamaColEstatistica(int pos);
void FrontChamaMolduraProcessador(int pos);
void FrontConfirmaDadosSimulacao(int &qtdeProcs, int &tempEspera);
void FrontDesenhaColEstatistica(int pos);
void FrontDesenhaMolduraProcessador(int pos);
void FrontEncerrando();
void FrontExibeIO(int pos, char IO);
void FrontExibeMsgErro(int num);
void FrontLimpaBox();
void FrontLimpaColProcessador(int pos);
void FrontLimpaExibeIO(int pos);
void FrontLimpaMsgErro(int num);
void FrontLimpaPedido(int num);
void FrontLimpaTela();
void FrontMenuEstatisticas();
void FrontMenuIniciarSimulacao();
void FrontMenuPausa();
void FrontMenuProcessadores();
void FrontMoldura();
void FrontPosicionaCursorBox(int num);
void FrontQuantidadeProcs(int &qtdeProcs);
void FrontQuantidadeTempoEntrada(int &tempEspera);
void FrontSobre();
void FrontTopo();

/* Prototipos - Backend*/

void AddProcs(int &qtdeProcs, TpProcessador Procs[]);
void AjusteAutomatico(int tempAtual, int &tempEntrada, TpProcessador Procs[], int qtdeProcs);
void AlterarQtdeProcs(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos);
void AlterarTempoEntrada(int &tempEntrada);
void AtualizaProcessadores(int qtdeProcs, TpProcessador Procs[]);
void EstatisticasAtuais(TpProcessador Procs[], int qtdeProcs, int totalRemovidos);
void EstatisticasFinais(TpProcessador Procs[], int qtdeProcs, int totalRemovidos);
void ExecPausa(char &fim, int &tempEntrada, int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos);
void Executar();
void ExibirSistema(TpProcessador Procs[], int qtdeProcs, int tempo, char isPrimeiraIteracao);
void InitProcessadores(TpProcessador Procs[], int i);
void InitProgram();
TpTarefa LeTarefa(FILE *PtrArq, TpTarefa &T);
int MenorFila(TpProcessador Procs[], int qtdeProcs);
char MenuPausa();
int ProcessadoresExecutando(TpProcessador Procs[], int qtdeProcs);
void RemoveProcs(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos);
void Simulacao(char NomeArq[12]);
int TodasFilasVazias(TpProcessador Procs[], int qtdeProcs);
void VerificaRemocaoPendente(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos, char isExibir);


/*Implementacao - Frontend*/

/* Limpa TUDO dentro da borda */
void FrontLimpaTela() {
    int x, y;

    textbackground(0);
    textcolor(15);

    for (y = 6; y <= 28; y++) {
        for (x = 3; x <= 126; x++) {
            gotoxy(x, y);
            printf(" ");
        }
    }
}

/*Limpa a area interna da moldura*/
void FrontLimpaBox(){
    int x,y;
    textbackground(0);
    textcolor(15);

    for(y=12; y<=22; y++){
        for(x=46; x<=82; x++){
            gotoxy(x,y);
            printf(" ");
        }
    }
}

/*Limpa os campos visiveis de uma coluna de processador*/
void FrontLimpaColProcessador(int pos){
    int x, y;
    int colInicio, colFim;

    switch(pos){
        case 1: colInicio = 3;   colFim = 26;  break;
        case 2: colInicio = 28;  colFim = 51;  break;
        case 3: colInicio = 53;  colFim = 76;  break;
        case 4: colInicio = 78;  colFim = 101; break;
        case 5: colInicio = 103; colFim = 126; break;
    }

    textbackground(0);
    textcolor(15);

    /*Bloco superior: ID, TAR, PRIO, T.EXEC*/
    for(y = 6; y <= 9; y++){
        for(x = colInicio; x <= colFim; x++){
            gotoxy(x, y);
            printf(" ");
        }
    }

    /*Bloco fila: 01..11*/
    for(y = 11; y <= 22; y++){
        for(x = colInicio; x <= colFim; x++){
            gotoxy(x, y);
            printf(" ");
        }
    }

    /*Bloco ENTROU/SAIU*/
    for(x = colInicio; x <= colFim; x++){
        gotoxy(x, 24);
        printf(" ");
    }

    /*Bloco TOT. FILA*/
    for(x = colInicio; x <= colFim; x++){
        gotoxy(x, 26);
        printf(" ");
    }
}

/*Limpa a linha de entrada/saida de um processador*/
void FrontLimpaExibeIO(int pos) {
	int x = 3 + (pos - 1) * 25;
	textcolor(15); 
	gotoxy(x, 24); 
	printf("                        ");
}

/*Limpa o campo de entrada do pedido de acordo com o contexto*/
void FrontLimpaPedido(int num){
	
	switch(num){
		case 1: //Limpa visual resultado do scanf de qtde proc
			gotoxy(55,19);
			printf("                            ");
			break;
		case 2:
        	gotoxy(51,19);
            printf("                                ");
            break;
        case 3:
        	break;
        case 4:
        	gotoxy(51,19);
            printf("                                ");
            break;
        case 5:
        	break;
        case 6:
        	break;
        case 7:
			gotoxy(58,20);
			printf("                         ");
        	break;
        case 8:
    		gotoxy(58, 20);
    		printf("                         ");
    		break;
		case 9:
		    gotoxy(58, 20);
		    printf("                         ");
		    break;
	}	
}

/*Limpa a mensagem de erro exibida na moldura*/
void FrontLimpaMsgErro(int num){
    switch(num){
        case 1: // Mensagem de erro qtde procs
            gotoxy(54, 21); printf("                     ");
            gotoxy(47, 22); printf("                                   ");
            break;
        case 2: // Mensagem de erro Menu Pausa
            gotoxy(54, 21); printf("                ");
            gotoxy(47, 22); printf("                                   ");
            break;
        case 3:
        	break;
        case 4: // Mensagem de erro Confirma Dados Simulacao
            gotoxy(54, 21); printf("                ");
            gotoxy(47, 22); printf("                                   ");
            break;
        case 5:
        	break;
        case 6: // Opcao A ou R invalida
            gotoxy(56, 21); printf("                ");
            gotoxy(47, 22); printf("                                   ");
            break;
        case 7:
            gotoxy(54, 21); printf("                     ");
            gotoxy(47, 22); printf("                                   ");
            break;
        case 8:
		    gotoxy(54, 21); printf("                     ");
		    gotoxy(47, 22); printf("                                   ");
		    break;
		case 9:
		    gotoxy(54, 21); printf("                     ");
		    gotoxy(47, 22); printf("                                   ");
		    break;
    }	
}

/*Desenha o topo da interface com fundo cinza*/
void FrontTopo() {
	int i, j;
	
	textbackground(7);
	for(i = 1; i < 129; i++){
		for(j = 1; j < 5; j++){
			gotoxy(i,j); printf(" ");
		}
	}
	
	textcolor(0);
	gotoxy(59, 2);
	printf("SIMULADOR");
	gotoxy(52, 3);
	printf("FILAS DE PROCESSADORES");
	
	textcolor(15); textbackground(0);
}

/*Desenha as bordas laterais e inferior com fundo cinza*/
void FrontMoldura() {
	int i;
	
	textbackground(7);
	
	//Borda esquerda
	for(i = 5; i < 31; i++){
		gotoxy(1,i); printf(" ");
	}
	
	//Borda direita
	for(i = 5; i < 31; i++){
		gotoxy(128,i); printf(" ");
	}
	
	for(i = 2; i < 129; i++){
		gotoxy(i,30); printf(" ");
	}
	
	textcolor(15); textbackground(0);
}

/*Desenha apenas a borda dupla externa sem elementos internos*/
void FrontBordaFixa(){
    int i;
    // linhas
    for(i = 2; i < 128; i++){
        gotoxy(i,5); printf("%c", 205);
    }
    for(i = 2; i < 128; i++){
        gotoxy(i,29); printf("%c", 205);
    }
    // colunas
    for(i = 6; i < 29; i++){
        gotoxy(2,i); printf("%c", 186);
    }
    for(i = 6; i < 29; i++){
        gotoxy(127,i); printf("%c", 186);
    }
    // cantinhos
    gotoxy(2,5); printf("%c",201);
    gotoxy(127,5); printf("%c",187);
    gotoxy(2,29); printf("%c",200);
    gotoxy(127,29); printf("%c",188);
}

/*Desenha a moldura centralizada na tela*/
void FrontBox() {
    int i;

    gotoxy(45, 11); printf("%c", 201);
    gotoxy(83, 11); printf("%c", 187);
    gotoxy(45, 23); printf("%c", 200);
    gotoxy(83, 23); printf("%c", 188);

    for(i = 0; i < 37; i++) {
        gotoxy(46+i, 11); printf("%c", 205);
        gotoxy(46+i, 23); printf("%c", 205);
    }

    for(i = 12; i < 23; i++) {
        gotoxy(45, i); printf("%c", 186);
        gotoxy(83, i); printf("%c", 186);
    }
}

/*Exibe o conteudo de texto da moldura centralizada de acordo com o contexto*/
void FrontBoxMensagem(int num){
	
	switch(num){
		case 1: // Quantidade procs
			gotoxy(55,14); printf("Digite a quantidade");
			gotoxy(56,15); printf("de processadores:");
			
			gotoxy(55, 17); printf("( ");
			textcolor(2); printf("MIN");
			textcolor(15); printf(": 1 | ");
			textcolor(4); printf("MAX");
			textcolor(15); printf(": 5 )");
			
			gotoxy(52,19); printf("=> ");
			break;
		case 2:
			break;
		
		case 3: // Menu Inicial
			gotoxy(55,13); printf("Iniciar Simulacao ?");
			
			gotoxy(55,15);
			textcolor(2); printf("[S]");
			textcolor(15); printf(" - Sim");
			
			gotoxy(55,17);
			textcolor(4); printf("[N]");
			textcolor(15); printf(" - Nao");
			
			gotoxy(55,19);
			textcolor(1); printf("[I]");
			textcolor(15); printf(" - Info");
			
			gotoxy(55,21); printf("=> ");
			break;
		case 4:
			break;
		case 5:
			break;
		case 6:
			gotoxy(55,14); printf("Digite ");
			textcolor(4); printf("[R]"); textcolor(15); printf("-"); textcolor(4); printf("Remover"); textcolor(15);
			gotoxy(56,15); printf("ou "); textcolor(2); printf("[A]"); textcolor(15); printf("-"); textcolor(2); printf("Adicionar");
			textcolor(15); printf(":");
			
			gotoxy(55,17); printf("=> ");
			break;
		case 7:
			gotoxy(54, 14); printf("Digite quantos"); textcolor(1); printf(" Procs.");
			textcolor(15); gotoxy(55, 15); printf("Deseja "); textcolor(2); printf("Adicionar"); textcolor(15); printf(":");
			
			gotoxy(59, 17); printf("( "); textcolor(2); printf("MAX"); textcolor(15); printf(": 0 )");
			gotoxy(58, 18); printf("[0] para "); textcolor(4); printf("SAIR");

			
			textcolor(15); gotoxy(55,20); printf("=> ");
			break;
		case 8:
		    gotoxy(54, 14); printf("Digite quantos"); textcolor(4); printf(" Procs.");
		    textcolor(15); gotoxy(57, 15); printf("Deseja "); textcolor(4); printf("Remover"); textcolor(15); printf(":");
		    gotoxy(59, 17); printf("( "); textcolor(4); printf("MAX"); textcolor(15); printf(": 0 )");
		    gotoxy(58, 18); printf("[0] para "); textcolor(4); printf("SAIR");
		    textcolor(15); gotoxy(55, 20); printf("=> ");
		    break;
		case 9:
		    gotoxy(54, 14); printf("Digite o novo"); textcolor(14); printf(" Tempo");
		    textcolor(15); gotoxy(55, 15); printf("de "); textcolor(14); printf("Entrada"); textcolor(15); printf(" Tarefas:");
		    gotoxy(59, 17); printf("( "); textcolor(2); printf("MIN"); textcolor(15); printf(": 1 )");
		    gotoxy(58, 18); printf("[0] para "); textcolor(4); printf("SAIR");
		    textcolor(15); gotoxy(55, 20); printf("=> ");
		    break;
	}
}

/*Exibe mensagem de erro dentro da moldura centralizada com o contexto*/
void FrontExibeMsgErro(int num){
	switch(num){
		case 1: // Mensagem de erro qtde procs
			gotoxy(54, 21); textcolor(4); printf("[Quantidade invalida]");
			gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
			textcolor(15);
			break;
		case 2: // Mensagem de erro Menu Pausa
        	gotoxy(54, 21); textcolor(4); printf("[Opcao invalida]");
            gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
            textcolor(15);
            break;
        case 3:
        	break;
        case 4: // Mensagem de erro Confirma Dados Simulacao
        	gotoxy(54, 21); textcolor(4); printf("[Opcao invalida]");
            gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
            textcolor(15);
            break;
        case 5:
        	break;
        case 6: // Opcao A ou R invalida
        	//gotoxy(54, 21); textcolor(4); printf("[Opcao invalida]");
        	gotoxy(56, 21); textcolor(4); printf("[Opcao invalida]");
            gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
            textcolor(15);
            break;
        case 7:
			gotoxy(54, 21); textcolor(4); printf("[Quantidade invalida]");
			gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
			textcolor(15);
        	break;
		case 8:
		    gotoxy(54, 21); textcolor(4); printf("[Quantidade invalida]");
		    gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
		    textcolor(15);
		    break;
		case 9:
		    gotoxy(54, 21); textcolor(4); printf("[Quantidade invalida]");
		    gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
		    textcolor(15);
		    break;
	}	
}

/*Posiciona o cursor (logo apos '=>')no local correto para leitura de acordo com o contexto*/
void FrontPosicionaCursorBox(int num){
	switch(num){
		case 1:
			gotoxy(55,19);
			break;
	    case 2:
        	gotoxy(51,20);
        	break;
        case 3:
        	break;
        case 4: // Confirma Dados Simulacao
        	gotoxy(48,20);
        	break;
        case 5:
        	break;
        case 6: //Opcao A ou R
        	gotoxy(58,17);
        	break;
        case 7:
        	gotoxy(58,20);
        	break;
        case 8:
		    gotoxy(58, 20);
		    break;
		case 9:
		    gotoxy(58, 20);
		    break;
	}
}

/*Exibe a tela de creditos com animacao caractere a caractere*/
void FrontSobre(){
    int i;
    char aluno1[28] = "Fabio Eduardo Ali Dos Santo";
    char aluno1Ra[10] = "262412225";
    char aluno2[23] = "Nicoly Rampaso Marinho";
    char aluno2Ra[10] = "262413175";
    char aluno3[23] = "Vitor Micael de Araujo";
    char aluno3Ra[10] = "262413310";

    char professorUm[24] = "Leandro Luiz de Almeida";
    char professorDois[25] = "Robson Augusto Siscoutto";
    
    textcolor(11);
    gotoxy(33,7);
    printf("ATIVIDADE PRATICA - FILA COM PRIORIDADE - ESTRUTURA DE DADOS I");
    gotoxy(50,8);
    printf("BSI - 3 TERMO - 1 BIMESTRE - 2026"); 
    
    textcolor(1);
    gotoxy(9,12);
    printf("--- DESENVOLVEDORES ---");
    
    gotoxy(101,12);
    printf("--- PROFESSORES ---");
    
    textcolor(15);
    gotoxy(7,14);
    for(i=0;i<28;i++){
        printf("%c", aluno1[i]); Sleep(10);
    }
    
    textcolor(9);
    gotoxy(16,15);
    for(i=0;i<10;i++){
        printf("%c", aluno1Ra[i]); Sleep(10);
    }
    
    textcolor(15);
    gotoxy(10,17);
    for(i=0;i<23;i++){
        printf("%c", aluno2[i]); Sleep(10);
    }
    
    textcolor(9);
    gotoxy(16,18);
    for(i=0;i<10;i++){
        printf("%c", aluno2Ra[i]); Sleep(10);
    }
    textcolor(15);
    
    gotoxy(10,20);
    for(i=0;i<23;i++){
        printf("%c", aluno3[i]); Sleep(10);
    }
    
    textcolor(9);
    gotoxy(16,21);
    for(i=0;i<10;i++){
        printf("%c", aluno3Ra[i]); Sleep(10);
    }
    
    textcolor(15);
    gotoxy(100,14);
    for(i=0;i<24;i++){
        printf("%c", professorUm[i]); Sleep(10);
    }
    
    gotoxy(100,16);
    for(i=0;i<25;i++){
        printf("%c", professorDois[i]); Sleep(10);
    }
    
    textcolor(8);
    gotoxy(45,27); printf("[ Pressione Qualquer Tecla Para Continuar ]");
    textcolor(15); textbackground(0);
}

/*Exibe mensagem de agradecimento ao encerrar*/
void FrontEncerrando() {
	gotoxy(40,16); textcolor(2); printf("Obrigado por usar o sistema!");
	gotoxy(40,17); textcolor(15);  printf("Pressione qualquer tecla para fechar esta janela");
}

/*Desenha a moldura geral da tela de processadores*/
void FrontMenuProcessadores() {
	int i;
	
	// LINHAS
	for(i = 2; i < 128; i++){
		gotoxy(i,5); printf("%c", 205);
	}
	
	for(i = 2; i < 128; i++){
		gotoxy(i,29); printf("%c", 205);
	}
	
	// Linha topo (infos gerais)
	for(i = 2; i < 128; i++){
		gotoxy(i,27); printf("%c", 205);
	}
	
	
	// COLUNAS
	for(i = 6; i < 29; i++){
		gotoxy(2,i); printf("%c", 186);
	}
	
	for(i = 6; i < 29; i++){
		gotoxy(127,i); printf("%c", 186);
	}
	

	
	for(i = 3; i < 127; i++){
		gotoxy(i,10); printf("%c", 205);
	}
	
	for(i = 6; i < 27; i++){
		gotoxy(27,i); printf("%c", 186);
	}
	
	for(i = 6; i < 27; i++){
		gotoxy(52,i); printf("%c", 186);
	}
	
	for(i = 6; i < 27; i++){
		gotoxy(77,i); printf("%c", 186);
	}
	
	for(i = 6; i < 27; i++){
		gotoxy(102,i); printf("%c", 186);
	}
	
	/*Cantos externos*/
	gotoxy(2,5); printf("%c",201);
	gotoxy(2,10); printf("%c",204);
	gotoxy(127,5); printf("%c",187);
	gotoxy(2,27); printf("%c",204);
	gotoxy(2,29); printf("%c",200);
	gotoxy(127,27); printf("%c",185);
	gotoxy(127,29); printf("%c",188);
	gotoxy(127,10); printf("%c",185);
	
	/*Juncoes linha y=10*/
	gotoxy(27,10); printf("%c",206);
	gotoxy(52,10); printf("%c",206);
	gotoxy(77,10); printf("%c",206);
	gotoxy(102,10); printf("%c",206);
	
	/*Juncoes linha y=5*/
	gotoxy(27,5); printf("%c",203);
	gotoxy(52,5); printf("%c",203);
	gotoxy(77,5); printf("%c",203);
	gotoxy(102,5); printf("%c",203);
	
	/*Juncoes linha y=27*/
	gotoxy(27,27); printf("%c",202);
	gotoxy(52,27); printf("%c",202);
	gotoxy(77,27); printf("%c",202);
	gotoxy(102,27); printf("%c",202);
	
	/*Juncoes linhas y=23 e y=25*/
	gotoxy(27,23); printf("%c",206);
	gotoxy(52,23); printf("%c",206);
	gotoxy(77,23); printf("%c",206);
	gotoxy(102,23); printf("%c",206);
	
	gotoxy(27,25); printf("%c",206);
	gotoxy(52,25); printf("%c",206);
	gotoxy(77,25); printf("%c",206);
	gotoxy(102,25); printf("%c",206);
	
	gotoxy(2,23); printf("%c",204);
	gotoxy(2,25); printf("%c",204);
	
	gotoxy(127,23); printf("%c",185);
	gotoxy(127,25); printf("%c",185);
	
	/*Linhas horizontais y=23 e y=25 por coluna*/
	//1
	for(i = 3; i < 27; i++){
		gotoxy(i,23); printf("%c", 205);
	}
	for(i = 3; i < 27; i++){
		gotoxy(i,25); printf("%c", 205);
	}	
	//2
	for(i = 28; i < 52; i++){
		gotoxy(i,23); printf("%c", 205);
	}
	for(i = 28; i < 52; i++){
		gotoxy(i,25); printf("%c", 205);
	}
	//3
	for(i = 53; i < 77; i++){
		gotoxy(i,23); printf("%c", 205);
	}
	for(i = 53; i < 77; i++){
		gotoxy(i,25); printf("%c", 205);
	}
	//4
	for(i = 78; i < 102; i++){
		gotoxy(i,23); printf("%c", 205);
	}
	for(i = 78; i < 102; i++){
		gotoxy(i,25); printf("%c", 205);
	}
	//5
	for(i = 103; i < 127; i++){
		gotoxy(i,23); printf("%c", 205);
	}
	for(i = 103; i < 127; i++){
		gotoxy(i,25); printf("%c", 205);
	}
}




/*Desenha os rotulos estaticos de uma coluna de processador na tela de simulacao*/
void FrontDesenhaMolduraProcessador(int pos){
    int x = 4 + (pos - 1) * 25;

    textcolor(13); gotoxy(x, 6);  printf("ID: %d", pos);
    textcolor(15); gotoxy(x, 7);  printf("TAR:");
    textcolor(8); gotoxy(x, 8);  printf("PRIO:");
    textcolor(9); gotoxy(x, 9);  printf("T.EXEC:");

    textcolor(9); gotoxy(x, 11); printf("FILA PROCESSADOR %d", pos);
    gotoxy(x, 12); printf("[01] -> ");
    gotoxy(x, 13); printf("[02] -> ");
    gotoxy(x, 14); printf("[03] -> ");
    gotoxy(x, 15); printf("[04] -> ");
    gotoxy(x, 16); printf("[05] -> ");
    gotoxy(x, 17); printf("[06] -> ");
    gotoxy(x, 18); printf("[07] -> ");
    gotoxy(x, 19); printf("[08] -> ");
    gotoxy(x, 20); printf("[09] -> ");
    gotoxy(x, 21); printf("[10] -> ");
    gotoxy(x, 22); printf("[11] -> ");

    textcolor(13); gotoxy(x, 26); printf("TOT. FILA:"); textcolor(15);
}

/*Chama FrontDesenhaMolduraProcessador para a posicao informada*/
void FrontChamaMolduraProcessador(int pos){

	switch(pos){
		case 1:
			FrontDesenhaMolduraProcessador(pos);
			break;
		case 2:
			FrontDesenhaMolduraProcessador(pos);
			break;
		case 3:
			FrontDesenhaMolduraProcessador(pos);
			break;
		case 4:
			FrontDesenhaMolduraProcessador(pos);
			break;
		case 5:
			FrontDesenhaMolduraProcessador(pos);
			break;
	}
}

/*Exibe ENTROU ou SAIU na linha de IO do processador*/
void FrontExibeIO(int pos, char IO){
	// IO ---> 'I' input, 'O' output
	
	int x = 4 + (pos - 1) * 25; // Calcula coluna que vou inserir ENTROU/SAIU
	
	if(IO == 'I'){
		textcolor(2); gotoxy(x, 24); printf("ENTROU");
	}
	else{
		textcolor(4); gotoxy(x+18, 24); printf("SAIU");
	}
	
	textcolor(15);
}

/*Desenha a moldura completa da tela de estatisticas*/
void FrontMenuEstatisticas() {
    int i;

    textbackground(0);
    textcolor(15);

    /* LINHAS HORIZONTAIS */
    
    // topo
    for(i = 2; i < 128; i++) { 
		gotoxy(i,  5);
		printf("%c", 205); 
	}
	
	// abaixo do título
    for(i = 3; i < 127; i++) { 
		gotoxy(i,  7);
		printf("%c", 205); 
	} 
	
	// abaixo dos cabeçalhos
    for(i = 3; i < 127; i++) { 
		gotoxy(i,  9); 
		printf("%c", 205); 
	}
	
	// abaixo do bloco status
    for(i = 3; i < 127; i++) { 
		gotoxy(i, 15);
		printf("%c", 205); 
	} 
	
	// abaixo do label tmp/tipo
    for(i = 3; i < 127; i++) { 
		gotoxy(i, 17);
		printf("%c", 205); 
	} 
	
	// abaixo dos tempos/tipo
    for(i = 3; i < 127; i++) { 
		gotoxy(i, 22);
		printf("%c", 205); 
	} 
	
	// abaixo do label tot/tipo
    for(i = 3; i < 127; i++) { 
		gotoxy(i, 24);
		printf("%c", 205); 
	} 
	
	// base
    for(i = 2; i < 128; i++) { 
		gotoxy(i, 29);
		printf("%c", 205); 
	} 

    /* COLUNAS VERTICAIS  */
    for(i = 6; i < 29; i++) {
        gotoxy(  2, i); printf("%c", 186); // borda esquerda
        gotoxy(127, i); printf("%c", 186); // borda direita
    }

    for(i = 8; i < 29; i++) {
        gotoxy( 27, i); printf("%c", 186); // divisória proc 1|2
        gotoxy( 52, i); printf("%c", 186); // divisória proc 2|3
        gotoxy( 77, i); printf("%c", 186); // divisória proc 3|4
        gotoxy(102, i); printf("%c", 186); // divisória proc 4|5
    }

    /* CANTOS EXTERNOS */
    gotoxy(  2,  5); printf("%c", 201); 
    gotoxy(127,  5); printf("%c", 187); 
    gotoxy(  2, 29); printf("%c", 200);
    gotoxy(127, 29); printf("%c", 188);

    /*Juncoes y=7*/
    gotoxy(  2,  7); printf("%c", 204);
    gotoxy(127,  7); printf("%c", 185);
    gotoxy( 27,  7); printf("%c", 203);
    gotoxy( 52,  7); printf("%c", 203);
    gotoxy( 77,  7); printf("%c", 203);
    gotoxy(102,  7); printf("%c", 203);
	
	/*Juncoes y=9*/
    gotoxy(  2,  9); printf("%c", 204); 
    gotoxy(127,  9); printf("%c", 185); 
    gotoxy( 27,  9); printf("%c", 206); 
    gotoxy( 52,  9); printf("%c", 206); 
    gotoxy( 77,  9); printf("%c", 206); 
    gotoxy(102,  9); printf("%c", 206); 
	
	/*Juncoes y=15*/	
    gotoxy(  2, 15); printf("%c", 204); 
    gotoxy(127, 15); printf("%c", 185); 
    gotoxy( 27, 15); printf("%c", 206); 
    gotoxy( 52, 15); printf("%c", 206); 
    gotoxy( 77, 15); printf("%c", 206); 
    gotoxy(102, 15); printf("%c", 206); 

    /*Juncoes y=17*/
	gotoxy(  2, 17); printf("%c", 204); 
    gotoxy(127, 17); printf("%c", 185); 
    gotoxy( 27, 17); printf("%c", 206); 
    gotoxy( 52, 17); printf("%c", 206); 
    gotoxy( 77, 17); printf("%c", 206); 
    gotoxy(102, 17); printf("%c", 206); 

    /*Juncoes y=22*/
	gotoxy(  2, 22); printf("%c", 204); 
    gotoxy(127, 22); printf("%c", 185); 
    gotoxy( 27, 22); printf("%c", 206); 
    gotoxy( 52, 22); printf("%c", 206); 
    gotoxy( 77, 22); printf("%c", 206);
    gotoxy(102, 22); printf("%c", 206);

    /*Juncoes y=24*/
	gotoxy(2,24); printf("%c", 204); 
    gotoxy(127, 24); printf("%c", 185); 
    gotoxy(27, 24); printf("%c", 206); 
    gotoxy(52, 24); printf("%c", 206); 
    gotoxy(77, 24); printf("%c", 206); 
    gotoxy(102, 24); printf("%c", 206); 

    /*Juncoes y=29 fechando as 5 colunas*/
	gotoxy(27,29); printf("%c", 202); 
    gotoxy(52,29); printf("%c", 202); 
    gotoxy(77,29); printf("%c", 202); 
    gotoxy(102,29); printf("%c", 202); 

    /*Titulos*/
    gotoxy(10,6); printf("ESTATISTICAS");
    gotoxy(92,6); printf("TOTAL DE TAREFAS EXECUTADAS :");
}

/*Desenha os rotulos estaticos de uma coluna de processador na tela de estatisticas*/
void FrontDesenhaColEstatistica(int pos) {
    int x;

    switch(pos) {
        case 1: x =  4; break;
        case 2: x = 29; break;
        case 3: x = 54; break;
        case 4: x = 79; break;
        case 5: x = 104; break;
    }

    /*Cabecalho y=8*/
    textcolor(13);
    switch(pos) {
        case 1: gotoxy(  8, 8); printf("PROCESSADOR 1"); break;
        case 2: gotoxy( 33, 8); printf("PROCESSADOR 2"); break;
        case 3: gotoxy( 58, 8); printf("PROCESSADOR 3"); break;
        case 4: gotoxy( 83, 8); printf("PROCESSADOR 4"); break;
        case 5: gotoxy(108, 8); printf("PROCESSADOR 5"); break;
    }
    textcolor(15);

   /*Bloco status y=10..14*/
    textcolor(7);
    gotoxy(x, 10); printf("STATUS       :");
    gotoxy(x, 11); printf("TAR. EXEC    :");
    gotoxy(x, 12); printf("TAR. FILA    :");
    gotoxy(x, 13); printf("TMP.MEDIO DE EXC");
    gotoxy(x, 14); printf("POR TAREFA   :");
    textcolor(15);

    /* tempo médio por tipo  y=16 */
    textcolor(9); gotoxy(x+1, 16); printf("TMP.MED EXEC P/TIPO:"); textcolor(15);

    /* Rótulos de tempo por tipo  y=18..21 */
    textcolor(7);
    gotoxy(x, 18); printf("LEITURA      :");
    gotoxy(x, 19); printf("IMPRESSAO    :");
    gotoxy(x, 20); printf("GRAV. INT    :");
    gotoxy(x, 21); printf("GRAV. EXT    :");
    textcolor(15);

    /* contagem por tipo  y=23 */
    textcolor(9); gotoxy(x+1, 23); printf("TOT.TAR EXEC P/TIPO:"); textcolor(15);

    /* Rótulos de contagem por tipo  y=25..28 */
    textcolor(7);
    gotoxy(x, 25); printf("LEITURA      :");
    gotoxy(x, 26); printf("IMPRESSAO    :");
    gotoxy(x, 27); printf("GRAV. INT    :");
    gotoxy(x, 28); printf("GRAV. EXT    :");
    textcolor(15);
}

/*Chama FrontDesenhaColEstatistica para a posicao informada*/
void FrontChamaColEstatistica(int pos) {
    switch(pos) {
        case 1: FrontDesenhaColEstatistica(pos); break;
        case 2: FrontDesenhaColEstatistica(pos); break;
        case 3: FrontDesenhaColEstatistica(pos); break;
        case 4: FrontDesenhaColEstatistica(pos); break;
        case 5: FrontDesenhaColEstatistica(pos); break;
    }
}


/*Atualiza o bloco de status de uma coluna de processador (pos: 1..5)*/
void FrontAtualizaStatusProc(int pos, int status, int tarefasExec, int tarefasNaFila, float tmpMedExec) {
    int x;
    
    switch(pos) {
        case 1: x =  4; break;
        case 2: x = 29; break;
        case 3: x = 54; break;
        case 4: x = 79; break;
        case 5: x = 104; break;
    }
    
	if(status == 1){
		textcolor(4); gotoxy(x + 15, 10); printf("OCUPADO");
	}
	else{
		textcolor(2); gotoxy(x + 15, 10); printf("OCIOSO");
	}
	textcolor(15);
    
    gotoxy(x + 15, 11); printf("%4d",   tarefasExec);
    gotoxy(x + 15, 12); printf("%4d",   tarefasNaFila);
    gotoxy(x + 15, 14); printf("%6.2f", tmpMedExec);
}

/*Atualiza os tempos medios por tipo de uma coluna de processador (pos: 1..5)*/
void FrontAtualizaTempoPorTipoProc(int pos, float tLeitura, float tImpressao, float tGravInt, float tGravExt) {
    int x;
    switch(pos) {
        case 1: x =  4; break;
        case 2: x = 29; break;
        case 3: x = 54; break;
        case 4: x = 79; break;
        case 5: x = 104; break;
    }
    gotoxy(x + 15, 18); printf("%6.2f", tLeitura);
    gotoxy(x + 15, 19); printf("%6.2f", tImpressao);
    gotoxy(x + 15, 20); printf("%6.2f", tGravInt);
    gotoxy(x + 15, 21); printf("%6.2f", tGravExt);
}

/* Atualiza contagem de tarefas por tipo de um processador (pos 1..5) */
void FrontAtualizaContagemPorTipoProc(int pos, int cLeitura, int cImpressao, int cGravInt, int cGravExt) {
    int x;
    switch(pos) {
        case 1: x =  4; break;
        case 2: x = 29; break;
        case 3: x = 54; break;
        case 4: x = 79; break;
        case 5: x = 104; break;
    }
    gotoxy(x + 15, 25); printf("%4d", cLeitura);
    gotoxy(x + 15, 26); printf("%4d", cImpressao);
    gotoxy(x + 15, 27); printf("%4d", cGravInt);
    gotoxy(x + 15, 28); printf("%4d", cGravExt);
}

/*Atualiza o total geral de tarefas no canto direito do titulo*/
void FrontAtualizaTotalGeralEstatisticas(int totalGeral) {
    gotoxy(122, 6); printf("%04d", totalGeral);
}

/*Desenha o menu de pausa centralizado na tela*/
void FrontMenuPausa(){
	int i;
	textcolor(15);
	FrontBordaFixa();
	FrontBox();
	
	gotoxy(58,12); textcolor(1); printf("Menu de Pausa");
	gotoxy(48,14); textcolor(9); printf("[A]"); textcolor(15); printf("-"); textcolor(8); printf("Alterar Qtde de Processadores");
	gotoxy(48,15); textcolor(9); printf("[B]"); textcolor(15); printf("-"); textcolor(8); printf("Alterar Tempo de Entrada");
	gotoxy(48,16); textcolor(9); printf("[C]"); textcolor(15); printf("-"); textcolor(8); printf("Finalizar Simulacao");
	gotoxy(48,17); textcolor(9); printf("[D]"); textcolor(15); printf("-"); textcolor(8); printf("Retomar Simulacao");
	gotoxy(48,18); textcolor(9); printf("[E]"); textcolor(15); printf("-"); textcolor(8); printf("Estatisticas Atuais");
	textcolor(15); gotoxy(48,20); printf("=> ");
}

/*Menu inicial que pergunta se o usuario deseja iniciar a simulacao*/
void FrontMenuIniciarSimulacao() {
	char op;
	
	do{
		
		FrontLimpaTela();
		FrontBordaFixa();
		FrontBox();
		FrontBoxMensagem(3);
		
		fflush(stdin);
		op = toupper(getch());
		
		switch(op){
			case 'S':
				FrontLimpaBox();
				Executar();
				break;
			case 'N':
				FrontLimpaTela();
				FrontEncerrando();
				break;
			case 'I':
				FrontLimpaTela();
				FrontSobre();
				fflush(stdin);
				getch();
				break;
		}
	}while(op != 'N');
}

/*Solicita e valida a quantidade de processadores*/
void FrontQuantidadeProcs(int &qtdeProcs) {
	int isValid;
	char isFirstReqProc = 'S';
	
	FrontBox();
	FrontBoxMensagem(1);
	
	do{
		if(isFirstReqProc == 'N'){
			FrontLimpaPedido(1);
			FrontExibeMsgErro(1);
			getch();
			FrontLimpaMsgErro(1);
		}
		isFirstReqProc = 'N';

		FrontPosicionaCursorBox(1);
		fflush(stdin);
		isValid = scanf("%d", &qtdeProcs);
		if(isValid == 0){
			qtdeProcs = -1;
		}	
	}while(!(qtdeProcs >= 1 && qtdeProcs <= 5));
}

/*Solicita e valida o tempo de entrada de tarefas*/
void FrontQuantidadeTempoEntrada(int &tempEspera){
	
	int isValid;
	char isFirstReqProc = 'S';
	
	FrontBox();
	
	/* Texto do BOX */
    gotoxy(55,14); printf("Digite o tempo de");
    gotoxy(54,15); printf("entrada de tarefas:");
    gotoxy(59, 16); printf("(");
    textcolor(2); printf("MIN");
    textcolor(15); printf(": 1)");
    gotoxy(52,19); printf("=> ");
    textcolor(15);
	
	do{
		if(isFirstReqProc == 'N'){
			FrontLimpaPedido(1);
			FrontExibeMsgErro(1);
			getch();
			FrontLimpaMsgErro(1);
		}
		isFirstReqProc = 'N';
		FrontPosicionaCursorBox(1);
		fflush(stdin);
		isValid = scanf("%d", &tempEspera);
		if(isValid == 0){
			tempEspera = -1;
		}	
	}while(!(tempEspera >= 1));
}

/*Exibe os dados configurados e permite ao usuario confirmar ou alterar antes de iniciar*/
void FrontConfirmaDadosSimulacao(int &qtdeProcs, int &tempEspera){

	char op;
	textcolor(15);
	
	do{
		FrontLimpaBox();
		gotoxy(56,12); printf("Dados Simulacao:");
		gotoxy(48,14); printf("[%d] Qtde de Processadores", qtdeProcs);
		gotoxy(48,15); printf("[%d] Tempo Entrada ", tempEspera);
		gotoxy(48,16); printf("--------------------------------");
		gotoxy(48,17); printf("[P]-Alterar Qtde de Processadores");
		gotoxy(48,18); printf("[T]-Alterar Tempo de Entrada");
		gotoxy(48,19); textcolor(2); printf("[I]"); textcolor(15); printf("-Iniciar Simulacao");
		gotoxy(48,20); printf("=> ");
		textcolor(15);		
		
		
		fflush(stdin);
		op = toupper(getch());
		switch(op){
			case 'P':
				FrontLimpaBox();
				FrontQuantidadeProcs(qtdeProcs);
				break;
			case 'T':
				FrontLimpaBox();
				FrontQuantidadeTempoEntrada(tempEspera);
				break;
		}
	}while(op != 'I');
}

/* Implementacao - Backend */

/* Zera todos os campos do processador no indice i inclusive fila e contadores */
void InitProcessadores(TpProcessador Procs[], int i){

	int j;

	/*Inicializa fila de cada processador*/
	Inicializar(Procs[i].Fila);

	Procs[i].Ocupado        = 0;
	Procs[i].SomaTempo      = 0;
	Procs[i].TempoRestante  = 0;
	Procs[i].TotalExecutadas = 0;
	Procs[i].Removendo = 0;

	/* Inicializa vetores de estatisticas por processador com 0 */
	for(j = 0; j < 4; j++){
		Procs[i].TotalTempoTipo[j] = 0;
		Procs[i].TotalQtdTipo[j]   = 0;
	}
}

/*Le uma linha do arquivo no formato Nome;TempoExecucao;Prioridade e preenche a struct*/
TpTarefa LeTarefa(FILE *PtrArq, TpTarefa &T){

	fscanf(PtrArq, "%[^;];%d;%d\n", T.NomeTarefa, &T.TempoExecucao, &T.Prioridade);

	return T;
}

/*Retorna o indice do processador com menos tarefas na fila dentre os nao marcados para remocao*/
int MenorFila(TpProcessador Procs[], int qtdeProcs){

    int i, menor = -1;

    for(i = 0; i < qtdeProcs; i++){

        if(Procs[i].Removendo == 0){

            if(menor == -1){
                menor = i;
            }
            else{
                if(Procs[i].Fila.Fim < Procs[menor].Fila.Fim){
                    menor = i;
                }
            }
        }
    }

    return menor;
}

/*Retorna 1 se todos os processadores estao ociosos e com filas vazias ou 0 caso contrario*/
int ProcessadoresExecutando(TpProcessador Procs[], int qtdeProcs){

	int i;
	int isOcupado = 1;
	char parar = 'N';

	for(i = 0; i < qtdeProcs && parar == 'N'; i++){

		/* Se qualquer processador estiver ocupado ou com fila ainda ha trabalho */
		if(Procs[i].Ocupado == 1 || !FilaVazia(Procs[i].Fila.Fim)){
			isOcupado = 0;
			parar = 'S';
		}
	}

	return isOcupado; /* Sistema completamente ocioso */
}

/*Retorna 1 se todas as filas estiverem vazias ou 0 se ao menos uma tiver tarefa*/
int TodasFilasVazias(TpProcessador Procs[], int qtdeProcs){

	int i;
	char isEmpty = 'S';
	char parar = 'N';

	for(i = 0; i < qtdeProcs && parar == 'N'; i++){

		if(!FilaVazia(Procs[i].Fila.Fim)){
			isEmpty = 'N';
			parar = 'S';
		}
	}
	if(isEmpty == 'S')
		return 1;
	else
		return 0;
	
}

/*A cada 20ut reduz o tempo de entrada se metade ou mais dos processadores estiver ociosa*/
void AjusteAutomatico(int tempAtual, int &tempEntrada, TpProcessador Procs[], int qtdeProcs){

	int i, livres = 0;

	/* Executa somente nos multiplos de 20 para nao verificar a todo instante */
	if(tempAtual % 20 == 0){

		/*Conta Processadores Livres*/
		for(i = 0; i < qtdeProcs; i++){

			if(Procs[i].Ocupado == 0){
				livres++;
			}
		}

		/* Multiplica por 2 para evitar divisao inteira que causaria erro com 1 processador
		Se metade ou mais esta livre o sistema esta ocioso diminui o tempo de entrada */
		if(livres * 2 >= qtdeProcs){

			if(tempEntrada > 1){
				tempEntrada--;
			}
		}
	}
}

/*Avanca um ciclo de tempo em todos os processadores e inicia a proxima tarefa se disponivel*/
void AtualizaProcessadores(int qtdeProcs, TpProcessador Procs[]){

	int i, p, posIO;

	for(i = 0; i < qtdeProcs; i++){

		/*Se esta executando*/
		if(Procs[i].Ocupado == 1){

			/*Decrementa o tempo*/
			Procs[i].TempoRestante--;

			/*Finalizou Execucao*/
			if(Procs[i].TempoRestante == 0){

				/*Libera processador e contabiliza tarefa finalizada*/
				Procs[i].Ocupado = 0;
				Procs[i].TotalExecutadas++;
			}
		}

		/* Esta Livre >> busca proxima tarefa na fila se houver */
		if(Procs[i].Ocupado == 0){

			if(Procs[i].Removendo == 0){
				if(!FilaVazia(Procs[i].Fila.Fim)){
					
					// i eh o processador
					posIO = i + 1;
					FrontExibeIO(posIO, 'O');
					
					/* Retira do inicio pois e a de maior prioridade numero menor */
					Procs[i].Atual        = Retirar(Procs[i].Fila);
					Procs[i].TempoRestante = Procs[i].Atual.TempoExecucao;
					Procs[i].Ocupado      = 1;
	
					/*Atualiza Estatisticas*/
					Procs[i].SomaTempo += Procs[i].Atual.TempoExecucao;
	
					p = Procs[i].Atual.Prioridade - 1; /*Ajusta indice do vetor 0..3*/
	
					Procs[i].TotalTempoTipo[p] += Procs[i].Atual.TempoExecucao;
					Procs[i].TotalQtdTipo[p]++;
				}
			}
		}
	}
}

/*Remove do vetor os processadores marcados que terminaram sua tarefa atual*/
void VerificaRemocaoPendente(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos, char isExibir){
    while(qtdeProcs > 0 && Procs[qtdeProcs - 1].Removendo == 1 && Procs[qtdeProcs - 1].Ocupado == 0){
        totalRemovidos += Procs[qtdeProcs - 1].TotalExecutadas;
        if(isExibir == 'S')
        	FrontLimpaColProcessador(qtdeProcs);
        qtdeProcs--;
    }
}


/*Adiciona novos processadores a partir do indice atual ate o maximo de 5*/
void AddProcs(int &qtdeProcs, TpProcessador Procs[]){

	int qtdAdd;
	int i;

	char exibeMsg = 'N'; /* N-Nenhuma mensagem | V-Valido | I-Invalido */
	
	FrontLimpaBox();
	if(qtdeProcs != 5){
		// Msg Titulo
		FrontBoxMensagem(7);
		
		do{
			
			//Plota QTDE MAX
			gotoxy(66,17); printf("%d", 5-qtdeProcs);
			
			
			FrontLimpaPedido(7);
			
			/* Exibe feedback da iteracao anterior antes de pedir novo valor */
			if(exibeMsg != 'N'){
	
				if(exibeMsg == 'V'){
					gotoxy(53, 21); textcolor(2); printf("[ Adicionei %d Proc(s) ]", qtdAdd);
					gotoxy(47,22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
					textcolor(15);
					
					fflush(stdin);
					getch();
					
					//Limpa relacionados a adicao de itens
					gotoxy(53,21); printf("                        ");
					gotoxy(47,22); printf("                                   ");
				}
				else{
					FrontExibeMsgErro(7);
					fflush(stdin);
					getch();
					FrontLimpaMsgErro(7);
				}
			}

			if(qtdeProcs == 5){
				
				FrontLimpaBox();
				gotoxy(49, 16); textcolor(4); printf("[ Nao Eh Possivel ADD. Cheio! ]");
				gotoxy(47, 18); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
				qtdAdd = 0;
				fflush(stdin);
				getch();
			}
			else{
				FrontPosicionaCursorBox(7);
				fflush(stdin);
				scanf("%d", &qtdAdd);
	
				/* Valida se o total resultante fica entre 2 e 5 processadores */
				if(qtdAdd + qtdeProcs <= 5 && qtdAdd + qtdeProcs > 1){
	
					/* Inicializa somente os indices novos a partir de qtdeProcs */
					for(i = qtdeProcs; i < qtdAdd + qtdeProcs; i++){
						InitProcessadores(Procs, i);
					}
					
					qtdeProcs += qtdAdd;
	
					exibeMsg = 'V'; /*Qtde valida*/
	
				}
				else{
					exibeMsg = 'I'; /*Qtde invalida*/
				}
			}
			
			
		}while(qtdAdd != 0);
		
		qtdeProcs = qtdeProcs + qtdAdd;
		
	}
	else{
		// Quero adicionar, mas ja estou cheio ---> Mensagem de Erro
		gotoxy(49, 16); textcolor(4); printf("[ Nao Eh Possivel ADD. Cheio! ]");
		gotoxy(47, 18); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
		fflush(stdin);
		getch();
	}

	
}

/*Remove os ultimos processadores do vetor redistribuindo suas tarefas para os restantes*/
void RemoveProcs(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos){

    int qtdDelet;
    int i, marcados;
    int entrada;
    int procsAtivos;
    TpTarefa Aux;
    char exibeMsg = 'N';
    char isExibir = 'N';

    /* Conta processadores ativos (nao marcados p/ remocao) */
    procsAtivos = 0;
    for(i = 0; i < qtdeProcs; i++){
        if(Procs[i].Removendo == 0){
            procsAtivos++;
        }
    }

    FrontLimpaBox();
    if(procsAtivos != 1){
        FrontBoxMensagem(8);

        do{
            /* Recalcula ativos */
            procsAtivos = 0;
            for(i = 0; i < qtdeProcs; i++){
                if(Procs[i].Removendo == 0){
                    procsAtivos++;
                }
            }

            gotoxy(66, 17); printf("%d", procsAtivos - 1);

            FrontLimpaPedido(8);

            if(exibeMsg != 'N'){

                if(exibeMsg == 'V'){
                    gotoxy(54, 21); textcolor(2); printf("[ Removi %d Proc(s) ]", qtdDelet);
                    gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
                    textcolor(15);

                    fflush(stdin);
                    getch();

                    gotoxy(54, 21); printf("                      ");
                    gotoxy(47, 22); printf("                                   ");
                }
                else{
                    FrontExibeMsgErro(8);
                    fflush(stdin);
                    getch();
                    FrontLimpaMsgErro(8);
                }
            }

            if(procsAtivos == 1){
                FrontLimpaBox();
                gotoxy(50, 16); textcolor(4); printf("[ Nao Eh Possivel REM. Min! ]");
                gotoxy(47, 18); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
                qtdDelet = 0;
                fflush(stdin);
                getch();
            }
            else{
                FrontPosicionaCursorBox(8);
                fflush(stdin);
                scanf("%d", &qtdDelet);

                if(qtdDelet != 0 && procsAtivos - qtdDelet >= 1){

                    marcados = 0;
                    for(i = qtdeProcs - 1; i >= 0 && marcados < qtdDelet; i--){
                        if(Procs[i].Removendo == 0){
                            Procs[i].Removendo = 1;

                            while(!FilaVazia(Procs[i].Fila.Fim)){
                                Aux     = Retirar(Procs[i].Fila);
                                entrada = MenorFila(Procs, qtdeProcs);
                                Inserir(Procs[entrada].Fila, Aux);
                            }

                            marcados++;
                        }
                    }

                    exibeMsg = 'V';
                }
                else if(qtdDelet != 0){
                    exibeMsg = 'I';
                }
            }

        }while(qtdDelet != 0);
    }
    else{
        gotoxy(50, 16); textcolor(4); printf("[ Nao Eh Possivel REM. Min! ]");
        gotoxy(47, 18); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
        fflush(stdin);
        getch();
    }

    /* Remove imediatamente os ociosos DEPOIS que o dialog fechou */
    VerificaRemocaoPendente(qtdeProcs, Procs, totalRemovidos, isExibir);
}


/*Pergunta se o usuario deseja adicionar ou remover processadores e chama a funcao correta*/
void AlterarQtdeProcs(int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos){

    char op, primeiraVez = 'S';
    FrontLimpaBox();
    FrontBoxMensagem(6);

    do{
        if(primeiraVez == 'N'){
            FrontExibeMsgErro(6);
            getch();
            FrontLimpaMsgErro(6);
        }

        primeiraVez = 'N';

        FrontPosicionaCursorBox(6);
        fflush(stdin);
        op = toupper(getch());
    }while(op != 'R' && op != 'A');

    if(op == 'R'){
        RemoveProcs(qtdeProcs, Procs, totalRemovidos);
    }
    else{
        AddProcs(qtdeProcs, Procs);
    }
}


/*Solicita e valida um novo intervalo de insercao de tarefas*/
void AlterarTempoEntrada(int &tempEntrada){

    int novoTempo;
    char exibeMsg = 'N';
    char sair = 'N';

    FrontLimpaBox();
    FrontBoxMensagem(9);

    do{
        FrontLimpaPedido(9);

        if(exibeMsg != 'N'){

            if(exibeMsg == 'V'){
                gotoxy(52, 21); textcolor(2); printf("[ Tempo alterado p/ %d ]", novoTempo);
                gotoxy(47, 22); textcolor(8); printf("[ Aperte Qualquer Tecla P/ Seguir ]");
                textcolor(15);

                fflush(stdin);
                getch();

                gotoxy(52, 21); printf("                          ");
                gotoxy(47, 22); printf("                                   ");
                
                sair = 'S';
            }
            else{
                FrontExibeMsgErro(9);
                fflush(stdin);
                getch();
                FrontLimpaMsgErro(9);
            }
        }
        
        if(sair == 'N'){
	        FrontPosicionaCursorBox(9);
	        fflush(stdin);
	        scanf("%d", &novoTempo);
	
	        if(novoTempo != 0 && novoTempo >= 1){
	            tempEntrada = novoTempo;
	            exibeMsg = 'V';
	        }
	        else 
				if(novoTempo != 0){
	            	exibeMsg = 'I';
	        	}
        }

    }while(novoTempo != 0 && sair == 'N');
}


/* Mantem o menu de pausa aberto ate o usuario escolher Retomar ou Encerrar */
void ExecPausa(char &fim, int &tempEntrada, int &qtdeProcs, TpProcessador Procs[], int &totalRemovidos){
	
	char redesenhar = 'N';
	char limpaTelaInteira = 'N';
	int j;

	char op;
	
	FrontLimpaTela();
	FrontMenuPausa();
	
	do{
		if(redesenhar == 'S'){
			if(limpaTelaInteira == 'S'){
				FrontLimpaTela();
				limpaTelaInteira = 'N';
			}
			
			FrontLimpaBox();
			FrontMenuPausa();	
			redesenhar = 'N';
		}
		
		FrontPosicionaCursorBox(2);
		fflush(stdin);
		op = toupper(getch());

		switch(op){

			case 'A':{
				/* Adiciona ou Remove Processadores */
				AlterarQtdeProcs(qtdeProcs, Procs, totalRemovidos);
				redesenhar = 'S';
				break;
			}

			case 'B':{
				/* Altera Tempo de Entrada de Tarefas */
				AlterarTempoEntrada(tempEntrada);
				redesenhar = 'S';
				break;
			}

			case 'C':{
				/* Altera fim para encerrar simulacao */
				fim = 'S';
				break;
			}

            case 'E':{
                EstatisticasAtuais(Procs, qtdeProcs, totalRemovidos);
                redesenhar = 'S';
                limpaTelaInteira = 'S';
                break;
            }

			/* D nao tem case pois apenas sai do loop retomando a simulacao */
		}

	}while(op != 'D' && op != 'C'); /*Retomar ou encerrar simulacao*/
}

/*Calcula e exibe as estatisticas dos processadores ativos no momento da pausa*/
void EstatisticasAtuais(TpProcessador Procs[], int qtdeProcs, int totalRemovidos){

    int i, pos, totalGeral = 0;
    float tmpMedExec;
    float tLeitura, tImpressao, tGravInt, tGravExt;

    FrontLimpaTela();
    FrontMenuEstatisticas();

    for(i = 0; i < qtdeProcs; i++){

        pos = i + 1;

        FrontChamaColEstatistica(pos);

        /* Calcula tempo medio geral */
        tmpMedExec = 0.0;
        if(Procs[i].TotalExecutadas > 0){
            tmpMedExec = (float)Procs[i].SomaTempo / Procs[i].TotalExecutadas;
        }

        FrontAtualizaStatusProc(pos,
            Procs[i].Ocupado,
            Procs[i].TotalExecutadas,
            Procs[i].Fila.Fim + 1,
            tmpMedExec);

        /* Calcula tempo medio por tipo */
        tLeitura = 0.0;
        if(Procs[i].TotalQtdTipo[0] > 0){
            tLeitura = (float)Procs[i].TotalTempoTipo[0] / Procs[i].TotalQtdTipo[0];
        }

        tImpressao = 0.0;
        if(Procs[i].TotalQtdTipo[1] > 0){
            tImpressao = (float)Procs[i].TotalTempoTipo[1] / Procs[i].TotalQtdTipo[1];
        }

        tGravInt = 0.0;
        if(Procs[i].TotalQtdTipo[2] > 0){
            tGravInt = (float)Procs[i].TotalTempoTipo[2] / Procs[i].TotalQtdTipo[2];
        }

        tGravExt = 0.0;
        if(Procs[i].TotalQtdTipo[3] > 0){
            tGravExt = (float)Procs[i].TotalTempoTipo[3] / Procs[i].TotalQtdTipo[3];
        }

        FrontAtualizaTempoPorTipoProc(pos, tLeitura, tImpressao, tGravInt, tGravExt);

        FrontAtualizaContagemPorTipoProc(pos,
            Procs[i].TotalQtdTipo[0],
            Procs[i].TotalQtdTipo[1],
            Procs[i].TotalQtdTipo[2],
            Procs[i].TotalQtdTipo[3]);

        totalGeral += Procs[i].TotalExecutadas;
    }

	totalGeral += totalRemovidos;
    FrontAtualizaTotalGeralEstatisticas(totalGeral);

    fflush(stdin);
    getch();
}

/*Calcula e exibe as estatisticas finais apos o encerramento da simulacao*/
void EstatisticasFinais(TpProcessador Procs[], int qtdeProcs, int totalRemovidos){
    int i, pos, totalGeral = 0;
    float tmpMedExec;
    float tLeitura, tImpressao, tGravInt, tGravExt;

    FrontLimpaTela();
    FrontMenuEstatisticas();
    
    // Titulo diferenciado para finais
    gotoxy(10,6); printf("ESTATISTICAS FINAIS");
    

    for(i = 0; i < qtdeProcs; i++){
        pos = i + 1;
        FrontChamaColEstatistica(pos);

        tmpMedExec = 0.0;
        if(Procs[i].TotalExecutadas > 0){
            tmpMedExec = (float)Procs[i].SomaTempo / Procs[i].TotalExecutadas;
        }

        FrontAtualizaStatusProc(pos, Procs[i].Ocupado, Procs[i].TotalExecutadas, Procs[i].Fila.Fim + 1, tmpMedExec);

        tLeitura = 0.0;
        if(Procs[i].TotalQtdTipo[0] > 0){
            tLeitura = (float)Procs[i].TotalTempoTipo[0] / Procs[i].TotalQtdTipo[0];
        }

        tImpressao = 0.0;
        if(Procs[i].TotalQtdTipo[1] > 0){
            tImpressao = (float)Procs[i].TotalTempoTipo[1] / Procs[i].TotalQtdTipo[1];
        }

        tGravInt = 0.0;
        if(Procs[i].TotalQtdTipo[2] > 0){
            tGravInt = (float)Procs[i].TotalTempoTipo[2] / Procs[i].TotalQtdTipo[2];
        }

        tGravExt = 0.0;
        if(Procs[i].TotalQtdTipo[3] > 0){
            tGravExt = (float)Procs[i].TotalTempoTipo[3] / Procs[i].TotalQtdTipo[3];
        }

        FrontAtualizaTempoPorTipoProc(pos, tLeitura, tImpressao, tGravInt, tGravExt);
        FrontAtualizaContagemPorTipoProc(pos, Procs[i].TotalQtdTipo[0], Procs[i].TotalQtdTipo[1], Procs[i].TotalQtdTipo[2], Procs[i].TotalQtdTipo[3]);

        totalGeral += Procs[i].TotalExecutadas;
    }
    
    totalGeral += totalRemovidos;

    FrontAtualizaTotalGeralEstatisticas(totalGeral);

    fflush(stdin);
    getch();
}

/*Atualiza a tela de simulacao com os dados atuais de todos os processadores*/
void ExibirSistema(TpProcessador Procs[], int qtdeProcs, int tempo, char isPrimeiraIteracao){
    int i, j, x;
    char nomeTipo[12];
    if(isPrimeiraIteracao == 'S'){
        textcolor(11); gotoxy(59, 28); printf("Tempo:");
		textcolor(15); printf(" %05d", tempo);
    }
    
    textcolor(15);
    gotoxy(66, 28); printf("%05d", tempo);
    
    
    for(i = 0; i < qtdeProcs; i++){
        x = 4 + i * 25;
        textcolor(13); gotoxy(x+4, 6); printf("%-5d", i+1);
        textcolor(15);
        gotoxy(x+5, 7);
        if(Procs[i].Ocupado == 1){
        	textcolor(15);
            switch(Procs[i].Atual.Prioridade){
                case 1: strcpy(nomeTipo, "GRAV. EXT");    break;
                case 2: strcpy(nomeTipo, "GRAV. INT");  break;
                case 3: strcpy(nomeTipo, "IMPRESSAO");  break;
                case 4: strcpy(nomeTipo, "LEITURA");  break;
            }
            printf("%-14s", nomeTipo);
    
        }
		else {
            textcolor(8); printf("%-14s", "---"); textcolor(15);
        }
        gotoxy(x+6, 8);
        if(Procs[i].Ocupado == 1){
        	textcolor(8);
            printf("%-5d", Procs[i].Atual.Prioridade);
            textcolor(15);
        }
		else {
            textcolor(8); printf("%-5s", "-"); textcolor(15);
        }
        gotoxy(x+8, 9);
        if(Procs[i].Ocupado == 1){
            textcolor(9); printf("%-5d", Procs[i].TempoRestante); textcolor(15);
        }
		else {
            textcolor(8); printf("%-5s", "-"); textcolor(15);
        }
        for(j = 0; j < 11; j++){
            gotoxy(x+8, 12+j);
            if(j <= Procs[i].Fila.Fim){
            	textcolor(15);
                switch(Procs[i].Fila.Tarefas[j].Prioridade){
                    case 1: strcpy(nomeTipo, "GRAV. EXT");    break;
	                case 2: strcpy(nomeTipo, "GRAV. INT");  break;
	                case 3: strcpy(nomeTipo, "IMPRESSAO");  break;
	                case 4: strcpy(nomeTipo, "LEITURA");  break;
                }
                printf("%-11s", nomeTipo);
            }
			else {
                textcolor(8); printf("%-11s", "---"); textcolor(15);
            }
        }
        textcolor(13); gotoxy(x+11, 26); printf("%02d", Procs[i].Fila.Fim + 1); textcolor(15);
    }
}

/*Verifica se o arquivo de tarefas existe antes de iniciar e abre a simulacao*/
void Executar(){

	char NomeArquivo[] = "Tarefas.txt";

	FILE *PtrArq = fopen(NomeArquivo, "r");

	if(PtrArq != NULL){

		fclose(PtrArq);
		Simulacao(NomeArquivo);

	}
	else{
		//Se nao achou arquivo, encerra...
		FrontLimpaTela();
		FrontEncerrando();
	}
}


/* Simulacao: le tarefas do arquivo e distribui entre processadores a cada tempEntrada ut 
Encerra automaticamente quando o arquivo acabou as filas estao vazias e nenhum proc esta executamdo */
void Simulacao(char NomeArq[12]){

	TpTarefa aux;

	TpProcessador Procs[MAXPROCESSADORES];

	int tempAtual  = 0;
	int tempEntrada = 4;  /* Intervalo inicial entre insercoes de tarefas */
	int menor;
	int i, j, y;
	int totalRemovidos = 0;
	int filasVazias = 0;
	char fim = 'N'; /* N-Rodando | S-Encerrar */
	char redesenhar = 'N';
	FILE *PtrArq = fopen(NomeArq, "r");
	int qtdeProcs = -1;
	char isPrimeiraIteracao = 'S';
	int posIO;
	int limpaPosIO;
	
	// Quantos processadores ?
	FrontQuantidadeProcs(qtdeProcs);
	
	// É realmente isso que o user quer ?
	FrontConfirmaDadosSimulacao(qtdeProcs, tempEntrada);
	
	// Define Layout Simulacao ---> Front
	FrontLimpaTela();
	FrontMoldura();
	FrontMenuProcessadores();

	//Inicializa o vetor de Procs
	//Define o template da moldura por Proc
	for(i = 0; i < qtdeProcs; i++){
		y = i + 1;
		InitProcessadores(Procs, i);
		FrontChamaMolduraProcessador(y);
	}


	do{
		
		// Limpa ENTROU/SAIU
		for(limpaPosIO = 1; limpaPosIO < qtdeProcs + 1; limpaPosIO++){
			FrontLimpaExibeIO(limpaPosIO);
		}
		
		//Se foi pro MENU de pausa, na hora de voltar, precisa redesenhar moldura
		if(redesenhar == 'S'){
			FrontLimpaTela();
			FrontMoldura();
			FrontMenuProcessadores();
			
			// Desenha "CONTRATO" dos processadores
			for(i = 0; i < qtdeProcs; i++){
				y = i + 1;
				FrontChamaMolduraProcessador(y);
			}
			
			// Exibe tempo atual
			textcolor(11); gotoxy(59, 28); printf("Tempo:");
			textcolor(15); printf(" %05d", tempAtual);
			
			//Se ja redesenhou, seta flag como 'N'
			redesenhar = 'N';
		}
		
		/*Ajusta automaticamente o tempo de entrada*/
		AjusteAutomatico(tempAtual, tempEntrada, Procs, qtdeProcs);

		/* Insere tarefa no tempo 0 e depois a cada multiplo de tempEntrada */
		if(tempAtual == 0 || tempAtual % tempEntrada == 0){

			if(!feof(PtrArq)){

				aux = LeTarefa(PtrArq, aux);
				aux.TempoChegada = tempAtual;

				//Insere na menor fila
				menor = MenorFila(Procs, qtdeProcs);
				Inserir(Procs[menor].Fila, aux);
				
				// Exibe ENTROU
				posIO = menor + 1;
				FrontExibeIO(posIO,'I');
				
			}
		}

		//Atualiza execucao
		AtualizaProcessadores(qtdeProcs, Procs);
		
		VerificaRemocaoPendente(qtdeProcs, Procs, totalRemovidos, 'S');

		filasVazias = TodasFilasVazias(Procs, qtdeProcs);

		ExibirSistema(Procs, qtdeProcs, tempAtual, isPrimeiraIteracao);
		
		isPrimeiraIteracao = 'N';

		Sleep(1000); // 1ut

		tempAtual++;
		
		/* Apertou tecla durante simulacao ====> MENU de PAUSA */
		if(kbhit()){
			
			getch(); // Consome tecla que disparou kbhit()
			
			ExecPausa(fim, tempEntrada, qtdeProcs, Procs, totalRemovidos);
			
			//Seta flag como 'S', para na hora de voltar, redesenhar
			redesenhar = 'S';
		}

		// Verifica se vai encerrar simulacao
		if(fim == 'N'){
			// Encerra quando: arquivo acabou + filas vazias + nenhum processador executando
			if(feof(PtrArq) && filasVazias == 1 && ProcessadoresExecutando(Procs, qtdeProcs) == 1){
				fim = 'S';
			}
		}
		

	}while(fim == 'N');
	EstatisticasFinais(Procs, qtdeProcs, totalRemovidos);
	fflush(stdin);
}

/*Inicializa o programa exibindo a tela sobre e abrindo o menu inicial*/
void InitProgram() {
	FrontTopo();
	FrontBordaFixa();
	FrontMoldura();
	FrontSobre();
	
	fflush(stdin);
	getch();
	
	FrontMenuIniciarSimulacao();
}

int main(){
	InitProgram();
	return 0;
}

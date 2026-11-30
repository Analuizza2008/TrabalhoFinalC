#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdlib.h>

void limparTela() {
#if defined(_WIN32) || defined(_WIN64)
	system("cls");
#elif defined(__linux__) || defined(__APPLE__)
	system("clear");
#endif
}

struct cadastro{
	int codigo;
	char nome[60];
	int disciplina;
	float nota;
};


FILE *arquivo;

void salvarArquivo(struct cadastro aluno[], int c){
	
	arquivo = fopen("registros.txt", "a");
	
	fprintf(arquivo, "%d;", aluno[c].codigo);
	fprintf(arquivo, "%s;", aluno[c].nome);
	fprintf(arquivo, "%d;", aluno[c].disciplina);
	fprintf(arquivo, "%.2f\n", aluno[c].nota);
	
	fclose(arquivo);
}

void cadastrarAluno(struct cadastro aluno[], int *c){
	int qtdAlunoCad; //Quantidade de alunos a serem cadastrados
	int i;
	
	printf("\nQuantos alunos quer cadastrar? ");
	while(scanf("%d", &qtdAlunoCad) != 1) {
		fflush(stdin);
		printf("\nQuantidade invalida! \nDigite novamente: ");
		printf("\nQuantos alunos quer cadastrar? ");
		scanf("%d", &qtdAlunoCad);
	}
        		
	for(i = 0; i < qtdAlunoCad;  i++, (*c)++){
        aluno[*c].codigo = *c;
        
        printf("\n%i%c Aluno:\n\n", i+1, 186);
        
        printf("Digite o nome do aluno: ");
        fscanf(stdin, " %59[^\n]", aluno[*c].nome);
        fflush(stdin);
        
        printf("Disciplinas: \n	1 - Português \n	2 - Matemática \n	3 - Artes \n	4 - Ciências \nDigite a disciplina: ");
        scanf("%d", &aluno[*c].disciplina);
		while(aluno[*c].disciplina < 1 || aluno[*c].disciplina > 4){
    		fflush(stdin);
    		printf("Opção inválida! Digite novamente (1 a 4): ");
    		scanf("%d", &aluno[*c].disciplina);
		}

        printf("\nQual é a nota do aluno na disciplina? ");
        scanf("%f", &aluno[*c].nota);
        fflush(stdin);
        
        limparTela();
        
        salvarArquivo(aluno, *c);
	}
}

void listarAluno(struct cadastro aluno[], int c){
	int i;

	if(c == 1){
		printf("\nNao ha registros\n\n");
	}else {
		for(i = 1; i < c; i++){
			printf("\n%d\n", aluno[i].codigo);
			printf("%s\n", aluno[i].nome);
			
			if(aluno[i].disciplina == 1){
				printf("Portugues\n");
			}else if(aluno[i].disciplina == 2){
				printf("Matematica\n");
			}else if(aluno[i].disciplina == 3){
				printf("Artes\n");
			}else {
				printf("Ciencias\n");
			}
			
			printf("%.2f\n", aluno[i].nota);
		}
	}
}



int lerAquivo(struct cadastro aluno[], int *c){
	
	arquivo = fopen("registros.txt", "r");
	
	if(arquivo != NULL){
		char leitura[200];
		
		while(fgets(leitura, sizeof(leitura), arquivo) != NULL){
			sscanf(leitura, "%d;%[^;];%d;%f", &aluno[*c].codigo, aluno[*c].nome, &aluno[*c].disciplina, &aluno[*c].nota);
			
			(*c)++;
		}
		fclose(arquivo);
	}else{
		printf("Não há registros salvos salvos\n\n");
	}
}

void buscarAluno(struct cadastro aluno[], int c){
    int busca, cod, i, achado=0;
    char nome[60];

    printf("===BUSCAR ALUNO===\n\n1 - Buscar por codigo\n2 - Buscar por nome\n");
    printf("Opcao: ");
    scanf("%d", &busca);

    if(busca==1){
        printf("\nDigite o codigo do aluno: ");
        scanf("%d", &cod);

        for(i=1;i<c;i++){
            if(aluno[i].codigo==cod){
                printf("\n===ALUNO ENCONTRADO===\n\n");
                printf("Codigo: %d\n", aluno[i].codigo);
                printf("Nome: %s\n", aluno[i].nome);

                if(aluno[i].disciplina == 1){
                    printf("Disciplina: Portugues\n");
                }else if(aluno[i].disciplina == 2){
                    printf("Disciplina: Matematica\n");
                }else if(aluno[i].disciplina == 3){
                    printf("Disciplina: Artes\n");
                }else if(aluno[i].disciplina == 4){
                    printf("Disciplina: Ciencias\n");
                }
                
                printf("Nota: %.2f\n\n", aluno[i].nota);
                achado=1;
                break;
            }
        }
    }else if(busca==2){
        printf("\nDigite o nome do aluno: ");
        scanf(" %59[^\n]", nome);

        for(i=1;i<c;i++){
            if(strcmp(aluno[i].nome, nome)==0){
                printf("\n===ALUNO ENCONTRADO===\n\n");
                printf("Codigo: %d\n", aluno[i].codigo);
                printf("Nome: %s\n", aluno[i].nome);

                if(aluno[i].disciplina == 1){
                    printf("Disciplina: Portugues\n");
                }else if(aluno[i].disciplina == 2){
                    printf("Disciplina: Matematica\n");
                }else if(aluno[i].disciplina == 3){
                    printf("Disciplina: Artes\n");
                }else if(aluno[i].disciplina == 4){
                    printf("Disciplina: Ciencias\n");
                }

                printf("Nota: %.2f\n\n", aluno[i].nota);
                achado=1;
            }
        }
    }else{
        printf("\nOpção inválida!\n");
        return;
    }
    if(achado == 0){
        printf("\nAluno não encontrado!\n");
    }
}

/* Devolve o nome da disciplina a partir do número (1 a 4) */
const char* nomeDisciplina(int d){
	if(d == 1){
		return "Português";
	}else if(d == 2){
		return "Matemática";
	}else if(d == 3){
		return "Artes";
	}
	return "Ciências";
}

/* Regrava o arquivo inteiro com os registros que estão na memória.
   Usa o modo "w" porque a salvarArquivo só acrescenta no fim */
void regravarArquivo(struct cadastro aluno[], int c){
	FILE *arq;
	int i;
	
	arq = fopen("registros.txt", "w");
	if(arq == NULL){
		printf("\nErro ao abrir o arquivo para gravar!\n\n");
		return;
	}
	
	for(i = 1; i < c; i++){
		fprintf(arq, "%d;%s;%d;%.2f\n", aluno[i].codigo, aluno[i].nome, aluno[i].disciplina, aluno[i].nota);
	}
	
	fclose(arq);
}

/* Altera nome, disciplina e nota de um aluno, buscando pelo código.
   Valida o código, a disciplina (1 a 4) e a nota (0 a 10) e depois regrava o arquivo */
void alterarAluno(struct cadastro aluno[], int *c){
	int codigo, novaDisc;
	float novaNota;
	
	if(*c == 1){
		printf("\nNão há registros para alterar\n\n");
		return;
	}
	
	printf("\nDigite o código do aluno que deseja alterar: ");
	if(scanf("%d", &codigo) != 1){
		fflush(stdin);
		printf("\nCódigo inválido!\n\n");
		return;
	}
	fflush(stdin);
	
	if(codigo < 1 || codigo >= *c){
		printf("\nCódigo não encontrado!\n\n");
		return;
	}
	
	printf("\nDados atuais:\n");
	printf("Nome: %s\n", aluno[codigo].nome);
	printf("Disciplina: %s\n", nomeDisciplina(aluno[codigo].disciplina));
	printf("Nota: %.2f\n\n", aluno[codigo].nota);
	
	printf("Novo nome: ");
	scanf(" %59[^\n]", aluno[codigo].nome);
	fflush(stdin);
	
	printf("Disciplinas: \n	1 - Português \n	2 - Matemática \n	3 - Artes \n	4 - Ciências \nNova disciplina: ");
	while(scanf("%d", &novaDisc) != 1 || novaDisc < 1 || novaDisc > 4){
		fflush(stdin);
		printf("Opção inválida! Digite novamente (1 a 4): ");
	}
	fflush(stdin);
	aluno[codigo].disciplina = novaDisc;
	
	printf("Nova nota (0 a 10): ");
	while(scanf("%f", &novaNota) != 1 || novaNota < 0 || novaNota > 10){
		fflush(stdin);
		printf("Nota inválida! Digite novamente (0 a 10): ");
	}
	fflush(stdin);
	aluno[codigo].nota = novaNota;
	
	regravarArquivo(aluno, *c);
	printf("\nAluno alterado com sucesso!\n\n");
}

/* Exclui um aluno pelo código, pedindo confirmação (S/N).
   Os registros seguintes sobem uma posição, os códigos são renumerados
   e o arquivo é regravado */
void excluirAluno(struct cadastro aluno[], int *c){
	int codigo, i;
	char resp;
	
	if(*c == 1){
		printf("\nNão há registros para excluir\n\n");
		return;
	}
	
	printf("\nDigite o código do aluno que deseja excluir: ");
	if(scanf("%d", &codigo) != 1){
		fflush(stdin);
		printf("\nCódigo inválido!\n\n");
		return;
	}
	fflush(stdin);
	
	if(codigo < 1 || codigo >= *c){
		printf("\nCódigo não encontrado!\n\n");
		return;
	}
	
	printf("\nAluno: %s | Disciplina: %s | Nota: %.2f\n", aluno[codigo].nome, nomeDisciplina(aluno[codigo].disciplina), aluno[codigo].nota);
	printf("Tem certeza? S/N: ");
	scanf(" %c", &resp);
	fflush(stdin);
	
	if(resp == 'S' || resp == 's'){
		for(i = codigo; i < *c - 1; i++){
			aluno[i] = aluno[i + 1];
			aluno[i].codigo = i;
		}
		(*c)--;
		
		regravarArquivo(aluno, *c);
		printf("\nAluno excluído com sucesso!\n\n");
	}else{
		printf("\nExclusão cancelada.\n\n");
	}
}

void escreverRelatorio(FILE *saida, float maioresNotas[], float menoresNotas[], float media[], int quantidadeAlunos[], int c){
	fprintf(saida, "\nRELATÓRIO DAS NOTAS: \n");
	fprintf(saida, "TOTAL DE REGISTROS: %d\n", c - 1);

	for(int i=0;i<4;i++) {
		fprintf(saida, "\n%s: \n", nomeDisciplina(i+1));
		if(quantidadeAlunos[i] == 0) {
			fprintf(saida, "Sem registros!\n");
		} else {
			fprintf(saida, "MAIOR NOTA: %.2f", maioresNotas[i]);
			fprintf(saida, "\nMENOR NOTA: %.2f", menoresNotas[i]);
			fprintf(saida, "\nMEDIA DA DISCIPLINA: %.2f\n", media[i]);
		}
	}
}

void gerarRelatorio(struct cadastro aluno[], int c) {
	float maioresNotas[4] = {0,0,0,0}, menoresNotas[4] = {0,0,0,0}, medias[4] = {0,0,0,0};
	int quantidadeAlunos[4] = {0,0,0,0};

	if(c == 1) {
		printf("\nNão há registros para exibir no relatório!\n\n");
		return;
	}

	arquivo = fopen("relatorio.txt", "w");
	if(arquivo == NULL) {
		printf("\nErro ao criar o arquivo!\n\n");
		return;
	}

	for(int i=1;i<c;i++){
		switch (aluno[i].disciplina) {
			case 1:
				medias[0] += aluno[i].nota;
				if(aluno[i].nota > maioresNotas[0] || quantidadeAlunos[0] == 0){
					maioresNotas[0] = aluno[i].nota;
				}
				if(aluno[i].nota < menoresNotas[0] || quantidadeAlunos[0] == 0) {
					menoresNotas[0] = aluno[i].nota;
				}
				quantidadeAlunos[0]++;
				break;
			case 2:
				medias[1] += aluno[i].nota;
				if(aluno[i].nota > maioresNotas[1] || quantidadeAlunos[1] == 0){
					maioresNotas[1] = aluno[i].nota;
				}
				if(aluno[i].nota < menoresNotas[1] || quantidadeAlunos[1] == 0) {
					menoresNotas[1] = aluno[i].nota;
				}
				quantidadeAlunos[1]++;
				break;
			case 3:
				medias[2] += aluno[i].nota;
				if(aluno[i].nota > maioresNotas[2] || quantidadeAlunos[2] == 0){
					maioresNotas[2] = aluno[i].nota;
				}
				if(aluno[i].nota < menoresNotas[2] || quantidadeAlunos[2] == 0) {
					menoresNotas[2] = aluno[i].nota;
				}
				quantidadeAlunos[2]++;
				break;
			case 4:
				medias[3] += aluno[i].nota;
				if(aluno[i].nota > maioresNotas[3] || quantidadeAlunos[3] == 0){
					maioresNotas[3] = aluno[i].nota;
				}
				if(aluno[i].nota < menoresNotas[3] || quantidadeAlunos[3] == 0) {
					menoresNotas[3] = aluno[i].nota;
				}
				quantidadeAlunos[3]++;
				break;
		}
	}
	for(int i=0;i<4;i++) {
		if(quantidadeAlunos[i] > 0){
			medias[i] = medias[i] / quantidadeAlunos[i];
		}
	}

	escreverRelatorio(arquivo, maioresNotas, menoresNotas, medias, quantidadeAlunos, c);
	fclose(arquivo);
	escreverRelatorio(stdout, maioresNotas, menoresNotas, medias, quantidadeAlunos, c);
}

int main() {
	setlocale(LC_ALL, "Portuguese");
    int opc, i;
    int c = 1; //Codigos alunos
    
    struct cadastro aluno[100];
    
    lerAquivo(aluno, &c);
    
    do {
    	
    	printf("======= MENU =======\n");
    	printf("1 - Cadastrar aluno \n2 - Listar \n3 - Buscar \n4 - Alterar \n5 - Excluir \n6 - Gerar Relatório \n7 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opc);
        fflush(stdin);
        
        switch(opc){
        	case 1:
        		limparTela();
        		printf("===Cadastrar Alunos===\n");
        		cadastrarAluno(aluno, &c);
        		break;
        		
        	case 2:
        		limparTela();
        		printf("===Lista De Alunos===\n");
        		listarAluno(aluno, c);
        		break;
        		
        	case 3:
        		limparTela();
        		buscarAluno(aluno, c);
        		break;
        		
        	case 4:
				alterarAluno(aluno, &c);
        	    break;
        	
			case 5:
        		excluirAluno(aluno, &c);
        		break;
        	case 6:
        		limparTela();
    			gerarRelatorio(aluno, c);
        		break;
        	case 7:
        		limparTela();
        		printf("Obrigado por utilizar!");
        		return 0;
        		break;
        	default:
        		printf("\nOpcao invalida!\n\n");
		}
    } while(opc!=7);
}
